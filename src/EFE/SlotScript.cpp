#include "Loading.hpp"

namespace
{
    constexpr int32_t SLOT_COUNT = sizeof(EFE_LOADED_MOVE_DATA) / sizeof(EFE_LOADED_MOVE_DATA[0]);
} // namespace

extern "C"
{
    int32_t EFE_ENTRY(startEFE)(int32_t index)
    {
        if (index < 0 || index >= SLOT_COUNT) return -1;
        if (EFE_LOADED_MOVE_DATA[index] < 0) return -1;

        auto& slot            = EFE_SLOT_BASE[index];
        EFE_INSTANCE_BASE     = nullptr;
        EFE_CURRENT_SLOT      = &slot;
        EFE_SCRIPT_BASE       = slot.activeFile;
        EFE_CURRENT_SUBEFFECT = slot.subEffects;
        EFE_SCRIPT_RESULT     = -1;
        return EFE_runScript(slot.runInstruction);
    }

    void EFE_ENTRY(stopEFESubEffect)(int32_t slotIndex, int32_t subEffectIndex)
    {
        if (subEffectIndex < 0 || slotIndex < 0 || slotIndex >= SLOT_COUNT) return;

        auto& sub             = EFE_SLOT_BASE[slotIndex].subEffects[subEffectIndex];
        EFE_CURRENT_SUBEFFECT = &sub;
        sub.tickInstruction   = nullptr;
        sub.instance->frame   = -1;
    }

    void EFE_ENTRY(markEFEFinished)()
    {
        // Scripts still call subopcode 95, but vanilla only updated an unused flag.
    }
}
