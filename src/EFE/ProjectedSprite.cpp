#include "Loading.hpp"

namespace
{
    using EFEOperands::pop;

    void drawProjectedSprite(GsSPRITE& sprite, SVector point)
    {
        libgs_GsSetLsMatrix(&libgs_REFERENCE_MATRIX);
        ScreenCoord screen;
        int32_t interpolation;
        int32_t flag;
        const auto depth  = libgte_RotTransPers(&point, &screen.raw, &interpolation, &flag);
        const auto bucket = (depth - 10) >> 2;
        if (flag < 0 || bucket < 32 || bucket >= 4096) return;

        sprite.x      = screen.x;
        sprite.y      = screen.y;
        sprite.scaleX = (sprite.scaleX * VIEWPORT_DISTANCE * 32) / depth;
        sprite.scaleY = (sprite.scaleY * VIEWPORT_DISTANCE * 32) / depth;
        libgs_GsSortSprite(&sprite, ACTIVE_ORDERING_TABLE, bucket);
    }

    void readAndDrawSprite(GsSPRITE& sprite, int16_t clutRowOffset)
    {
        const auto& texture = *EFE_CURRENT_SLOT->model;
        const auto clut     = static_cast<uint16_t>(texture.clutPage);
        sprite.tpage        = texture.pixelPage | 0x20;
        sprite.clutX        = (clut & 63) << 4;
        sprite.clutY        = (clut >> 6) + clutRowOffset;
        sprite.v            = texture.pixelOffsetY + pop();
        sprite.u            = texture.pixelOffsetX + pop();
        sprite.scaleY       = pop();
        sprite.scaleX       = pop();

        const auto* color = EFEOperands::popPointer<const int32_t>();
        sprite.r          = color[0];
        sprite.g          = color[1];
        sprite.b          = color[2];
        auto point        = EFEHelpers::toShortVector(EFEOperands::popPointer<const int32_t>());
        drawProjectedSprite(sprite, point);
    }
} // namespace

extern "C"
{
    void EFE_ENTRY(renderCenteredSprite)()
    {
        const auto yExtent = pop();
        const auto xExtent = pop();

        GsSPRITE sprite;
        sprite.width     = xExtent + 1;
        sprite.height    = yExtent + 1;
        sprite.mx        = xExtent / 2;
        sprite.my        = yExtent / 2;
        sprite.rotate    = 0;
        sprite.attribute = 0x50000000;
        readAndDrawSprite(sprite, 0);
    }

    void EFE_ENTRY(renderProjectedSprite)()
    {
        const auto clutRowOffset = static_cast<int16_t>(pop());
        GsSPRITE sprite;
        sprite.attribute = static_cast<uint32_t>(pop()) << 28;
        sprite.rotate    = static_cast<uint32_t>(pop()) << 12;
        sprite.my        = pop();
        sprite.mx        = pop();
        sprite.height    = pop();
        sprite.width     = pop();
        readAndDrawSprite(sprite, clutRowOffset);
    }
}
