#include "CombatMoves.hpp"
#include "Entity.hpp"
#include "Helper.hpp"
#include "Math.hpp"
#include "constants.hpp"
#include "extern/VS.hpp"
#include "extern/dtl/optional.hpp"

namespace
{
    constexpr auto AQUA_MAGIC     = 21;
    constexpr auto FULL_POTENTIAL = 30;
    constexpr auto MASS_MORPH     = 34;
    constexpr auto MUSCLE_CHARGE  = 41;
    constexpr auto WAR_CRY        = 42;

    struct BuffPercentages
    {
        int16_t offense;
        int16_t defense;
        int16_t speed;
    };

    constexpr dtl::optional<BuffPercentages> getBuffPercentages(int32_t moveId)
    {
        switch (moveId) {
            case AQUA_MAGIC: return BuffPercentages{7, 8, 7};
            case FULL_POTENTIAL: return BuffPercentages{25, 15, 15};
            case MASS_MORPH: return BuffPercentages{0, 20, 10};
            case MUSCLE_CHARGE: return BuffPercentages{30, 0, 0};
            case WAR_CRY: return BuffPercentages{10, 5, 10};
            default: return dtl::nullopt;
        }
    }

    constexpr int32_t getCostPercent(int brain)
    {
        if (brain == BRAIN_MAX) return 80;
        if (brain >= 900) return 85;
        if (brain >= 800) return 90;
        if (brain >= 700) return 95;
        return 100;
    }

    int32_t getMoveCost(const DigimonEntity* entity, const Move& move)
    {
        int32_t cost = move.mpCost * 3;
        if constexpr (!IS_VS) {
            // Battle and Tournament charge enemies the full MP cost when the move starts.
            if (entity != ENTITY_TABLE.partner) return cost;
            const auto& condition = PARTNER_PARA.condition;
            if (condition.isInjured || condition.isSick) cost += cost / 2;
        }

        // Vanilla checked a rounded-down discount before the surcharge. Round down the final charge as execution does.
        return cost * getCostPercent(entity->stats.brain) / 100;
    }
} // namespace

extern "C"
{
    [[gnu::optimize("Os")]]
    bool COMBAT_ENTRY(applyBuffMove)(DigimonEntity* entity, int32_t fighterId, int32_t moveId)
    {
        const auto buff = getBuffPercentages(moveId);
        if (!buff.has_value()) return false;

        auto boost = [entity, fighterId](int16_t& stat, int percent, int limit, int8_t icon) {
            if (percent == 0) return;
            const auto before = stat;
            addWithLimit(&stat, before * percent / 100, limit);
            // Vanilla shows the requested increase even when the stat hits its cap.
            addEntityText(entity, fighterId, 11, stat - before, icon);
        };
        auto& stats = entity->stats;
        boost(stats.off, buff->offense, OFF_MAX, 3);
        boost(stats.def, buff->defense, DEF_MAX, 4);
        boost(stats.speed, buff->speed, SPEED_MAX, 5);
        return true;
    }

    [[gnu::optimize("Os")]]
    bool COMBAT_ENTRY(isMoveUsable)(DigimonEntity* entity, const FighterData* fighter, int32_t moveSlot)
    {
        const auto animation = entity->stats.moves[moveSlot];
        if (animation == 0xFF) return false;

        const auto moveId = entityGetTechFromAnim(entity, animation);
        if (moveId == COUNTER_MOVE || isFinisher(moveId)) return false;

        const auto* move = getMove(moveId);
        if (move->range == Range::SELF && fighter->buffsRemaining == 0) return false;
        constexpr int REQUIRES_TARGET = 1;
        if (fighter->targetId == 0xFF && (move->unk3 & REQUIRES_TARGET)) return false;

        return entity->stats.currentMP >= getMoveCost(entity, *move);
    }
}
