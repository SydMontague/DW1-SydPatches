#include "../UIElements.hpp"
#include "Loading.hpp"

namespace
{
    struct ParallaxSprite
    {
        int16_t size;
        int16_t x;
        int16_t y;
        int16_t scale;
        int16_t u;
    };

    constexpr int32_t TILE_SIZE = 32;
    constexpr int32_t COLUMNS   = 11;
    constexpr int32_t ROWS      = 9;
} // namespace

extern "C"
{
    void EFE_ENTRY(renderScrollingBackground)()
    {
        using namespace EFEOperands;
        const auto tint     = pop();
        auto scrollY        = pop() % 256;
        auto scrollX        = pop() % 320;
        const auto* offsets = popPointer<const int16_t>();
        const auto* tiles   = popPointer<const int8_t>();

        if (scrollX < 0) scrollX += 320;
        if (scrollY < 0) scrollY += 256;

        const auto& texture = *EFE_CURRENT_SLOT->model;
        auto* quad          = static_cast<POLY_FT4*>(libgs_GsGetWorkBase());
        const auto left     = scrollX % TILE_SIZE - 192;
        const auto top      = scrollY % TILE_SIZE - 152;
        for (int row = 0; row < ROWS; ++row) {
            const auto* line = tiles + (scrollY / TILE_SIZE + row) % ROWS * COLUMNS;
            for (int col = 0; col < COLUMNS; ++col) {
                const auto tile = line[(scrollX / TILE_SIZE + col) % COLUMNS];
                libgpu_SetPolyFT4(quad);
                libgpu_SetSemiTrans(quad, 1);
                quad->r0    = tint;
                quad->g0    = tint;
                quad->b0    = tint;
                quad->clut  = texture.clutPage;
                quad->tpage = texture.pixelPage | 0x20;
                setUVDataPolyFT4(quad,
                                 texture.pixelOffsetX + offsets[tile],
                                 texture.pixelOffsetY,
                                 TILE_SIZE - 1,
                                 TILE_SIZE - 1);
                setPosDataPolyFT4(quad, left + col * TILE_SIZE, top + row * TILE_SIZE, TILE_SIZE, TILE_SIZE);
                libgpu_AddPrim(ACTIVE_ORDERING_TABLE->origin + 30, quad++);
            }
        }
        libgs_GsSetWorkBase(quad);
    }

    void EFE_ENTRY(renderParallaxSprites)()
    {
        using namespace EFEOperands;
        const auto offsetY  = pop();
        const auto offsetX  = pop();
        const auto* sprite  = popPointer<const ParallaxSprite>();
        const auto& texture = *EFE_CURRENT_SLOT->model;
        auto* quad          = static_cast<POLY_FT4*>(libgs_GsGetWorkBase());
        for (; sprite->size >= 0; ++sprite) {
            auto x = static_cast<int16_t>((sprite->scale * (sprite->x + offsetX)) >> 7) % 400;
            auto y = static_cast<int16_t>((sprite->scale * (sprite->y + offsetY)) >> 7) % 320;
            // Vanilla wraps negative coordinates 40 pixels short of the full span.
            if (x < 0) x += 360;
            if (y < 0) y += 280;
            const auto size = (sprite->size * sprite->scale) >> 8;
            libgpu_SetPolyFT4(quad);
            quad->r0    = 128;
            quad->g0    = 128;
            quad->b0    = 128;
            quad->clut  = texture.clutPage + 64;
            quad->tpage = texture.pixelPage | 0x20;
            setUVDataPolyFT4(quad,
                             texture.pixelOffsetX + sprite->u,
                             texture.pixelOffsetY,
                             TILE_SIZE - 1,
                             TILE_SIZE - 1);
            setPosDataPolyFT4(quad, x - 200, y - 160, size, size);
            libgpu_AddPrim(ACTIVE_ORDERING_TABLE->origin + 30, quad++);
        }
        libgs_GsSetWorkBase(quad);
    }
}
