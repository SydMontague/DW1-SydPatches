#pragma once
#include "extern/dw1.hpp"
#include "extern/stddef.hpp"

extern "C"
{
    void startFeedingItem(ItemType item);
    void initializeStatusObjects();
    void handlePoopWeightLoss(DigimonType type);
    void setFoodTimer(DigimonType type);
    void renderPoop(int32_t instanceId);
    void setupPartnerOnWarp(int32_t posX, int32_t posY, int32_t posZ, int32_t rotation);
    void tickConditionBoundaries();
    void handlePostBattleTiredness();
    void setPartnerIdling();
    void initializePartnerWaypoint();
    void Partner_tickCollision();
    void tickPartnerWaypoints();
    void Partner_setFullState(uint8_t state, uint8_t substate);
    void Partner_setState(uint8_t state);
    void Partner_setSubState(uint8_t state);
    uint8_t Partner_getState();
    uint8_t Partner_getSubState();
    void learnMove(uint8_t move);
    bool hasMove(int32_t move);
    void initializePartner(DigimonType type,
                           int32_t posX,
                           int32_t posY,
                           int32_t posZ,
                           int32_t rotX,
                           int32_t rotY,
                           int32_t rotZ);
    void setImmortalHour();
    void unlearnMove(uint32_t move);
    void skipHours(uint32_t amount);
    void callDigimonRoutine(int32_t routine);
}
