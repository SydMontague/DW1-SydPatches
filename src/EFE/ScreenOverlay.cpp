#include "../Helper.hpp"
#include "Operands.hpp"

extern "C" void EFE_ENTRY(renderScreenOverlay)()
{
    using namespace EFEOperands;
    const auto mode   = pop();
    const auto* color = popPointer<const int32_t>();
    auto* bucket      = ACTIVE_ORDERING_TABLE->origin + pop();

    auto* quad = static_cast<POLY_F4*>(libgs_GsGetWorkBase());
    libgpu_SetPolyF4(quad);
    libgpu_SetSemiTrans(quad, mode >> 2);
    quad->r0 = color[0];
    quad->g0 = color[1];
    quad->b0 = color[2];
    quad->x0 = -SCREEN_WIDTH / 2;
    quad->x1 = SCREEN_WIDTH / 2;
    quad->x2 = -SCREEN_WIDTH / 2;
    quad->x3 = SCREEN_WIDTH / 2;
    quad->y0 = -SCREEN_HEIGHT / 2;
    quad->y1 = -SCREEN_HEIGHT / 2;
    quad->y2 = SCREEN_HEIGHT / 2;
    quad->y3 = SCREEN_HEIGHT / 2;
    libgpu_AddPrim(bucket, quad);

    // The GPU visits this command first. Enable dithering and drawing to the display area.
    auto* drawMode   = reinterpret_cast<DR_TPAGE*>(quad + 1);
    drawMode->tag[3] = 1;
    drawMode->code   = 0xE1000600 | getTPage(0, mode, 0, 0);
    libgpu_AddPrim(bucket, drawMode);
    libgs_GsSetWorkBase(drawMode + 1);
}
