#pragma once

#include "extern/dw1.hpp"

#ifdef COMBAT_VS
constexpr bool IS_VS = true;
#else
constexpr bool IS_VS = false;
#endif

#ifdef COMBAT_BTL
constexpr bool IS_BATTLE = true;
#else
constexpr bool IS_BATTLE = false;
#endif

constexpr int32_t COUNTER_MOVE     = 45;
constexpr int32_t FIRST_FINISHER   = 58;
constexpr int32_t REQUIRES_TARGET  = 1;
constexpr int32_t MIN_SPEED_BUFFER = -155;

constexpr bool isFinisher(int32_t moveId)
{
    return moveId >= FIRST_FINISHER && moveId <= 112;
}

extern "C" int32_t COMBAT_ENTRY(getMoveCost)(const DigimonEntity* entity, const Move& move);
