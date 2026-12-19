#include "../Matrix.hpp"
#include "Operands.hpp"

extern "C"
{
    void EFE_ENTRY(getRandomInRange)()
    {
        const auto max = EFEOperands::pop();
        const auto min = EFEOperands::pop();
        auto* out      = EFEOperands::popPointer<int32_t>();
        *out           = customRandom(min, max);
    }
}
