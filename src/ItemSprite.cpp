
#include "Math.hpp"
#include "UIElements.hpp"
#include "extern/dw1.hpp"
#include "extern/libgte.hpp"

namespace
{
    constexpr dtl::array<int8_t, 128> ITEM_CLUT_DATA{
        0,  1,  18, 3,  4,  8,  6,  0,  8,  6, 7,  4,  8,  9,  9,  10, 4,  11, 8,  12, 8,  11, 13, 10, 4,  14,
        6,  0,  4,  15, 14, 8,  8,  11, 14, 8, 16, 21, 17, 17, 17, 18, 19, 11, 9,  14, 21, 2,  3,  21, 16, 18,
        20, 11, 11, 1,  12, 4,  11, 7,  0,  2, 14, 20, 13, 13, 13, 13, 15, 8,  11, 5,  12, 1,  2,  4,  4,  5,
        4,  5,  16, 4,  5,  16, 22, 21, 12, 4, 12, 23, 23, 5,  8,  12, 5,  3,  14, 17, 4,  10, 19, 10, 4,  4,
        4,  10, 23, 5,  4,  16, 5,  10, 4,  7, 8,  14, 20, 9,  4,  16, 4,  23, 21, 4,  9,  4,  4,  4,
    };

    void setItemTexture(POLY_FT4* prim, ItemType item)
    {
        auto col = static_cast<int32_t>(item) % 16;
        auto row = static_cast<int32_t>(item) / 16;

        auto width  = col != 15 ? 16 : 15;
        auto height = row != 15 ? 16 : 15;

        setUVDataPolyFT4(prim, col * 16, row * 16, width, height);
        prim->clut = getClut(0xe0, ITEM_CLUT_DATA[static_cast<int32_t>(item)] + 0x1e8);
    }

} // namespace

void renderItemSprite(ItemType type, const SVector& pos)
{
    auto mapPos = getMapPosition(pos);
    auto width  = (VIEWPORT_DISTANCE << 7) / mapPos.depth;
    auto layer  = mapPos.depth >> 4;

    if (layer >= 0x1000 || layer <= 0) return;

    auto prim = reinterpret_cast<POLY_FT4*>(libgs_GsGetWorkBase());
    libgpu_SetPolyFT4(prim);
    prim->r0    = 0x80;
    prim->g0    = 0x80;
    prim->b0    = 0x80;
    prim->tpage = 5;
    setItemTexture(prim, type);
    // vanilla modifies the UV when width is larger than 32, but that seems to be redundant?

    setPosDataPolyFT4(prim, mapPos.screenX - width / 2, mapPos.screenY - width / 2, width, width);
    libgpu_AddPrim(ACTIVE_ORDERING_TABLE->origin + layer, prim);
    libgs_GsSetWorkBase(prim + 1);
}

extern "C"
{
    void renderItemSprite(ItemType type, int16_t posX, int16_t posY, int32_t depth)
    {
        auto prim = reinterpret_cast<POLY_FT4*>(libgs_GsGetWorkBase());
        libgpu_SetPolyFT4(prim);
        prim->r0    = 128;
        prim->g0    = 128;
        prim->b0    = 128;
        prim->tpage = 5;
        setItemTexture(prim, type);

        setPosDataPolyFT4(prim, posX, posY, prim->u1 - prim->u0, prim->v2 - prim->v0);
        libgpu_AddPrim(ACTIVE_ORDERING_TABLE->origin + depth, prim);
        libgs_GsSetWorkBase(prim + 1);
    }
}
