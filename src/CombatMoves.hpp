#pragma once

#include "extern/dw1.hpp"

#ifdef COMBAT_VS
constexpr bool IS_VS = true;
#else
constexpr bool IS_VS = false;
#endif

constexpr int COUNTER_MOVE    = 45;
constexpr int FIRST_FINISHER  = 58;
constexpr int REQUIRES_TARGET = 1;

constexpr bool isFinisher(int32_t moveId)
{
    return moveId >= FIRST_FINISHER && moveId <= 112;
}

extern "C" int32_t COMBAT_ENTRY(getMoveCost)(const DigimonEntity* entity, const Move& move);
