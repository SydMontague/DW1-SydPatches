#include "../Effects.hpp"
#include "../UIElements.hpp"
#include "Loading.hpp"

namespace
{
    struct QuadMaterial
    {
        int32_t mode;
        int32_t clutRow;
        int32_t height;
        int32_t width;
        int32_t v;
        int32_t u;
        const int32_t* color;
    };

    QuadMaterial popMaterial()
    {
        using namespace EFEOperands;
        return {.mode    = pop(),
                .clutRow = pop(),
                .height  = pop(),
                .width   = pop(),
                .v       = pop(),
                .u       = pop(),
                .color   = popPointer<const int32_t>()};
    }

    POLY_FT4* prepareQuad(const QuadMaterial& material)
    {
        const auto& texture = *EFE_CURRENT_SLOT->model;
        auto* quad          = static_cast<POLY_FT4*>(libgs_GsGetWorkBase());
        libgpu_SetPolyFT4(quad);
        if (material.mode != 0) libgpu_SetSemiTrans(quad, 1);
        quad->r0    = material.color[0];
        quad->g0    = material.color[1];
        quad->b0    = material.color[2];
        quad->tpage = texture.pixelPage | material.mode;
        quad->clut  = texture.clutPage + material.clutRow * 64;
        setUVDataPolyFT4(quad,
                         texture.pixelOffsetX + material.u,
                         texture.pixelOffsetY + material.v,
                         material.width,
                         material.height);
        return quad;
    }
} // namespace

extern "C"
{
    void EFE_ENTRY(render2DTexturedQuad)()
    {
        using namespace EFEOperands;
        auto material    = popMaterial();
        const auto depth = pop();
        const auto d     = pop();
        const auto c     = pop();
        const auto b     = pop();
        const auto a     = pop();
        if (depth <= 32 || depth >= 4096) return;

        // A negative mode selects four XY pointers instead of a rectangle.
        const bool corners = material.mode < 0;
        if (corners) material.mode = static_cast<uint16_t>(-material.mode);
        auto* quad = prepareQuad(material);
        if (corners) {
            const auto* p0 = reinterpret_cast<const int32_t*>(a);
            const auto* p1 = reinterpret_cast<const int32_t*>(b);
            const auto* p2 = reinterpret_cast<const int32_t*>(c);
            const auto* p3 = reinterpret_cast<const int32_t*>(d);
            quad->x0       = p0[0];
            quad->y0       = p0[1];
            quad->x1       = p1[0];
            quad->y1       = p1[1];
            quad->x2       = p2[0];
            quad->y2       = p2[1];
            quad->x3       = p3[0];
            quad->y3       = p3[1];
        }
        else
            setPosDataPolyFT4(quad, a, b, c, d);
        libgpu_AddPrim(ACTIVE_ORDERING_TABLE->origin + depth, quad);
        libgs_GsSetWorkBase(quad + 1);
    }

    void EFE_ENTRY(render3DTexturedQuad)()
    {
        using EFEHelpers::toShortVector;
        using EFEOperands::popPointer;
        const auto material = popMaterial();
        auto p3             = toShortVector(popPointer<const int32_t>());
        auto p2             = toShortVector(popPointer<const int32_t>());
        auto p1             = toShortVector(popPointer<const int32_t>());
        auto p0             = toShortVector(popPointer<const int32_t>());
        addScreenPolyFT4(prepareQuad(material), &p0, &p1, &p2, &p3);
    }
}
