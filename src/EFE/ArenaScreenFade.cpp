#include "../EFE.hpp"
#include "Operands.hpp"

extern "C" void EFE_ENTRY(renderScreenFade)()
{
    EFE_modifySomeImage(EFEOperands::pop());
}
