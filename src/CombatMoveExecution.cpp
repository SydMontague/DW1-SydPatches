#include "CombatMoves.hpp"
#include "Entity.hpp"
#include "Helper.hpp"
#include "Math.hpp"
#include "extern/BTL.hpp"
#include "extern/STD.hpp"
#include "extern/VS.hpp"
#include "extern/dtl/algorithm.hpp"

namespace
{
    constexpr int32_t FINISHER_SLOT = 3;

    Entity* getEffectTarget(DigimonEntity* entity, Entity* target, FighterData* fighter, const Move& move)
    {
        if (fighter->moveRange == static_cast<uint8_t>(Range::SELF)) return entity;
        if (target || !(move.unk3 & REQUIRES_TARGET)) return target;

        if (entity != ENTITY_TABLE.partner) {
            fighter->targetId = 0;
            return ENTITY_TABLE.partner;
        }

        // Keep the last surviving enemy in Battle. The arenas always use their single opponent.
        const auto enemyCount = IS_BATTLE ? ENEMY_COUNT : 1;
        for (int32_t id = 1; id <= enemyCount; ++id) {
            if (IS_BATTLE && BTL_isFighterDefeated(id)) continue;
            fighter->targetId = id;
            target            = ENTITY_TABLE.getEntityById(COMBAT_DATA_PTR->player.entityIds[id]);
        }
        return target;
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
        if (isFinisher(moveId)) return;

        const auto cost = COMBAT_ENTRY(getMoveCost)(entity, move);
        // The HUD applies and clears each player's pending MP cost.
        if (IS_VS || entity == ENTITY_TABLE.partner)
            fighter->mpDamageBuffer += cost;
        else {
            if (!IS_BATTLE || !FLEE_DISABLED) entity->stats.currentMP -= cost;
            recordEnemyMove(moveId);
        }
    }

    [[gnu::always_inline]]
    inline void selectMoveCamera(DigimonEntity* entity, Range range)
    {
        if (IS_BATTLE) return;

        const auto cameraState = IS_VS ? VS__CAMERA_STATE : STD_CAMERA_STATE;
        if (!IS_VS && cameraState == 6) return;
        if (cameraState == 3) {
            auto* attacker    = IS_VS ? VS_CAMERA_ATTACKER : STD_CAMERA_ATTACKER;
            const auto moveId = entityGetTechFromAnim(attacker, attacker->animId);
            if (getMove(moveId)->range == Range::WIDE) return;
        }

        const auto choices                  = (range == Range::SHORT || range == Range::SELF) ? 2 : 5;
        constexpr auto trySetAttackerCamera = IS_VS ? VS__trySetAttackerCamera : STD_trySetAttackerCamera;
        trySetAttackerCamera(entity, random(choices), static_cast<int32_t>(range));
    }
} // namespace

extern "C" [[gnu::optimize("Os")]]
void COMBAT_ENTRY(executeMove)(DigimonEntity* entity, DigimonEntity* target, FighterData* fighter)
{
    EFE_ROOT_SOURCE   = entity;
    const auto moveId = entityGetTechFromAnim(entity, fighter->queuedAnim);
    const auto& move  = *getMove(moveId);
    EFE_ROOT_TARGET   = getEffectTarget(entity, target, fighter, move);

    COMBAT_ENTRY(cancelActiveEffect)(entity, fighter);
    payMoveCost(entity, fighter, moveId, move);

    // In combat this field holds the move's EFE file ID.
    auto& stats = entity->stats;
    stats.unk1  = moveId + 256;

    // The fourth slot supplies the effect when none of the three regular moves match.
    auto slot = FINISHER_SLOT;
    for (int32_t i = 0; i < FINISHER_SLOT; ++i) {
        if (stats.moves[i] == fighter->queuedAnim) {
            slot = i;
            break;
        }
    }
    stats.activeSubEffect     = COMBAT_ENTRY(startEFE)(fighter->effectSlot[slot]);
    fighter->activeEffectSlot = fighter->effectSlot[slot];

    if (move.range == Range::SELF && fighter->buffsRemaining > 0) --fighter->buffsRemaining;
    fighter->speedBuffer = dtl::max(fighter->speedBuffer - move.power, MIN_SPEED_BUFFER);
    selectMoveCamera(entity, move.range);
}
