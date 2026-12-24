#include "GameObjects.hpp"
#include "Helper.hpp"
#include "Math.hpp"
#include "Model.hpp"
#include "ParticleFX.hpp"
#include "extern/VS.hpp"
#include "extern/dtl/algorithm.hpp"

namespace
{
    extern "C"
    {
        extern const dtl::array<dtl::array<uint8_t, 7>, 7> SPECIAL_EFFECTIVENESS;
        void COMBAT_ENTRY(addPoisonStatusVisual)(DigimonEntity* entity, FighterData* fighter);
        void COMBAT_ENTRY(addConfusionStatusVisual)(DigimonEntity* entity, FighterData* fighter);
        void COMBAT_ENTRY(addStunStatusVisual)(DigimonEntity* entity, FighterData* fighter);
        int16_t COMBAT_ENTRY(getAttackTech)(AttackObject* attack);
        void COMBAT_ENTRY(removeStatusEffects)(DigimonEntity* entity, FighterData* fighter);
        void COMBAT_ENTRY(resetFighterAction)(FighterData* fighter);
    }

#ifdef COMBAT_VS
    constexpr bool IS_VS               = true;
    constexpr auto removeStatusEffects = VS__removeAllStatusFX;
    constexpr auto resetFighterAction  = VS__resetDumbCooldownTimers;
#else
    constexpr bool IS_VS               = false;
    constexpr auto removeStatusEffects = COMBAT_ENTRY(removeStatusEffects);
    constexpr auto resetFighterAction  = COMBAT_ENTRY(resetFighterAction);
#endif

    constexpr int NEUTRAL_AFFINITY         = 10;
    constexpr int NEUTRAL_EFFECTIVENESS    = 3 * NEUTRAL_AFFINITY;
    constexpr int FINISHER_BASE_CHARGE     = 40;
    constexpr int COUNTER_MOVE             = 45;
    constexpr int MAX_STAT_DIFFERENCE      = 500;
    constexpr int DAMAGE_VARIATION_PERCENT = 10;
    constexpr int MAX_DAMAGE               = 9999;

    constexpr bool isFinisher(int32_t moveId)
    {
        return moveId >= 58 && moveId <= 112;
    }

    int32_t getEffectiveness(Special attack, const DigimonData& target)
    {
        const auto& row = SPECIAL_EFFECTIVENESS[static_cast<uint8_t>(attack)];
        int32_t total   = 0;
        for (auto special : target.special)
            total += special == Special::NONE ? NEUTRAL_AFFINITY : row[static_cast<uint8_t>(special)];
        return total;
    }

    void startHitAnimation(Entity* entity, AttackObject* attack, int32_t animation)
    {
        if constexpr (IS_VS) {
            startAnimation(entity, animation);
            createParticleFX(0, 1, &attack->position, entity, 17);
        }
        else {
            const auto* move = getMove(COMBAT_ENTRY(getAttackTech)(attack));
            startAnimation(entity, animation);
            createParticleFX(static_cast<uint8_t>(move->special), 1, &attack->position, entity, move->iframes + 16);
        }
    }
} // namespace

extern "C"
{
    int32_t COMBAT_ENTRY(calculateHitChance)(const DigimonEntity* attacker,
                                             const DigimonEntity* defender,
                                             FighterData* fighter,
                                             int32_t moveId)
    {
#ifndef COMBAT_BTL
        if (ARENA_DISABLE_HITTING != 0) return 0;
#endif
        if (getDigimonData(defender->type)->level < Level::ROOKIE) return 100;

        auto& flags = fighter->flags;
        if (flags.isStunned || flags.isFlattened || flags.isSenile) return 100;
        if (PARTNER_PARA.condition.isSick || fighter->speedBuffer <= 0 || defender->animId >= 46) return 100;

        if (isFinisher(moveId)) {
            if (flags.isBlocking) {
                flags.isBlocking           = false;
                fighter->invulnerableTimer = 0;
            }
            return 100;
        }
        if (flags.isBlocking) return 0;

        const auto accuracy = getMove(moveId)->accuracy;
        const auto speed    = defender->stats.speed - attacker->stats.speed / 10;
        auto evasion        = (accuracy / 2) * speed / 999;
        if (defender->animId == 33 || defender->animId == 34) evasion = evasion * 6 / 5;
        return dtl::clamp(accuracy - evasion, 0, 100);
    }

    [[gnu::optimize("Os")]]
    int32_t COMBAT_ENTRY(calculateDamage)(const DigimonEntity* attacker, const DigimonEntity* defender, int32_t moveId)
    {
        const auto* move         = getMove(moveId);
        const auto effectiveness = getEffectiveness(move->special, *getDigimonData(defender->type));
        const auto offense       = attacker->stats.off;
        int32_t damage;
        if (isFinisher(moveId)) {
            damage              = (offense + move->power) * effectiveness / NEUTRAL_EFFECTIVENESS;
            const auto playerId = attacker == ENTITY_TABLE.partner ? 0 : 1;
            if (IS_VS || playerId == 0) {
                const auto charge = COMBAT_DATA_PTR->player.finisherChargeup[playerId];
                if (charge > FINISHER_BASE_CHARGE) damage = damage * charge / FINISHER_BASE_CHARGE;
            }
            else
                damage = damage * (100 + random(101)) / 100;
        }
        else {
            int32_t defense = defender->stats.def;
            if (moveId == COUNTER_MOVE) defense = defense * 3 / 10;
            const auto difference = dtl::clamp(offense - defense, -MAX_STAT_DIFFERENCE, MAX_STAT_DIFFERENCE);
            const auto power      = move->power + difference * move->power / MAX_STAT_DIFFERENCE;
            damage                = power * effectiveness / NEUTRAL_EFFECTIVENESS;
        }
        const auto variation = random(2 * DAMAGE_VARIATION_PERCENT + 1) - DAMAGE_VARIATION_PERCENT;
        damage               = damage * (100 + variation) / 100;
        return dtl::clamp(damage, 1, MAX_DAMAGE);
    }

    void COMBAT_ENTRY(handleHitReaction)(Entity* entity, const FighterData* fighter, AttackObject* attack)
    {
        auto& position       = *entity->posData;
        const auto dx        = attack->position.x - position.location.x;
        const auto dz        = attack->position.z - position.location.z;
        const auto direction = atan(dz, dx);
        if (fighter->flags.isFlattened) {
            position.rotation.y = direction;
            entity->flatSprite  = 3;
            startAnimation(entity, 40);
            return;
        }

        // A side hit at exactly a quarter turn still counts as a front hit.
        const auto difference = abs(direction - position.rotation.y);
        const bool front      = difference <= 0x400 || difference >= 0xC00;
        position.rotation.y   = front ? direction : atan(-dz, -dx);
        startHitAnimation(entity, attack, front ? 40 : 41);
    }

    void COMBAT_ENTRY(applyMoveStatus)(DigimonEntity* entity, FighterData* fighter, int32_t moveId)
    {
        auto& flags = fighter->flags;
        if (flags.isProtected) return;
        const auto* move = getMove(moveId);
        if (move->statusChance == 0 || random(100) >= move->statusChance) return;

        switch (move->status) {
            case Status::POISON:
                if (flags.isPoisoned) break;
                flags.isPoisoned     = true;
                fighter->poisonTimer = 100;
                COMBAT_ENTRY(addPoisonStatusVisual)(entity, fighter);
                break;
            case Status::CONFUSE:
                if (flags.isConfused) break;
                flags.isConfused        = true;
                fighter->confusionTimer = 200 + random(101);
                COMBAT_ENTRY(addConfusionStatusVisual)(entity, fighter);
                resetFighterAction(fighter);
                break;
            case Status::STUN:
                if (flags.isStunned) break;
                flags.isStunned    = true;
                fighter->stunTimer = 200 + random(41);
                COMBAT_ENTRY(addStunStatusVisual)(entity, fighter);
                resetFighterAction(fighter);
                break;
            case Status::FLATTEN:
                if (flags.isFlattened) break;
                fighter->flatTimer = -1;
                removeStatusEffects(entity, fighter);
                resetFighterAction(fighter);
                break;
            case Status::NONE: break;
        }

        // A successful roll counts even when the status was already active.
        if (fighter == &COMBAT_DATA_PTR->fighter[0]) COMBAT_DATA_PTR->player.statusedCount++;
    }
}
