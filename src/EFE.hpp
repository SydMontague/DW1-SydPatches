#pragma once

#include "extern/dtl/types.hpp"

extern "C"
{
    void initializeEFE();
    void EFE_modifySomeImage(int32_t dim);
}
