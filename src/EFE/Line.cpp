#include "../UIElements.hpp"
#include "Operands.hpp"

extern "C" void EFE_ENTRY(renderEFELine)()
{
    using namespace EFEOperands;
    const auto flags = pop();
    const auto depth = pop();
    const auto* rgb  = popPointer<const int32_t>();
    const auto y1    = pop();
    const auto x1    = pop();
    const auto y0    = pop();
    const auto x0    = pop();

    if (depth <= 32 || depth >= 4096) return;

    const bool blended = (flags & 0x20) != 0;
    const auto channel = [blended](int32_t value) -> uint8_t { return blended ? value / 2 : value; };
    const RGB8 color{channel(rgb[0]), channel(rgb[1]), channel(rgb[2])};
    if (!blended) {
        drawLine2P(color.asUint32(), x0, y0, x1, y1, depth, 0);
        return;
    }

    static constexpr Position OFFSETS[] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};
    for (const auto& offset : OFFSETS)
        drawLine2P(color.asUint32(), x0 + offset.x, y0 + offset.y, x1 + offset.x, y1 + offset.y, depth, 5);
}
