#include "CombatMoves.hpp"
#include "Entity.hpp"
#include "Helper.hpp"
#include "Math.hpp"
#include "extern/VS.hpp"
#include "extern/dtl/algorithm.hpp"

extern Entity* EFE_ROOT_SOURCE;
extern Entity* EFE_ROOT_TARGET;
#ifndef COMBAT_BTL
extern DigimonEntity* COMBAT_ENTRY(CAMERA_ATTACKER);
#endif
#ifdef COMBAT_STD
extern int32_t STD_CAMERA_STATE;
#endif

namespace
{
    extern "C"
    {
        int32_t COMBAT_ENTRY(startEFE)(int32_t slot);
        bool BTL_isFighterDefeated(int32_t fighterId);
        void STD_trySetAttackerCamera(DigimonEntity* entity, int32_t angle, int32_t range);
    }

#ifdef COMBAT_VS
    constexpr auto cancelActiveEffect = VS__cancelActiveEffect;
#else
    extern "C" void COMBAT_ENTRY(cancelActiveEffect)(DigimonEntity* entity, FighterData* fighter);
    constexpr auto cancelActiveEffect = COMBAT_ENTRY(cancelActiveEffect);
#endif

#ifdef COMBAT_BTL
    constexpr bool IS_BATTLE = true;
#else
    constexpr bool IS_BATTLE = false;
#endif

    Entity* getEffectTarget(DigimonEntity* entity, DigimonEntity* target, FighterData* fighter, const Move& move)
    {
        if (fighter->moveRange == static_cast<uint8_t>(Range::SELF)) return entity;
        if (target || !(move.unk3 & REQUIRES_TARGET)) return target;

        if (entity != ENTITY_TABLE.partner) {
            fighter->targetId = 0;
            return ENTITY_TABLE.partner;
        }

        // Battle falls back to the last surviving enemy. The arenas only have one opponent.
        int32_t id = 1;
        if constexpr (IS_BATTLE) {
            id = ENEMY_COUNT;
            while (id > 0 && BTL_isFighterDefeated(id))
                --id;
            if (id == 0) return nullptr;
        }
        fighter->targetId = id;
        return ENTITY_TABLE.getEntityById(COMBAT_DATA_PTR->player.entityIds[id]);
    }

    void recordEnemyMove(int32_t moveId)
    {
        if (moveId >= FIRST_FINISHER) return;
        for (auto& used : COMBAT_DATA_PTR->player.usedMoves) {
            if (used == moveId) return;
            if (used == 0xFF) {
                used = moveId;
                return;
            }
        }
    }

    void payMoveCost(DigimonEntity* entity, FighterData* fighter, int32_t moveId, const Move& move)
    {
        if (isFinisher(moveId)) {
            if constexpr (IS_VS) NO_AI_FLAG = 1;
            return;
        }

        const auto cost = COMBAT_ENTRY(getMoveCost)(entity, move);
        if (IS_VS || entity == ENTITY_TABLE.partner)
            fighter->mpDamageBuffer += cost;
        else {
            if (!IS_BATTLE || !FLEE_DISABLED) entity->stats.currentMP -= cost;
            recordEnemyMove(moveId);
        }
    }

#ifndef COMBAT_BTL
#ifdef COMBAT_STD
    constexpr auto& cameraState         = STD_CAMERA_STATE;
    constexpr auto trySetAttackerCamera = STD_trySetAttackerCamera;
#else
    constexpr auto& cameraState         = VS__CAMERA_STATE;
    constexpr auto trySetAttackerCamera = VS__trySetAttackerCamera;
#endif

    [[gnu::always_inline]]
    inline void selectMoveCamera(DigimonEntity* entity, Range range)
    {
        if (!IS_VS && cameraState == 6) return;
        if (cameraState == 3) {
            auto* attacker    = COMBAT_ENTRY(CAMERA_ATTACKER);
            const auto moveId = entityGetTechFromAnim(attacker, attacker->animId);
            if (getMove(moveId)->range == Range::WIDE) return;
        }

        const auto choices = range == Range::SHORT || range == Range::SELF ? 2 : 5;
        trySetAttackerCamera(entity, random(choices), static_cast<int32_t>(range));
    }
#endif
} // namespace

extern "C" [[gnu::optimize("Os")]]
void COMBAT_ENTRY(executeMove)(DigimonEntity* entity, DigimonEntity* target, FighterData* fighter)
{
    EFE_ROOT_SOURCE   = entity;
    const auto moveId = entityGetTechFromAnim(entity, fighter->queuedAnim);
    const auto& move  = *getMove(moveId);
    EFE_ROOT_TARGET   = getEffectTarget(entity, target, fighter, move);

    cancelActiveEffect(entity, fighter);
    payMoveCost(entity, fighter, moveId, move);

    // In combat this field holds the move's EFE file ID.
    auto& stats  = entity->stats;
    stats.unk1   = moveId + 256;
    int32_t slot = 0;
    while (slot < 3 && stats.moves[slot] != fighter->queuedAnim)
        ++slot;
    stats.activeSubEffect     = COMBAT_ENTRY(startEFE)(fighter->effectSlot[slot]);
    fighter->activeEffectSlot = fighter->effectSlot[slot];

    if (move.range == Range::SELF && fighter->buffsRemaining > 0) --fighter->buffsRemaining;
    fighter->speedBuffer = dtl::max(fighter->speedBuffer - move.power, -155);
#ifndef COMBAT_BTL
    selectMoveCamera(entity, move.range);
#endif
}
