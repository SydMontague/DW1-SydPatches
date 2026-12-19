#include "../extern/libc.hpp"
#include "Operands.hpp"

extern "C"
{
    void EFE_ENTRY(printDebugValue)()
    {
        printf("%d\n", EFEOperands::pop());
    }
}
