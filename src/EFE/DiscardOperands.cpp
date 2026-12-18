#include "Helpers.hpp"

extern "C"
{
    void EFE_ENTRY(discardEFEOperand)()
    {
        EFE_DATA_STACK -= sizeof(int32_t);
    }

    void EFE_ENTRY(discardEFEOperandPair)()
    {
        EFE_DATA_STACK -= 2 * sizeof(int32_t);
    }
}
