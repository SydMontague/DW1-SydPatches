#include "../Map.hpp"
#include "Operands.hpp"

extern "C"
{
    void EFE_ENTRY(getViewportDistance)()
    {
        *EFEOperands::popPointer<uint32_t>() = VIEWPORT_DISTANCE;
    }

    void EFE_ENTRY(disableMapLayer)()
    {
        setMapLayerEnabled(0);
    }
}
