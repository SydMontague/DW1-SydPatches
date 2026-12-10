#include "FixedCamera.hpp"
#include "../Helper.hpp"

namespace
{
    constexpr GsRVIEW2 FIXED_VIEW{.viewpointZ = -2000};
}

extern "C" void EFE_ENTRY(applyFixedCameraView)()
{
    libgs_GsSetRefView2(&FIXED_VIEW);
    DRAWING_OFFSET_X = SCREEN_WIDTH / 2;
    DRAWING_OFFSET_Y = SCREEN_HEIGHT / 2;
}
