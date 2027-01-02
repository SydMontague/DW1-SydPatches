#pragma once
#include "dw1.hpp"

extern "C"
{
    extern const dtl::array<EFEOpcodeHandler, 18> BTL_EFE_PRIMARY_OPCODES;
    extern const dtl::array<EFEOpcodeEntry, 97> BTL_EFE_SUBOPCODE_ENTRIES;
    extern dtl::array<EFEOpcodeHandler, 97> BTL_EFE_SUBOPCODES;
    extern const dtl::array<EFEComparison, 6> BTL_EFE_COMPARISONS;

    extern uint8_t BTL_EMBEDDED_TEXTURE1;
    extern TMDModel BTL_FINISHER_MODEL;
    extern TMDModel BTL_CONFUSION_MODEL;
    extern TMDModel BTL_STUN_MODEL;
    extern TMDModel BTL_BUFF_MODEL;
    extern dtl::array<uint8_t, 1024> BTL_END_BOX_TEXTBUFFER;

    BattleResult BTL_battleMain();
    bool BTL_isFighterDefeated(int32_t fighterId);
    int32_t BTL_startEFE(int32_t slot);
    void BTL_cancelActiveEffect(DigimonEntity* entity, FighterData* fighter);
    void BTL_healStatusEffect(bool isVarious);
    void BTL_removeDeathCountdown();

    void BTL_initializeBattleItemParticles();
    void BTL_initializeBuffDisk();
    void BTL_initializeBuffRings();
    void BTL_initializePoisonBubble();
    void BTL_initializeFinisherAuraModel(uint8_t* texture, TMDModel* model);
    void BTL_initializeConfusionEffect(TMDModel* model);
    void BTL_initializeStunEffect(TMDModel* model);
    void BTL_initializeEFEEngine(void*);
    void BTL_loadMoveEFE(const int16_t* moves, int16_t* effectIds, int8_t* status);
    void BTL_appendMoveLearnedText(int move);
    void BTL_tickBattleEndText();
    void BTL_renderBattleEndText(int32_t layer);
    void BTL_initializeBattleEndText(int32_t vOffset, int16_t unk2, RECT* pos);
    void BTL_appendItemDroppedText(Entity* entity);
    void BTL_appendInjuredText(uint8_t* entity);
    void BTL_appendCommandLearnedText();
    void BTL_appendMPBonusText();
    void BTL_battleTickFrame();
    void BTL_drawBattleEndText(bool isDrawing);
    bool BTL_isEndBoxTextFinished();
    int32_t BTL_addItemParticles(Entity* entity);
    int32_t BTL_addBuffDiskEffect(Entity* entity);
    void BTL_getRemainingEnemies(Entity* selfEntity, int16_t* aliveArray, int16_t* aliveCount);
    void BTL_drawCommandShout(BattleCommand command);
}
