#pragma once

#include "Loading.hpp"

inline uint8_t* advanceToNextWord(uint8_t* arena)
{
    // Vanilla reserves a whole word even when the input is already aligned.
    return arena + (4 - (reinterpret_cast<uint32_t>(arena) & 3));
}

extern "C"
{
    void EFE_tickEngine(int32_t);
    void EFE_renderEngine(int32_t);
    uint8_t* EFE_initializeEngine(uint8_t* arena);
    void EFE_removeEngine();
    void EFE_initializeSubOpcodes();
    uint8_t* EFE_initializeParticleEmitters(uint8_t* arena);
    void EFE_tickParticleEmitters();
    void EFE_renderParticleEmitters();
    uint8_t* initializeFlashData(uint8_t* arena);
    uint8_t* EFE_initializeFlatBullets(uint8_t* arena);
    void EFE_removeAllFlatBullets();
    void EFE_tickUVAnimation(int32_t index);
    void EFE_clearSoundChannels();
    void EFE_stopSounds();
}
