#pragma once

#include "extern/dw1.hpp"

extern "C"
{
    void allocateItemMenuBox(ItemMenuBox** data,
                             uint32_t bufferSize,
                             int32_t numSlots,
                             int16_t xOffset,
                             int16_t yOffset,
                             int32_t width,
                             int32_t height);
    void showShopkeeperTextbox(int32_t line, int32_t speaker, int32_t textboxId);
    void destroyItemMenuBox(ItemMenuBox** data);
    void showShopkeepSelection(int32_t boxId, int32_t speaker, int32_t selectionCount, uint32_t* result);
    void createItemMenu();
    void createCardMenu();
    bool isItemMenuBoxBusy(ItemMenuBox* box);
    ItemMenuBox* getItemMenuFromType(uint8_t type);
    void itemMenuCursorTop(ItemMenuBox* menu, int32_t count, int32_t mode);
    void itemMenuCursorBottom(ItemMenuBox* menu, int32_t count, int32_t mode);
    void itemMenuCursorUp(ItemMenuBox* menu, int32_t mode);
    void itemMenuCursorDown(ItemMenuBox* menu, int32_t mode);
    void renderItemMenuSprite(int16_t depth, int32_t id, int16_t posX, int16_t posY);
    void renderItemMenuScrollBar(ItemMenuBox* menu);
    void renderItemMenuItemList(ItemMenuBox* menu,
                                int16_t stringX,
                                int16_t stringY,
                                int16_t spriteX,
                                int16_t spriteY,
                                int32_t spriteType);
    void playShopSoundOnlyInSavannah();
    void terminateString(uint8_t* line, bool withNewLine);
    void openShop();
    void openDiscardItem();
    void itemMenuCursorMoveToBottom(ItemMenuBox* menu);
    void itemMenuCursorMoveToTop(ItemMenuBox* menu);
    void updateItemMenuStrings(ItemMenuBox* menu, int32_t lineStart, int32_t mode);
}

void openMeritShop();
void renderCardSprite(uint8_t cardId, int16_t posX, int16_t posY, int32_t depth);
bool handleItemMenuScrollInput(ItemMenuBox* menu, int32_t count, int32_t mode);
void initItemMenuBox(ItemMenuBox* menu, int8_t textboxId, uint8_t stringOffset);
