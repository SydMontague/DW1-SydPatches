#include "../Effects.hpp"
#include "Loading.hpp"

extern "C" void EFE_ENTRY(renderParticleFlashSprite)()
{
    using EFEOperands::pop;
    const auto& texture = *EFE_CURRENT_SLOT->model;
    const auto row      = static_cast<uint32_t>(pop());
    ParticleFlashData flash;
    flash.depth       = pop();
    flash.scale       = static_cast<int16_t>(pop());
    flash.sizeY       = pop();
    flash.sizeX       = pop();
    flash.vBase       = texture.pixelOffsetY + pop();
    flash.uBase       = texture.pixelOffsetX + pop();
    flash.screenPos.y = pop();
    flash.screenPos.x = pop();

    if (flash.depth < 10 || flash.depth >= 4096) return;

    flash.tpage      = texture.pixelPage | 0x20;
    flash.clut       = texture.clutPage + (row << 6);
    flash.red        = 0x80;
    flash.green      = 0x80;
    flash.blue       = 0x80;
    flash.colorScale = 0x80;
    renderParticleFlash(&flash);
}
