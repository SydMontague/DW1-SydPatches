#pragma once

#include "extern/dtl/types.hpp"

#ifdef COMBAT_VS
constexpr bool IS_VS = true;
#else
constexpr bool IS_VS = false;
#endif

constexpr int COUNTER_MOVE = 45;

constexpr bool isFinisher(int32_t moveId)
{
    return moveId >= 58 && moveId <= 112;
}
