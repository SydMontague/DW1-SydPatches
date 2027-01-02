#pragma once
#include "dw1.hpp"
#include "libgte.hpp"

extern "C"
{
    extern const dtl::array<EFEOpcodeHandler, 18> VS_EFE_PRIMARY_OPCODES;
    extern const dtl::array<EFEOpcodeEntry, 97> VS_EFE_SUBOPCODE_ENTRIES;
    extern dtl::array<EFEOpcodeHandler, 97> VS_EFE_SUBOPCODES;
    extern const dtl::array<EFEComparison, 6> VS_EFE_COMPARISONS;

    extern DigimonEntity* VS_CAMERA_ATTACKER;
    extern Vector INTRO_TARGET_POS;
    extern dtl::array<dtl::array<uint8_t, 14>, 116> VS__INTRO_DIGIMON_NAMES;
    extern dtl::array<int8_t, 5> VS__SELECTED_P1;
    extern dtl::array<int8_t, 5> VS__SELECTED_P2;
    extern uint8_t VS_NUM_BATTLES;
    extern int8_t VS_SELECTED_STAGE;
    extern int16_t VS_CURRENT_BATTLE;

    void VS__setupIntroCamera(Entity* entity, int32_t distance, int32_t spot);
    void VS__tickFrame();
    void VS__addTimer(int32_t seconds);
    void VS__addHPMPBar(int32_t player);
    void VS__addCommandBar(int32_t player);
    uint8_t* VS_initializeEFEEngine(uint8_t*);
    void VS_loadMoveEFE(const int16_t* moves, int16_t* effectIds, int8_t* status);
    void VS__addBattleTextIn();
    void VS__addBattleTextOut();
    void VS__removeBattleTextIn();
    void VS__removeBattleTextOut();
    int32_t VS__isBattleTextFinished();
    void VS__trySetAttackerCamera(DigimonEntity* entity, int32_t random, int32_t range);
    void VS__setMoveAnim(DigimonEntity* entity, FighterData* fighter, int32_t playerId, uint8_t moveSlot);
    void VS__setChargeupFlag(DigimonEntity* entity, FighterData* fighter, uint8_t move);
    bool VS_isMoveUsable(DigimonEntity* entity, const FighterData* fighter, int32_t moveSlot);
    int32_t VS__getMoveCommandModerate(int32_t playerId, uint16_t* data);
    int32_t VS__getMoveCommandAttack(int32_t playerId, uint16_t* data);
    int32_t VS__getMoveCommandYourCall(DigimonEntity* entity, FighterData* fighter, int32_t playerId);
    void VS__handleConfusion(DigimonEntity* entity, FighterData* fighter, int32_t playerId);
    void VS__removeAllStatusFX(DigimonEntity* entity, FighterData* fighter);
    void VS__tickGettingHit();
    void VS__tickStatusEffects();
    void VS__trySetVictimCamera(DigimonEntity* entity, int cameraPosition);
    void VS__initializeDrawModel();
    void VS__addWinLossDrawWindow();
    int32_t VS__checkWinLossDrawTimer();
    void VS__removeWinLossDrawWindow();
    void VS__removeHPMPBar(int32_t playerId);
    void VS__removeCommandBar(int32_t playerId);
    void VS__removeVSTimer();
    void VS_removeAllStunEffects();
    void VS_removeAllFinisherAuras();
    void VS_removeAllPoisonEffects();
    void VS_removeAllFlatBullets();
    int32_t VS_startEFE(int32_t slot);
    void VS_cancelActiveEffect(DigimonEntity* entity, FighterData* fighter);
    void VS_removeEFEEngine();
    void VS__resetDumbCooldownTimers(FighterData* fighter);
    void VS__tickDigimonAttackSelf(DigimonEntity* self, DigimonEntity* other, FighterData* fighter);
    void VS__addFinisherBar(int32_t fighterId);
    int32_t VS_addFinisherAura(Entity* owner, int16_t duration);
    int32_t VS__canUseAOE(DigimonEntity* self, FighterData* data);
    void VS_executeMove(DigimonEntity* self, DigimonEntity* other, FighterData* data);
    void VS__addFinisherValue(FighterData* fighter, int32_t value);
    int32_t VS_addFlatBullet(Entity* owner);
    void VS__removeWinLossWindow();
    void VS__startBattle();
}
