#pragma once

#include "Effects.hpp"
#include "Helper.hpp"

struct CombatSpark
{
    SVector left;
    SVector right;
};

template<size_t N>
inline void renderCombatSparks(const dtl::array<CombatSpark, N>& sparks, SVector& center, int32_t scale, RGB8 color)
{
    auto endpoint = [&](const SVector& direction) {
        auto point = center;
        point.x += direction.x * scale / 4096;
        point.y += direction.y * scale / 4096;
        point.z += direction.z * scale / 4096;
        return point;
    };

    for (const auto& spark : sparks) {
        auto* prim = static_cast<POLY_FT3*>(libgs_GsGetWorkBase());
        libgpu_SetPolyFT3(prim);
        libgpu_SetSemiTrans(prim, 1);
        prim->r0    = color.red;
        prim->g0    = color.green;
        prim->b0    = color.blue;
        prim->tpage = getTPage(0, 1, 768, 256);
        prim->clut  = getClut(192, 489);
        prim->u0 = prim->u2 = 48;
        prim->v0 = prim->v1 = 168;
        prim->u1            = 55;
        prim->v2            = 175;
        auto left           = endpoint(spark.left);
        auto right          = endpoint(spark.right);
        addScreenPolyFT3(prim, &center, &left, &right);
    }
}
