#include "../Math.hpp"
#include "Loading.hpp"
#include "Transform.hpp"

namespace
{
    constexpr int POINT_COUNT = 10;

    struct RingPoint
    {
        Position screen;
        int16_t depth;
    };

    using Ring = dtl::array<RingPoint, POINT_COUNT>;

    Ring projectRing(const Vector& center, int32_t radius, int32_t height)
    {
        Ring ring;
        for (int i = 0; i < POINT_COUNT; ++i) {
            const auto angle = 128 - i * 512 / POINT_COUNT;
            const auto x     = center.x + EFETransform::scaledComponent(radius, cos(angle));
            const auto z     = center.z + EFETransform::scaledComponent(radius, sin(angle));
            const auto point = getMapPosition(x, center.y + height, z);
            const auto depth = point.depth >> 4;
            ring[i].screen   = {point.screenX, point.screenY};
            ring[i].depth    = depth >= 33 && depth < 4096 ? depth : -1;
        }
        return ring;
    }

    POLY_FT4* drawRingBand(POLY_FT4* quad, const Ring& lower, const Ring& upper, const ModelComponent& texture,
                           uint8_t u, uint8_t gray)
    {
        for (int i = 0; i < POINT_COUNT; ++i) {
            const int next = i == POINT_COUNT - 1 ? 0 : i + 1;
            if (lower[i].depth < 0 || lower[next].depth < 0 || upper[i].depth < 0 || upper[next].depth < 0) continue;

            libgpu_SetPolyFT4(quad);
            libgpu_SetSemiTrans(quad, 1);
            quad->r0    = gray;
            quad->g0    = gray;
            quad->b0    = gray;
            quad->tpage = texture.pixelPage | 0x20;
            quad->clut  = texture.clutPage;
            quad->u0    = quad->u2 = u;
            quad->u1    = quad->u3 = u + 23;
            quad->v0    = quad->v1 = texture.pixelOffsetY;
            quad->v2    = quad->v3 = texture.pixelOffsetY + 31;
            quad->x0    = upper[next].screen.x;
            quad->y0    = upper[next].screen.y;
            quad->x1    = lower[next].screen.x;
            quad->y1    = lower[next].screen.y;
            quad->x2    = upper[i].screen.x;
            quad->y2    = upper[i].screen.y;
            quad->x3    = lower[i].screen.x;
            quad->y3    = lower[i].screen.y;
            libgpu_AddPrim(ACTIVE_ORDERING_TABLE->origin + lower[i].depth, quad);
            ++quad;
        }
        return quad;
    }
} // namespace

extern "C"
void EFE_ENTRY(renderRingTube)()
{
    using namespace EFEOperands;
    const auto firstBand = pop();
    const auto* colors   = popPointer<const int32_t>();
    const auto* heights  = popPointer<const int32_t>();
    const auto* radii    = popPointer<const int32_t>();
    const auto ringCount = pop();
    const auto* center   = popPointer<const Vector>();
    if (ringCount < 2) return;

    auto* quad          = static_cast<POLY_FT4*>(libgs_GsGetWorkBase());
    const auto& texture = *EFE_CURRENT_SLOT->model;
    Ring lower          = projectRing(*center, radii[0], heights[0]);
    for (int i = 0; i < ringCount - 1; ++i) {
        const Ring upper = projectRing(*center, radii[i + 1], heights[i + 1]);
        const auto u     = texture.pixelOffsetX + ((i + firstBand) & 1) * 24;
        quad             = drawRingBand(quad, lower, upper, texture, u, colors[i]);
        lower            = upper;
    }
    libgs_GsSetWorkBase(quad);
}
