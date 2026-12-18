#include "../DigimonData.hpp"
#include "Operands.hpp"

extern EFEBoneOffset* EFE_BONE_OFFSET;

namespace
{
    struct TechCompatibility
    {
        int16_t type;
        EFEBoneOffset boneOffset;
    };

    static_assert(sizeof(TechCompatibility) == 10);
} // namespace

extern "C"
{
    void EFE_ENTRY(checkTechCompatibility)()
    {
        auto& sub       = *EFE_CURRENT_SUBEFFECT;
        const auto type = static_cast<int16_t>(getOriginalType(sub.sourceEntity->type));
        auto* entry     = EFEOperands::popPointer<TechCompatibility>();

        while (entry->type != type) {
            if (entry->type < 0) {
                EFE_SCRIPT_RESULT       = -1;
                EFE_INSTRUCTION_POINTER = nullptr;
                break;
            }
            ++entry;
        }

        // also selects the offset of the terminating entry when no matching entry was found
        EFE_BONE_OFFSET = &entry->boneOffset;
        sub.boneOffset  = EFE_BONE_OFFSET;
    }
}
