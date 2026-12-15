#include "../CloudFX.hpp"
#include "../EntityParticleFX.hpp"
#include "Operands.hpp"

extern "C"
{
    void EFE_ENTRY(addCloudEffect)()
    {
        auto position = EFEHelpers::toShortVector(EFEOperands::popPointer<const int32_t>());
        createCloudFX(&position);
    }

    void EFE_ENTRY(addSourceEntityParticleFX)()
    {
        const auto timer = EFEOperands::pop();
        addEntityParticleFX(EFE_CURRENT_SUBEFFECT->sourceEntity, timer);
    }
}
