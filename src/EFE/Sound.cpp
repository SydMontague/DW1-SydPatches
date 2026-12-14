#include "../Sound.hpp"
#include "Engine.hpp"

extern "C"
{
    // Keep the ten-record search and clear loops from unrolling in each overlay.
    [[gnu::optimize("Os")]]
    void EFE_ENTRY(playEFESound)()
    {
        const auto id = EFEOperands::pop();
        if (id < 0) return;

        // Track these requests for cleanup when their subeffect ends.
        if (id != 18 && id != 32 && id != 33 && id != 34) {
            playSound(8, id);
            return;
        }

        for (auto& sound : EFE_SOUND_RECORDS) {
            if (sound.mask < 0) {
                sound.mask  = playSound2(8, id);
                sound.owner = EFE_CURRENT_SUBEFFECT;
                return;
            }
        }
    }

    [[gnu::optimize("Os")]]
    void EFE_clearSoundChannels()
    {
        for (auto& sound : EFE_SOUND_RECORDS)
            sound.mask = -1;
    }

    void EFE_stopSounds()
    {
        for (auto& sound : EFE_SOUND_RECORDS) {
            if (sound.mask < 0) continue;
            stopSoundMask(sound.mask);
            sound.mask = -1;
        }
    }
}
