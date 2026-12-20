#pragma once

#include "extern/libcd.hpp"

extern "C"
{
    CdlLoc* getEFEDATEntry(int32_t id);
    void initializeEFE();
    void EFE_downloadSomeImage();
    void EFE_modifySomeImage(int32_t dim);
}
