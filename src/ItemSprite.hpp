

#include "extern/dw1.hpp"

void renderItemSprite(ItemType type, const SVector& pos);

extern "C"
{
    void renderItemSprite(ItemType type, int16_t posX, int16_t posY, int32_t depth);
}
