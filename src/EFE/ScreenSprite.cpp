#include "Loading.hpp"

extern "C" void EFE_ENTRY(renderScreenSprite)()
{
    using EFEOperands::pop;
    const auto& texture = *EFE_CURRENT_SLOT->model;
    const auto row      = pop();
    GsSPRITE sprite;
    sprite.scaleY    = pop();
    sprite.scaleX    = pop();
    const auto depth = pop();
    sprite.rotate    = static_cast<uint32_t>(pop()) << 12;
    sprite.my        = pop();
    sprite.mx        = pop();
    sprite.height    = pop();
    sprite.width     = pop();
    sprite.v         = texture.pixelOffsetY + pop();
    sprite.u         = texture.pixelOffsetX + pop();
    sprite.y         = pop();
    sprite.x         = pop();

    if (depth < 0 || depth >= 4096) return;

    auto rowOffset = static_cast<uint16_t>(row);
    if (row < 0) {
        sprite.x += 160 - DRAWING_OFFSET_X;
        sprite.y += 120 - DRAWING_OFFSET_Y;
        rowOffset = -rowOffset;
    }

    const auto clut  = static_cast<uint16_t>(texture.clutPage);
    sprite.attribute = 0x50000000;
    sprite.tpage     = texture.pixelPage | 0x20;
    sprite.clutX     = (clut & 63) << 4;
    sprite.clutY     = (clut >> 6) + rowOffset;
    sprite.r         = 0x80;
    sprite.g         = 0x80;
    sprite.b         = 0x80;
    libgs_GsSortSprite(&sprite, ACTIVE_ORDERING_TABLE, depth);
}
