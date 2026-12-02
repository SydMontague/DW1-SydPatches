#include "../Math.hpp"
#include "../Matrix.hpp"
#include "../extern/dtl/array.hpp"
#include "Loading.hpp"
#include "Types.hpp"

namespace
{
    constexpr int POINT_COUNT = 10;

    struct RibbonPoint
    {
        int16_t x;
        int16_t y;
        int16_t z;
        int16_t velocity;
    };
    static_assert(sizeof(RibbonPoint) == 8); // Script-owned point array.

    struct RibbonEdge
    {
        SVector top;
        SVector bottom;
    };

    constexpr dtl::array<TextureUV, 4> RIBBON_UVS = {{{104, 0}, {135, 0}, {104, 31}, {135, 31}}};
    constexpr dtl::array<RGB8, 3> RIBBON_COLORS = {{{124, 124, 124}, {0, 124, 124}, {60, 124, 60}}};

    RibbonEdge getRibbonEdge(const RibbonPoint& point)
    {
        return {{point.x, static_cast<int16_t>(point.y - 500), point.z},
                {point.x, static_cast<int16_t>(point.y + 200), point.z}};
    }

    RGB8 getRibbonColor(int32_t frame)
    {
        const auto index = (frame / 10) % RIBBON_COLORS.size();
        const auto& from = RIBBON_COLORS[index];
        const auto& to   = RIBBON_COLORS[(index + 1) % RIBBON_COLORS.size()];
        const auto fade  = frame < 15 ? interpolateClamped(1, 7, frame, 0, 4096)
                                      : interpolateClamped(23, 30, frame, 4096, 0);
        auto channel = [phase = frame % 10, fade](int start, int end) -> uint8_t {
            return interpolateClamped(0, 10, phase, start, end) * fade >> 12;
        };
        return {channel(from.red, to.red), channel(from.green, to.green), channel(from.blue, to.blue)};
    }

    void setRibbonTransform(const EFEInstance& instance, Vector* scale)
    {
        auto rotation = EFEHelpers::toShortVector(instance.rotation.data());
        Matrix transform;
        Matrix view;
        libgte_RotMatrixYXZ(&rotation, &transform);
        libgte_ScaleMatrix(&transform, scale);
        transform.t = instance.position;
        libgs_GsMulCoord0(&libgs_REFERENCE_MATRIX, &transform, &view);
        libgs_GsSetLightMatrix(&transform);
        libgs_GsSetLsMatrix(&view);
    }
} // namespace

extern "C"
{
    void EFE_ENTRY(initializeRibbonPoints)()
    {
        auto* points = EFEOperands::popPointer<RibbonPoint>();
        for (int i = 0; i < POINT_COUNT; ++i) {
            auto& point    = points[i];
            point.x        = -1800 + i * 400;
            point.y        = customRandom(-150, 150);
            point.velocity = customRandom(-30, 30);
            point.z        = 0;
        }
    }

    [[gnu::optimize("Os")]]
    void EFE_ENTRY(tickRibbonPoints)()
    {
        auto* points     = EFEOperands::popPointer<RibbonPoint>();
        const auto frame = reinterpret_cast<const EFEInstance*>(EFE_INSTANCE_BASE)->frame;
        for (int i = 0; i < POINT_COUNT; ++i) {
            auto& point = points[i];
            if ((frame + i * 8) % 10 == 0) point.velocity = customRandom(-15, 15);
            point.y = clamp(point.y + point.velocity, -150, 150);
            point.z = clamp(point.z + point.velocity, -150, 150);
        }
    }

    [[gnu::optimize("Os")]]
    void EFE_ENTRY(renderRibbonStrip)()
    {
        EFE_DATA_STACK -= sizeof(int32_t); // Vanilla consumes a width operand but uses fixed edge heights.
        auto* scale          = EFEOperands::popPointer<Vector>();
        const auto* points   = EFEOperands::popPointer<const RibbonPoint>();
        const auto& instance = *reinterpret_cast<const EFEInstance*>(EFE_INSTANCE_BASE);
        const auto& texture  = *EFE_CURRENT_SLOT->model;
        setRibbonTransform(instance, scale);

        const auto color = getRibbonColor(instance.frame);
        auto offsetCorner = [&](TextureUV corner) {
            corner.u += texture.pixelOffsetX;
            corner.v += texture.pixelOffsetY;
            return corner;
        };
        const dtl::array<TextureUV, 4> uv = {{offsetCorner(RIBBON_UVS[0]),
                                              offsetCorner(RIBBON_UVS[1]),
                                              offsetCorner(RIBBON_UVS[2]),
                                              offsetCorner(RIBBON_UVS[3])}};

        auto previous = getRibbonEdge(points[0]);
        for (int i = 1; i < POINT_COUNT; ++i) {
            auto current = getRibbonEdge(points[i]);
            auto* quad   = static_cast<POLY_GT4*>(libgs_GsGetWorkBase());
            int32_t interpolation;
            int32_t flag;
            // The SDK writes each packed screen XY directly into its aligned GPU packet word.
            const auto depth = libgte_RotTransPers4(
                &previous.top, &current.top, &previous.bottom, &current.bottom,
                reinterpret_cast<int32_t*>(&quad->x0), reinterpret_cast<int32_t*>(&quad->x1),
                reinterpret_cast<int32_t*>(&quad->x2), reinterpret_cast<int32_t*>(&quad->x3), &interpolation, &flag);
            previous = current;
            if (flag < 0) continue;

            const auto left  = i == 1 ? RGB8{} : color;
            const auto right = i == POINT_COUNT - 1 ? RGB8{} : color;
            libgpu_SetPolyGT4(quad);
            libgpu_SetSemiTrans(quad, 1);

            quad->r0 = left.red / 2;
            quad->g0 = left.green / 2;
            quad->b0 = left.blue / 2;
            quad->r1 = right.red / 2;
            quad->g1 = right.green / 2;
            quad->b1 = right.blue / 2;
            quad->r2 = left.red;
            quad->g2 = left.green;
            quad->b2 = left.blue;
            quad->r3 = right.red;
            quad->g3 = right.green;
            quad->b3 = right.blue;
            quad->pad1 = 0;
            quad->pad2 = 0;
            quad->pad4 = 0;

            quad->u0 = uv[0].u;
            quad->v0 = uv[0].v;
            quad->u1 = uv[1].u;
            quad->v1 = uv[1].v;
            quad->u2 = uv[2].u;
            quad->v2 = uv[2].v;
            quad->u3 = uv[3].u;
            quad->v3 = uv[3].v;
            quad->clut  = texture.clutPage + 0x80;
            quad->tpage = texture.pixelPage | 0x20;
            libgpu_AddPrim(ACTIVE_ORDERING_TABLE->origin + (depth >> 2), quad);
            libgs_GsSetWorkBase(quad + 1);
        }
    }
}
