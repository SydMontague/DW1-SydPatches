#include "../EFE/Operands.hpp"
#include "../Helper.hpp"
#include "../UIElements.hpp"

extern "C" void BTL_renderScreenFade()
{
    const auto dim = EFEOperands::pop();
    auto* quad     = static_cast<POLY_FT4*>(libgs_GsGetWorkBase());

    libgpu_SetPolyFT4(quad);
    libgpu_SetSemiTrans(quad, 1);
    quad->tpage = getTPage(1, 2, 832, 256);
    quad->clut  = getClut(0, 487);
    quad->r0    = dim;
    quad->g0    = dim;
    quad->b0    = dim;

    // DG Dimension changes the live origin while the field still uses the saved origin.
    setPosDataPolyFT4(quad, -DRAWING_OFFSET_X_COPY, -DRAWING_OFFSET_Y_COPY, SCREEN_WIDTH, SCREEN_HEIGHT);
    setUVDataPolyFT4(quad, 0, 128, 3, 3);

    // The field tiles draw in bucket 4095, immediately before the fade.
    libgpu_AddPrim(ACTIVE_ORDERING_TABLE->origin + 4094, quad);
    libgs_GsSetWorkBase(quad + 1);
}
