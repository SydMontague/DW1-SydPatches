#include "ItemMenu.hpp"
#include "BitsBox.hpp"
#include "Font.hpp"
#include "Helper.hpp"
#include "Input.hpp"
#include "Inventory.hpp"
#include "InventoryUI.hpp"
#include "ItemDescriptionBox.hpp"
#include "ItemMenuAmountBox.hpp"
#include "ItemSprite.hpp"
#include "MapData.hpp"
#include "MusicNameList.hpp"
#include "RecycleShop.hpp"
#include "Script.hpp"
#include "SingleCardConfirmMenu.hpp"
#include "Sound.hpp"
#include "UIElements.hpp"
#include "VanillaText.hpp"
#include "VanillaTextbox.hpp"
#include "constants.hpp"
#include "extern/dtl/algorithm.hpp"
#include "extern/dw1.hpp"
#include "extern/libgpu.hpp"
#include "extern/libgs.hpp"

namespace
{
    constexpr auto BUYABLE_TRIGGER_START = 0x180;

    constexpr dtl::array<Sprite, 7> itemMenuSprites{{
        {
            .uvX          = 0x200,
            .uvV          = 0x1A2,
            .width        = 20,
            .height       = 7,
            .texture_page = 5,
            .clut         = getClut(0x60, 0x1EC),
        },
        {
            .uvX          = 0x214,
            .uvV          = 0x1A2,
            .width        = 20,
            .height       = 7,
            .texture_page = 5,
            .clut         = getClut(0x60, 0x1EC),
        },
        {
            .uvX          = 0x250,
            .uvV          = 0x1B0,
            .width        = 20,
            .height       = 7,
            .texture_page = 5,
            .clut         = getClut(0x60, 0x1EC),
        },
        {
            .uvX          = 0x264,
            .uvV          = 0x1B0,
            .width        = 22,
            .height       = 7,
            .texture_page = 5,
            .clut         = getClut(0x60, 0x1EC),
        },
        {
            .uvX          = 0x228,
            .uvV          = 0x1A2,
            .width        = 12,
            .height       = 7,
            .texture_page = 5,
            .clut         = getClut(0x60, 0x1EC),
        },
        {
            .uvX          = 0x234,
            .uvV          = 0x1A2,
            .width        = 20,
            .height       = 7,
            .texture_page = 5,
            .clut         = getClut(0x60, 0x1EC),
        },
        {
            .uvX          = 0x238,
            .uvV          = 0x1B0,
            .width        = 20,
            .height       = 7,
            .texture_page = 5,
            .clut         = getClut(0x60, 0x1EC),
        },
    }};

    bool readSelectedItemMerit()
    {
        auto menu      = getItemMenuFromType(ITEM_MENU_TYPE);
        auto item      = menu->scrollOffset + menu->cursorOffset;
        auto& entry    = reinterpret_cast<ItemMenuSellEntry*>(menu->itemList)[item];
        SHOP_ITEM_TYPE = entry.itemType;

        if (static_cast<ItemType>(SHOP_ITEM_TYPE) == ItemType::NONE || entry.amount == 0) {
            playSound(0, 11);
            return false;
        }

        SHOP_VARIABLE       = getItem(static_cast<ItemType>(SHOP_ITEM_TYPE))->meritValue;
        SCRIPT_STATE_2      = 11;
        SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::NONE;
        playSound(0, 3);
        return true;
    }

    void shopFillBuyItemList()
    {
        bool hasSpace             = false;
        auto itemList             = reinterpret_cast<ItemMenuBuyEntry*>(ITEM_MENU_LEFT->itemList);
        ITEM_MENU_LEFT->itemCount = 0;

        for (auto i = 0; i < INVENTORY_SIZE; i++) {
            if (INVENTORY_ITEM_TYPES[i] == ItemType::NONE) {
                hasSpace = true;
                break;
            }
        }

        // TODO use reflections once possible
        for (auto i = 0; i < 128; i++) {
            auto itemType = static_cast<ItemType>(i);

            if (!isTriggerSet(BUYABLE_TRIGGER_START + i)) continue;

            ITEM_MENU_LEFT->itemCount++;
            itemList->itemType = i;
            itemList->buyable  = true;

            if (MONEY < getItem(itemType)->value)
                itemList->buyable = false;
            else {
                auto itemCount = getItemCount(itemType);
                if (itemCount == 99 || (!hasSpace && itemCount == 0)) itemList->buyable = false;
            }

            itemList++;
        }
    }

    bool hasAnythingToSell()
    {
        for (auto i = 0; i < 128; i++)
            if (isTriggerSet(0x180 + i)) return true;

        return false;
    }

    bool shopFillSellItemList()
    {
        auto canSellAnything       = false;
        auto itemList              = reinterpret_cast<ItemMenuSellEntry*>(ITEM_MENU_RIGHT->itemList);
        ITEM_MENU_RIGHT->itemCount = 0;

        for (auto i = 0; i < INVENTORY_SIZE; i++) {
            auto type   = INVENTORY_ITEM_TYPES[i];
            auto amount = INVENTORY_ITEM_AMOUNTS[i];

            if (type != ItemType::NONE && getItem(type)->dropable) {
                amount |= 0x80;
                canSellAnything = true;
            }

            ITEM_MENU_RIGHT->itemCount++;
            itemList->itemType = static_cast<uint8_t>(type);
            itemList->amount   = amount;
            itemList++;
        }

        return canSellAnything;
    }
    void tickItemMenu(int32_t)
    {
        auto menu = getItemMenuFromType(ITEM_MENU_TYPE);

        if (isItemMenuBoxBusy(menu)) return;
        if (UI_BOX_DATA[3].state != 0) return;
        if (UI_BOX_DATA[1].state != 1) return;
        if (!isXPressedAfterDialogue()) return;
        if (SHOP_VARIABLE != 0) return;
        if (SCRIPT_STATE_2 != 1) return;

        if (isKeyDown(InputButtons::BUTTON_CROSS)) {
            if (ITEM_MENU_TYPE == 5)
                createSingleCardConfirmBox(ITEM_MENU_DESCRIPTION_RECTS[ITEM_MENU_TYPE]);
            else if (ITEM_MENU_TYPE == 7)
                readSelectedItemMerit();
            else
                createItemMenuAmountBox(ITEM_MENU_DESCRIPTION_RECTS[ITEM_MENU_TYPE]);
        }
        else if (isKeyDown(InputButtons::BUTTON_TRIANGLE)) {
            if (ITEM_MENU_TYPE == 7)
                SCRIPT_STATE_2 = 10;
            else if (ITEM_MENU_TYPE == 5) {
                if (isTriggerSet(3)) {
                    writePStat(254, 255);
                    unsetTrigger(3);
                    SCRIPT_STATE_2 = 4;
                }
            }
            else
                SCRIPT_STATE_2 = 8;
            playSound(0, 4);
        }
        else if (handleItemMenuScrollInput(menu, 9, 0)) {
            // nothing to do
        }
        else if (isKeyDown(InputButtons::BUTTON_START)) {
            RECT rect = ITEM_MENU_DESCRIPTION_RECTS[ITEM_MENU_TYPE];
            createItemMenuDescriptionBox(menu, &rect, 1);
            playSound(0, 3);
        }
    }

    void renderItemMenu(int32_t)
    {
        constexpr dtl::array<int16_t, 8> selectionCursorWidths{170, 202, 202, 170, 202, 146, 146, 170};
        const auto x        = UI_BOX_DATA[1].finalPos.x;
        const auto y        = UI_BOX_DATA[1].finalPos.y;
        const auto itemPosY = y + 5;

        renderItemMenuSprite(1, 0, x + 8, itemPosY);
        if (ITEM_MENU_TYPE == 5) {
            renderItemMenuSprite(1, 3, x + 128, itemPosY);
        }
        else if (ITEM_MENU_TYPE == 7)
            renderItemMenuSprite(1, 2, x + 128, itemPosY);
        else {
            renderItemMenuSprite(1, 1, x + 128, itemPosY);
            if (ITEM_MENU_TYPE != 0) renderItemMenuSprite(1, 3, x + 182, itemPosY);
        }

        auto menu = getItemMenuFromType(ITEM_MENU_TYPE);
        renderItemMenuScrollBar(menu);
        renderSelectionCursor(x + 5, y + menu->cursorOffset * 18 + 17, selectionCursorWidths[ITEM_MENU_TYPE], 18, 5);
        renderItemMenuItemList(menu, x + 26, y + 19, x + 8, y + 18, 0);
    }

    void renderItemMenuItemListSprite(ItemMenuBox* menu,
                                      int16_t spriteX,
                                      int16_t spriteY,
                                      int32_t spriteType,
                                      int32_t layer)
    {
        if (spriteType == 2) return;

        auto scrollOffset = isItemMenuBoxBusy(menu) ? menu->prevScroll : menu->scrollOffset;
        auto count        = dtl::min(static_cast<int32_t>(menu->numSlots), menu->itemCount - scrollOffset);

        for (auto i = 0; i < count; i++) {
            auto type = menu->itemList[(i + scrollOffset) * 2];
            if (type == 0xFF) continue;
            if (spriteType == 0)
                renderItemSprite(static_cast<ItemType>(type), spriteX, spriteY + i * 18, layer);
            else if (spriteType == 1)
                renderCardSprite(CARD_DATA[type].rarity, spriteX + 2, spriteY + i * 18, layer);
        }
    }

    uint8_t* getTextboxLine(ItemMenuBox* menu, int32_t id)
    {
        auto& textbox = TEXTBOX_DATA[menu->textboxId];
        auto* offset  = TEXTBOX_LINES_PTR + menu->stringOffset[id] * 0x40;
        if (textbox.vramMode == VRAMMode::END_HALF) offset += 0x20;
        if (textbox.isDoubleBuffered) offset += ((textbox.activeBufferId ^ 1) * textbox.lineCount * 0x40);

        return offset;
    }

    void calculateItemMenuStrings(ItemMenuBox* menu, int id, bool withNewLine)
    {
        auto line   = getTextboxLine(menu, id);
        auto offset = (menu->scrollOffset + id) * 2;
        auto type   = menu->itemList[offset];
        auto amount = menu->itemList[offset + 1];

        if (type == 0xFFU) {
            terminateString(line, withNewLine);
            return;
        }

        // color
        line[0] = 1;
        switch (ITEM_MENU_TYPE) {
            case 0:
            case 7: line[1] = amount == 0 ? 3 : 1; break;
            default: line[1] = ((amount & 0x80) == 0) ? 3 : 1; break;
        }

        // item name
        auto* item = getItem(static_cast<ItemType>(type));
        auto* name = item->name;
        strcpy(line + 2, name);

        line    = line + 2 + strlen(name);
        line[0] = 0xF;
        line[1] = 0;
        line += 2;

        // price
        if (ITEM_MENU_TYPE != 5) {
            line[0] = 0x16;
            line[1] = 0;
            line += 2;

            auto value = item->value;
            if (ITEM_MENU_TYPE == 7) value = item->meritValue;
            if (ITEM_MENU_TYPE == 1) value /= 2;

            if (ITEM_MENU_TYPE == 1 && (amount & 0x80) == 0) {
                line[0] = 0x81;
                line[1] = 0x7C;
                line[2] = 0x81;
                line[3] = 0x7C;
                line[4] = 0x81;
                line[5] = 0x7C;
                line += 6;
            }
            else {
                line    = intToStringSJIS(line, value, 4, 0);
                line[0] = 0xF;
                line[1] = 0;
                line += 2;
            }
        }

        // amount
        switch (ITEM_MENU_TYPE) {
            default:
                line[0] = 0x1C;
                line[1] = 0;
                line += 2;
                line = intToStringSJIS(line, amount & 0x7F, 2, 0);
                break;
            case 1:
            case 2: // vanilla doesn't handle the recycle shop, overlapping price and amount
                line[0] = 0x19;
                line[1] = 0;
                line += 2;
                line = intToStringSJIS(line, amount & 0x7F, 2, 0);
                break;
            case 0:
            case 7: break;
        }

        terminateString(line, withNewLine);
    }

    void calculateCardMenuStrings(ItemMenuBox* menu, int id, bool withNewLine)
    {
        auto line   = getTextboxLine(menu, id);
        auto offset = (menu->scrollOffset + id) * 2;
        auto type   = menu->itemList[offset];
        auto amount = menu->itemList[offset + 1];

        if (type == 0xFFU) {
            terminateString(line, withNewLine);
            return;
        }

        // color
        line[0] = 1;
        line[1] = 1;
        if (ITEM_MENU_TYPE == 3) {
            if (amount == 0)
                line[1] = 3;
            else if (getCardAmount(type) == 0)
                line[1] = 7;
        }

        auto* item = &CARD_DATA[type];
        auto* name = getDigimonData(static_cast<DigimonType>(item->type))->name;
        strcpy(line + 2, name);
        line = line + 2 + strlen(name);

        line[0] = 0x17;
        line[1] = 0x0;
        line[2] = 0xf;
        line[3] = 0x0;
        line += 4;

        switch (ITEM_MENU_TYPE) {
            case 3: line = intToStringSJIS(line, CARD_PRICES[item->rarity], 4, 0); break;
            default:
                line    = intToStringSJIS(line, CARD_PRICES[item->rarity] / 2, 4, 0);
                line[0] = 0xf;
                line[1] = 0x0;
                line += 2;
                // deliberate fallthrough
            case 6: line = intToStringSJIS(line, amount, 2, 0); break;
        }

        terminateString(line, withNewLine);
    }

    uint8_t* padWithSpaces(uint8_t* string, int32_t targetLength, int32_t currentLength)
    {
        for (auto i = currentLength; i < targetLength * 2; i++) {
            *string = ' ';
            string++;
        }
        return string;
    }

    void calculateMusicMenuStrings(ItemMenuBox* menu, int id, bool withNewLine)
    {
        auto line   = getTextboxLine(menu, id);
        auto offset = (menu->scrollOffset + id) * 2;
        auto type   = menu->itemList[offset];
        auto name   = reinterpret_cast<const uint8_t*>(MUSIC_NAME_LIST[type]);
        auto length = strlen(name);

        line[0] = 1;
        line[1] = readPStat(0xF9) == type ? 6 : 1;
        line    = intToStringSJIS(line + 2, type + 1, 2, 0);
        line[0] = 0xF;
        line[1] = 0;
        strcpy(line + 2, name);
        line = padWithSpaces(line + 2 + length, 12, length);
        terminateString(line, withNewLine);
    }

    void calculateBirdramonMenuStrings(ItemMenuBox* menu, int id, bool withNewLine)
    {
        auto line   = getTextboxLine(menu, id);
        auto offset = (menu->scrollOffset + id) * 2;
        auto type   = menu->itemList[offset];
        auto* name  = reinterpret_cast<const uint8_t*>(
            MAP_NAME_PTR[MAP_ENTRIES[BIRDRA_TRANSPORT_TARGETS[type & 0x7F].map].loadingName]);
        auto length = strlen(name);

        line[0] = 1;
        line[1] = (type & 0x80) == 0 ? 3 : 1;
        strcpy(line + 2, name);
        line    = padWithSpaces(line + 2 + length, 12, length);
        line[0] = 0xF;
        line[1] = 0;
        line[2] = 0x1b;
        line[3] = 0;
        line    = intToStringSJIS(line + 4, BIRDRA_TRANSPORT_TARGETS[type & 0x7F].price, 4, 0);
        terminateString(line, withNewLine);
    }

    void calculateItemListStrings(ItemMenuBox* menu, int id, bool withNewLine)
    {
        auto line      = getTextboxLine(menu, id);
        auto offset    = (menu->scrollOffset + id) * 2;
        auto typeLeft  = ITEM_MENU_LEFT->itemList[offset];
        auto typeRight = ITEM_MENU_RIGHT->itemList[offset];
        auto nameLeft  = getItem(static_cast<ItemType>(typeLeft & 0x7F))->name;
        auto nameRight = getItem(static_cast<ItemType>(typeRight & 0x7F))->name;
        auto triggerId = ITEM_MENU_TYPE + ITEM_MENU_LEFT->scrollOffset + 5 + id;
        line[0]        = 1;
        line[1]        = 7;
        line += 2;
        if (isTriggerSet(triggerId)) {
            line[0] = 0x81;
            line[1] = 0x7C;
            line += 2;
        }
        else {
            line[0] = 0xF;
            line[1] = 0x0;
            line[2] = 0xF;
            line[3] = 0x0;
            line += 4;
        }
        line[0] = 1;
        line[1] = (typeLeft & 0x80) == 0 ? 3 : 1;
        line += 2;
        strcpy(line, nameLeft);
        line += strlen(nameLeft);
        line[0] = 0x16;
        line[1] = 0x0;
        line[2] = 0xF;
        line[3] = 0x0;
        line[4] = 0xF;
        line[5] = 0x0;
        line[6] = 0x1;
        line[7] = 0x1;
        strcpy(line + 8, nameRight);
        line += 8 + strlen(nameRight);
        terminateString(line, withNewLine);
    }

    void initItemMenuBox(ItemMenuBox* menu, int8_t textboxId, uint8_t stringOffset)
    {
        if (menu->isInitialized) return;

        menu->isInitialized = true;
        menu->textboxId     = textboxId;
        menu->scrollOffset  = 0;
        menu->cursorOffset  = 0;
        menu->prevScroll    = 0;
        menu->prevCursor    = 0;
        for (auto i = 0; i < menu->numSlots; i++)
            menu->stringOffset[i] = stringOffset + i;
    }

    void createMeritCardTradeDialogue()
    {
        auto menu      = getItemMenuFromType(ITEM_MENU_TYPE);
        auto offset    = (menu->scrollOffset + menu->cursorOffset) * 2;
        SHOP_ITEM_TYPE = menu->itemList[offset];
        if (SHOP_ITEM_TYPE == 0xFF || menu->itemList[offset + 1] == 0) {
            playSound(0, 11);
            return;
        }

        const auto& card = CARD_DATA[SHOP_ITEM_TYPE];
        SHOP_VARIABLE    = card.meritValue;

        showMapheadTextbox(card.rarity + 7, readPStat(0xFE), 0, 0x4D4);
        SCRIPT_STATE_2      = 1;
        SCRIPT_NEXT_STATE_2 = 7;
        SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::CONFIRM;
        playSound(0, 3);
    }

    void tickCardMenu(int32_t)
    {
        auto menu = getItemMenuFromType(ITEM_MENU_TYPE);
        if (isItemMenuBoxBusy(menu)) return;
        if (UI_BOX_DATA[3].state != 0) return;
        if (UI_BOX_DATA[1].state != 1) return;
        if (!isXPressedAfterDialogue()) return;
        if (SHOP_VARIABLE != 0) return;

        if (isKeyDown(InputButtons::BUTTON_CROSS)) {
            if (ITEM_MENU_TYPE == 3)
                createSingleCardConfirmBox(ITEM_MENU_DESCRIPTION_RECTS[3]);
            else if (ITEM_MENU_TYPE == 6)
                createMeritCardTradeDialogue();
            else
                createItemMenuAmountBox(ITEM_MENU_DESCRIPTION_RECTS[ITEM_MENU_TYPE]);
        }
        else if (isKeyDown(InputButtons::BUTTON_TRIANGLE)) {
            SCRIPT_STATE_2 = ITEM_MENU_TYPE == 6 ? 10 : 4;
            playSound(0, 4);
        }
        else
            handleItemMenuScrollInput(menu, 9, 1);
    }

    void renderCardMenu(int32_t)
    {
        constexpr dtl::array<int16_t, 8> selectionCursorWidths{170, 202, 202, 170, 202, 146, 146, 170};
        auto baseX = UI_BOX_DATA[1].finalPos.x;
        auto baseY = UI_BOX_DATA[1].finalPos.y;

        renderItemMenuSprite(1, 0, baseX + 8, baseY + 5);
        if (ITEM_MENU_TYPE == 6)
            renderItemMenuSprite(1, 3, baseX + 0x80, baseY + 5);
        else {
            renderItemMenuSprite(1, 1, baseX + 0x80, baseY + 5);
            if (ITEM_MENU_TYPE == 4) renderItemMenuSprite(1, 3, baseX + 0xB6, baseY + 5);
        }

        auto menu = getItemMenuFromType(ITEM_MENU_TYPE);
        renderItemMenuScrollBar(menu);
        renderSelectionCursor(baseX + 5,
                              baseY + menu->cursorOffset * 18 + 17,
                              selectionCursorWidths[ITEM_MENU_TYPE],
                              18,
                              5);
        renderItemMenuItemList(menu, baseX + 26, baseY + 19, baseX + 8, baseY + 18, 1);
    }
} // namespace

extern "C"
{
    void shopFillMeritItemList()
    {
        auto itemList              = reinterpret_cast<ItemMenuBuyEntry*>(ITEM_MENU_RIGHT->itemList);
        bool hasSpace              = false;
        ITEM_MENU_RIGHT->itemCount = 0;

        for (auto i = 0; i < INVENTORY_SIZE; i++) {
            if (INVENTORY_ITEM_TYPES[i] == ItemType::NONE) {
                hasSpace = true;
                break;
            }
        }

        // TODO use reflections once possible
        for (auto i = 0; i < 128; i++) {
            auto itemType    = static_cast<ItemType>(i);
            const auto& item = getItem(itemType);
            auto merit       = item->meritValue;
            if (merit == 0) continue;

            ITEM_MENU_RIGHT->itemCount++;
            itemList->itemType = static_cast<uint8_t>(itemType);
            itemList->buyable  = true;

            if (MERIT < merit)
                itemList->buyable = false;
            else {
                auto itemCount = getItemCount(itemType);
                if (itemCount == 99 || (!hasSpace && itemCount == 0)) itemList->buyable = false;
            }

            itemList++;
        }
    }

    void allocateItemMenuBox(ItemMenuBox** data,
                             uint32_t bufferSize,
                             int32_t numSlots,
                             int16_t xOffset,
                             int16_t yOffset,
                             int32_t width,
                             int32_t height)
    {
        // TODO turn ItemMenuBox into a proper RAII object
        *data                  = new ItemMenuBox();
        (*data)->itemList      = new uint8_t[bufferSize];
        (*data)->isInitialized = 0;
        (*data)->numSlots      = numSlots;
        (*data)->xOffset       = xOffset;
        (*data)->yOffset       = yOffset;
        (*data)->scrollWidth   = width;
        (*data)->scrollHeight  = height;
    }

    void destroyItemMenuBox(ItemMenuBox** data)
    {
        delete[] (*data)->itemList;
        delete *data;
        *data = nullptr;
    }

    void showShopkeeperTextbox(int32_t line, int32_t speaker, int32_t textboxId)
    {
        showMapheadTextbox(line, speaker, textboxId, 0xFF);
    }

    void showShopkeepSelection(int32_t boxId, int32_t speaker, int32_t selectionCount, uint32_t* result)
    {
        showMapheadSelection(boxId, speaker, selectionCount, result, 0xFF);
    }

    [[gnu::optimize("Os")]]
    void updateItemMenuStrings(ItemMenuBox* menu, int32_t lineStart, int32_t mode)
    {
        auto& textbox    = TEXTBOX_DATA[menu->textboxId];
        auto stringCount = dtl::min(menu->itemCount - menu->scrollOffset, static_cast<int32_t>(menu->numSlots));

        if (stringCount == 0) {
            auto ptr = TEXTBOX_LINES_PTR + lineStart * 0x40;
            if (textbox.vramMode == VRAMMode::END_HALF) {
                ptr += 0x20;
            }
            if (textbox.isDoubleBuffered) {
                ptr += ((textbox.activeBufferId ^ 1) * textbox.lineCount * 0x40);
            }

            ptr[0] = 0;
            ptr[1] = 0;
        }
        else {
            for (auto i = 0; i < stringCount; i++) {
                auto withNewLine = menu->stringOffset[i] == (lineStart + stringCount - 1);
                switch (mode) {
                    case 0: calculateItemMenuStrings(menu, i, withNewLine); break;
                    case 1: calculateCardMenuStrings(menu, i, withNewLine); break;
                    case 2: calculateMusicMenuStrings(menu, i, withNewLine); break;
                    case 3: calculateBirdramonMenuStrings(menu, i, withNewLine); break;
                    default: calculateItemListStrings(menu, i, withNewLine); break;
                }
            }
        }

        textbox.pageReady = 1;
        textbox.writeCount++;
    }

    bool isItemMenuBoxBusy(ItemMenuBox* box)
    {
        if (box == nullptr) return true;

        return flipTextboxPage(box->textboxId);
    }

    void itemKeeperFillItemList()
    {
        bool hasSpace             = false;
        auto leftItr              = ITEM_MENU_LEFT->itemList;
        ITEM_MENU_LEFT->itemCount = 0;

        for (auto i = 0; i < INVENTORY_SIZE; i++) {
            if (INVENTORY_ITEM_TYPES[i] == ItemType::NONE) {
                hasSpace = true;
                break;
            }
        }

        // TODO use reflections once possible
        for (auto i = 0; i < 128; i++) {
            auto count = GAME_STATE_DATA.bank[i];
            if (count == 0) continue;
            ITEM_MENU_LEFT->itemCount++;
            leftItr[0] = i;
            leftItr[1] = count;

            auto current = getItemCount(static_cast<ItemType>(i));
            if ((hasSpace || current != 0) && current < 99) leftItr[1] |= 0x80;

            leftItr += 2;
        }

        auto rightItr              = ITEM_MENU_RIGHT->itemList;
        ITEM_MENU_RIGHT->itemCount = INVENTORY_SIZE;

        // TODO use reflections once possible
        for (auto i = 0; i < INVENTORY_SIZE; i++) {
            auto type = INVENTORY_ITEM_TYPES[i];

            if (type == ItemType::NONE) {
                rightItr[0] = 0xFF;
                rightItr[1] = 0;
            }
            else {
                rightItr[0] = static_cast<uint8_t>(type);
                rightItr[1] = INVENTORY_ITEM_AMOUNTS[i];
                if (GAME_STATE_DATA.bank[static_cast<uint8_t>(type)] != 99) rightItr[1] |= 0x80;
            }

            rightItr += 2;
        }
    }

    void createItemKeeperWindow()
    {
        {
            constexpr RECT final = {
                .x      = -152,
                .y      = -98,
                .width  = 148,
                .height = 127,
            };
            RECT origin;
            setupBoxOrigin(readPStat(0xFE), &origin);

            createTextbox(1, 0xE1, &final, &origin, tickItemKeeperWindow, renderKeeperBoxLeft);
            registerTextbox(1, 9, 6, 1, VRAMMode::FRONT_HALF);
            initItemMenuBox(ITEM_MENU_LEFT, 1, 10);
            updateKeeperTextbox(0);
        }
        {
            constexpr RECT final = {
                .x      = 0,
                .y      = -98,
                .width  = 148,
                .height = 127,
            };
            RECT origin;
            setupBoxOrigin(0xFD, &origin);
            createTextbox(2, 0xE1, &final, &origin, nullptr, renderKeeperBoxRight);
            registerTextbox(2, 9, 6, 1, VRAMMode::END_HALF);
            initItemMenuBox(ITEM_MENU_RIGHT, 2, 10);
            updateKeeperTextbox(1);
        }
    }

    void jukeboxFillTitleList()
    {
        auto trackCount           = isTriggerSet(50) ? 63 : 62;
        auto itr                  = ITEM_MENU_LEFT->itemList;
        ITEM_MENU_LEFT->itemCount = trackCount;
        writePStat(249, 0xFF);
        JUKEBOX_SELECTED_TRACK = 0xFF;

        for (auto i = 0; i < trackCount; i++) {
            itr[0] = i;
            itr += 2;

            const auto& entry = JUKEBOX_ENTRIES[i];
            if (entry.font == ACTIVE_BGM_FONT && entry.track == ACTIVE_BGM_TRACK) {
                writePStat(249, i);
                JUKEBOX_SELECTED_TRACK = i;
            }
        }
    }

    void createJukeboxMenu()
    {
        constexpr RECT final{
            .x      = -71,
            .y      = -98,
            .width  = 222,
            .height = 129,
        };
        RECT origin;
        auto speaker = readPStat(0xFE);
        setupBoxOrigin(speaker, &origin);
        createTextbox(1, 0xF1, &final, &origin, tickJukeboxMenu, renderJukeboxMenu);
        registerTextbox(1, 9, 6, 1, VRAMMode::FRONT_FULL);

        if (!ITEM_MENU_LEFT->isInitialized) {
            ITEM_MENU_LEFT->isInitialized = 1;
            ITEM_MENU_LEFT->textboxId     = 1;
            auto scroll                   = JUKEBOX_SELECTED_TRACK - ITEM_MENU_LEFT->numSlots;
            if (scroll < 0) {
                ITEM_MENU_LEFT->scrollOffset = 0;
                ITEM_MENU_LEFT->cursorOffset = JUKEBOX_SELECTED_TRACK;
            }
            else {
                ITEM_MENU_LEFT->scrollOffset = scroll + 1;
                ITEM_MENU_LEFT->cursorOffset = ITEM_MENU_LEFT->numSlots - 1;
            }

            ITEM_MENU_LEFT->prevScroll = ITEM_MENU_LEFT->scrollOffset;
            ITEM_MENU_LEFT->prevCursor = ITEM_MENU_LEFT->cursorOffset;
            for (auto i = 0; i < ITEM_MENU_LEFT->numSlots; i++)
                ITEM_MENU_LEFT->stringOffset[i] = 9 + i;
        }

        updateItemMenuStrings(ITEM_MENU_LEFT, 9, 2);
    }

    void birdraFillTargetList()
    {
        auto itr                  = ITEM_MENU_LEFT->itemList;
        ITEM_MENU_LEFT->itemCount = 0;

        for (auto i = 0; i < BIRDRA_TRANSPORT_TARGETS.size(); i++) {
            const auto& target = BIRDRA_TRANSPORT_TARGETS[i];
            if (!isTriggerSet(target.trigger)) continue;

            ITEM_MENU_LEFT->itemCount++;
            itr[0] = MONEY < target.price ? i : (i | 0x80);
            itr += 2;
        }
    }

    void createBirdraTransportMenu()
    {
        constexpr RECT final = {
            .x      = -71,
            .y      = -100,
            .width  = 222,
            .height = 129,
        };
        RECT origin;
        setupBoxOrigin(readPStat(0xFE), &origin);

        createTextbox(1, 0xF1, &final, &origin, tickBirdraTransportWindow, renderBirdraTransportWindow);
        registerTextbox(1, 9, 6, 1, VRAMMode::FRONT_FULL);
        initItemMenuBox(ITEM_MENU_LEFT, 1, 9);
        updateItemMenuStrings(ITEM_MENU_LEFT, 9, 3);
        SHOP_VARIABLE = 0;
    }

    void mojyaTradeFillItemList()
    {
        constexpr dtl::array<ItemType, 9> GIVE_ITEMS{
            ItemType::DIGIMUSHROOM,
            ItemType::SUPERCARROT,
            ItemType::HAPPYMUSHROOM,
            ItemType::GIANT_MEAT,
            ItemType::BLACK_TROUT,
            ItemType::SPEED_DISK,
            ItemType::OMNIPOTENT,
            ItemType::MEDIUM_RECOVERY,
            ItemType::DIGIANCHOVY,
        };

        constexpr dtl::array<ItemType, 9> GET_ITEMS{
            ItemType::MEDIUM_RECOVERY,
            ItemType::OMNIPOTENT,
            ItemType::HAIR_GROWER,
            ItemType::AUTOPILOT,
            ItemType::RESTORE,
            ItemType::MEDICINE,
            ItemType::SUPER_OFFENSE_DISK,
            ItemType::SUPER_DEFENSE_DISK,
            ItemType::SUPER_SPEED_DISK,
        };

        ITEM_MENU_TYPE             = readPStat(249) * 3;
        auto leftItr               = ITEM_MENU_LEFT->itemList;
        auto rightItr              = ITEM_MENU_RIGHT->itemList;
        ITEM_MENU_LEFT->itemCount  = 3;
        ITEM_MENU_RIGHT->itemCount = 3;

        for (auto i = 0; i < 3; i++) {
            auto give = GIVE_ITEMS[ITEM_MENU_TYPE + i];

            leftItr[0] = static_cast<uint8_t>(give);
            if (getItemCount(give) != 0) leftItr[0] |= 0x80;
            rightItr[0] = static_cast<uint8_t>(GET_ITEMS[ITEM_MENU_TYPE + i]);

            leftItr += 2;
            rightItr += 2;
        }
    }

    void createMojyaTradeMenu()
    {
        constexpr RECT final = {
            .x      = -88,
            .y      = -80,
            .width  = 223,
            .height = 83,
        };
        RECT origin;
        setupBoxOrigin(readPStat(0xFE), &origin);

        createTextbox(1, 0xE1, &final, &origin, tickMojyaTradeMenu, renderMojyaTradeMenu);
        registerTextbox(1, 9, 4, 1, VRAMMode::FRONT_FULL);
        initItemMenuBox(ITEM_MENU_LEFT, 1, 10);
        updateMojyaTradeStrings();
    }

    void setMojyaItemTradedTrigger()
    {
        setTrigger(ITEM_MENU_TYPE + ITEM_MENU_LEFT->scrollOffset + ITEM_MENU_LEFT->cursorOffset + 5);

        // TODO check if trigger 14 is even used anywhere
        for (auto i = 0; i < 9; i++)
            if (!isTriggerSet(i + 5)) return;

        setTrigger(14);
    }

    void createItemMenu()
    {
        auto speaker = (ITEM_MENU_TYPE == 1 || ITEM_MENU_TYPE == 5) ? 0xFD : readPStat(0xFE);

        RECT box;
        setupBoxOrigin(speaker, &box);
        auto* menu = getItemMenuFromType(ITEM_MENU_TYPE);
        createTextbox(1, 0xF1, &ITEM_MENU_POS[ITEM_MENU_TYPE], &box, tickItemMenu, renderItemMenu);
        registerTextbox(1, 9, 6, true, VRAMMode::FRONT_FULL);
        initItemMenuBox(menu, 1, 9);
        updateItemMenuStrings(menu, 9, 0);
        SHOP_VARIABLE = 0;
    }

    void openDiscardItem()
    {
        switch (SCRIPT_STATE_2) {
            case 0:
            {
                allocateItemMenuBox(&ITEM_MENU_RIGHT, INVENTORY_SIZE << 1, 6, 0x9a, 0x18, 6, 0x5a);
                if (shopFillSellItemList() == 0) {
                    setTrigger(3);
                    writePStat(0xfe, 0xff);
                    SCRIPT_STATE_2      = 2;
                    SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::NONE;
                }
                else {
                    SCRIPT_STATE_2      = 3;
                    SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::NONE;
                }
                break;
            }
            case 2:
            {
                destroyItemMenuBox(&ITEM_MENU_RIGHT);
                ACTIVE_INSTRUCTION = 0;
                break;
            }
            case 3:
            {
                setInputRepeatMask(InputButtons::BUTTON_UP | InputButtons::BUTTON_DOWN);
                ITEM_MENU_TYPE = 5;
                createItemMenu();
                SCRIPT_STATE_2 = 1;
                break;
            }
            case 4:
            {
                setInputRepeatMask(0);
                triggerBoxCloseFlag(1);
                SCRIPT_STATE_2 = 2;
                break;
            }
        }
    }

    void createCardMenu()
    {
        RECT origin;
        auto speaker = ITEM_MENU_TYPE == 4 ? 0xFD : readPStat(0xFE);
        setupBoxOrigin(speaker, &origin);
        auto menuType = getItemMenuFromType(ITEM_MENU_TYPE);

        RECT target = ITEM_MENU_POS[ITEM_MENU_TYPE];
        createTextbox(1, 0xF1, &ITEM_MENU_POS[ITEM_MENU_TYPE], &origin, tickCardMenu, renderCardMenu);
        registerTextbox(1, 9, 6, 1, VRAMMode::FRONT_FULL);
        initItemMenuBox(menuType, 1, 9);
        updateItemMenuStrings(menuType, 9, 1);
        SHOP_VARIABLE = 0;
    }

    ItemMenuBox* getItemMenuFromType(uint8_t type)
    {
        switch (type) {
            case 0:
            case 2:
            case 3:
            case 4:
            case 6: return ITEM_MENU_LEFT;
            case 1:
            case 5:
            case 7: return ITEM_MENU_RIGHT;
        }
        return nullptr;
    }

    void openShop()
    {
        const auto speaker = readPStat(0xFE);

        switch (SCRIPT_STATE_2) {
            case 0:
            {
                allocateItemMenuBox(&ITEM_MENU_LEFT, 256, 6, 178, 24, 6, 90);
                allocateItemMenuBox(&ITEM_MENU_RIGHT, INVENTORY_SIZE * 2, 6, 210, 24, 6, 90);
                SHOP_ACTION_SELECTED = 0;
                HAS_BOUGHT_ANYTHING  = 0;

                if (hasAnythingToSell()) {
                    showShopkeeperTextbox(0, speaker, 0);
                    SCRIPT_STATE_2      = 1;
                    SCRIPT_NEXT_STATE_2 = 3;
                    SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::CONFIRM;
                }
                else {
                    showShopkeeperTextbox(1, speaker, 0);
                    SCRIPT_STATE_2      = 1;
                    SCRIPT_NEXT_STATE_2 = 2;
                    SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::CONFIRM;
                }
                break;
            }
            case 2:
            {
                destroyItemMenuBox(&ITEM_MENU_RIGHT);
                destroyItemMenuBox(&ITEM_MENU_LEFT);
                ACTIVE_INSTRUCTION = 0;
                break;
            }
            case 3:
            {
                createShopBitsBox(1);
                showShopkeepSelection(2, 0xFD, 3, &SHOP_ACTION_SELECTED);
                SCRIPT_STATE_2      = 1;
                SCRIPT_NEXT_STATE_2 = 4;
                SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::SELECTION;
                break;
            }
            case 4:
            {
                setInputRepeatMask(InputButtons::BUTTON_UP | InputButtons::BUTTON_DOWN);
                ITEM_MENU_TYPE = 0;
                shopFillBuyItemList();
                createItemMenu();
                showShopkeeperTextbox(8, speaker, 0);
                SCRIPT_STATE_2      = 1;
                SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::BACKGROUND;
                break;
            }
            case 5:
            {
                setInputRepeatMask(InputButtons::BUTTON_UP | InputButtons::BUTTON_DOWN);
                ITEM_MENU_TYPE = 1;
                shopFillSellItemList();
                createItemMenu();
                showShopkeeperTextbox(9, speaker, 0);
                SCRIPT_STATE_2      = 1;
                SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::BACKGROUND;
                break;
            }
            case 6:
            {
                triggerBoxCloseFlag(2);
                if (HAS_BOUGHT_ANYTHING == 0)
                    showShopkeeperTextbox(5, speaker, 0);
                else
                    showShopkeeperTextbox(4, speaker, 0);
                SCRIPT_STATE_2      = 1;
                SCRIPT_NEXT_STATE_2 = 2;
                SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::CONFIRM;
                break;
            }
            case 7:
            {
                setInputRepeatMask(0);
                triggerBoxCloseFlag(1);
                if (ITEM_MENU_TYPE == 0 && isPartnerBaby())
                    showShopkeeperTextbox(13, speaker, 0);
                else
                    showShopkeeperTextbox(10, speaker, 0);

                SCRIPT_STATE_2      = 1;
                SCRIPT_NEXT_STATE_2 = 3;
                SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::CONFIRM;
                HAS_BOUGHT_ANYTHING = 1;
                break;
            }
            case 8:
            {
                setInputRepeatMask(0);
                triggerBoxCloseFlag(1);
                showShopkeeperTextbox(11, speaker, 0);
                SCRIPT_STATE_2 = 9;
                break;
            }
            case 9:
            {
                SCRIPT_STATE_2      = 1;
                SCRIPT_NEXT_STATE_2 = 3;
                SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::CONFIRM;
                break;
            }
        }
    }

    void updateItemMenuLine(ItemMenuBox* menu, int32_t mode)
    {
        auto& box  = TEXTBOX_DATA[menu->textboxId];
        auto index = menu->cursorOffset;

        box.activeBufferId ^= 1;
        switch (mode) {
            case 0: calculateItemMenuStrings(menu, index, true); break;
            case 1: calculateCardMenuStrings(menu, index, true); break;
            case 2: calculateMusicMenuStrings(menu, index, true); break;
            case 3: calculateBirdramonMenuStrings(menu, index, true); break;
            default: calculateItemListStrings(menu, index, true); break;
        }
        box.activeBufferId ^= 1;

        auto stringOffset = menu->stringOffset[index];
        if (box.isDoubleBuffered) stringOffset += (box.activeBufferId * box.lineCount);

        auto coords  = getVRAMModeCordsNew(box.vramMode);
        auto linePtr = TEXTBOX_LINES_PTR + stringOffset * 0x40;
        if (coords.posX != 0) linePtr += 0x20;

        drawString2(linePtr, coords.posX, stringOffset * 12, 1);
    }

    void itemMenuCursorMoveToTop(ItemMenuBox* menu)
    {
        menu->prevScroll   = menu->scrollOffset;
        menu->prevCursor   = menu->cursorOffset;
        menu->scrollOffset = 0;
        menu->cursorOffset = 0;
        playSound(0, 2);
    }

    void itemMenuCursorTop(ItemMenuBox* menu, int32_t count, int32_t mode)
    {
        itemMenuCursorMoveToTop(menu);
        updateItemMenuStrings(menu, count, mode);
    }

    void itemMenuCursorUp(ItemMenuBox* menu, int32_t mode)
    {
        if (menu->scrollOffset + menu->cursorOffset == 0) {
            playSound(0, 11);
            return;
        }

        if (menu->cursorOffset != 0) {
            menu->cursorOffset--;
        }
        else {
            menu->scrollOffset--;

            auto backup = menu->stringOffset[menu->numSlots - 1];
            for (auto i = menu->numSlots - 1; i > 0; i--)
                menu->stringOffset[i] = menu->stringOffset[i - 1];
            menu->stringOffset[0] = backup;

            updateItemMenuLine(menu, mode);
        }

        playSound(0, 2);
    }

    void itemMenuCursorMoveToBottom(ItemMenuBox* menu)
    {
        menu->prevScroll = menu->scrollOffset;
        menu->prevCursor = menu->cursorOffset;

        auto val = (menu->itemCount - menu->numSlots);
        if (val < 1) {
            menu->scrollOffset = 0;
            menu->cursorOffset = menu->itemCount - 1;
        }
        else {
            menu->scrollOffset = val;
            menu->cursorOffset = menu->numSlots - 1;
        }
        playSound(0, 2);
    }

    void itemMenuCursorBottom(ItemMenuBox* menu, int32_t count, int32_t mode)
    {
        itemMenuCursorMoveToBottom(menu);
        updateItemMenuStrings(menu, count, mode);
    }

    void itemMenuCursorDown(ItemMenuBox* menu, int32_t mode)
    {
        if (menu->scrollOffset + menu->cursorOffset + 1 >= menu->itemCount) {
            playSound(0, 11);
            return;
        }

        if (menu->cursorOffset + 1 == menu->numSlots) {
            menu->scrollOffset++;

            auto backup = menu->stringOffset[0];
            for (auto i = 1; i < menu->numSlots; i++)
                menu->stringOffset[i - 1] = menu->stringOffset[i];
            menu->stringOffset[menu->numSlots - 1] = backup;

            updateItemMenuLine(menu, mode);
        }
        else
            menu->cursorOffset++;

        playSound(0, 2);
    }

    void renderItemMenuSprite(int16_t depth, int32_t id, int16_t posX, int16_t posY)
    {
        if (id < 0 || id >= itemMenuSprites.size()) return;

        itemMenuSprites[id].render(posX, posY, depth, 0);
    }

    void renderItemMenuScrollBar(ItemMenuBox* menu)
    {
        // the inner box might be 1px larger than vanilla
        auto& box        = UI_BOX_DATA[menu->textboxId];
        auto layer       = 6 - menu->textboxId;
        auto itemCount   = dtl::max(menu->numSlots, menu->itemCount);
        auto minX        = menu->xOffset + box.finalPos.x;
        auto minY        = menu->yOffset + box.finalPos.y;
        auto maxX        = minX + menu->scrollWidth + 1;
        auto maxY        = minY + menu->scrollHeight + 1;
        auto innerHeight = menu->scrollHeight - 1;
        auto rowHeight   = (innerHeight * menu->numSlots) / itemCount;
        auto rowOffset   = ((innerHeight - rowHeight) * menu->scrollOffset) / dtl::max(itemCount - menu->numSlots, 1);
        auto barStart    = (minY + 1) + rowOffset;
        auto barEnd      = barStart + rowHeight;
        auto minX2       = minX + 1;
        auto maxX2       = maxX - 1;

        drawLine3P(0x020202, minX, maxY - 1, minX, minY, maxX, minY, layer, 0);
        drawLine3P(0xa08769, minX, maxY, maxX, maxY, maxX, minY, layer, 0);

        drawLine3P(0x020202, maxX2, barStart + 1, maxX2, barEnd, minX2, barEnd, layer, 0);
        drawLine3P(0xa08769, minX2, barEnd, minX2, barStart, maxX2, barStart, layer, 0);

        POLY_F4* prim = reinterpret_cast<POLY_F4*>(libgs_GsGetWorkBase());
        libgpu_SetPolyF4(prim);
        prim[0].r0 = 0x5b;
        prim[0].g0 = 0x70;
        prim[0].b0 = 0x80;
        prim[0].x0 = minX + 1;
        prim[0].x1 = maxX - 1;
        prim[0].x2 = minX + 1;
        prim[0].x3 = maxX - 1;
        prim[0].y0 = barStart + 1;
        prim[0].y1 = barStart + 1;
        prim[0].y2 = barStart + rowHeight;
        prim[0].y3 = barStart + rowHeight;
        libgpu_AddPrim(ACTIVE_ORDERING_TABLE->origin + layer, prim);

        libgpu_SetPolyF4(prim + 1);
        prim[1].r0 = 0x35;
        prim[1].g0 = 0x4b;
        prim[1].b0 = 0x5c;
        prim[1].x0 = minX;
        prim[1].x1 = maxX;
        prim[1].x2 = minX;
        prim[1].x3 = maxX;
        prim[1].y0 = minY;
        prim[1].y1 = minY;
        prim[1].y2 = maxY;
        prim[1].y3 = maxY;
        libgpu_AddPrim(ACTIVE_ORDERING_TABLE->origin + layer, prim + 1);
        libgs_GsSetWorkBase(prim + 2);
    }

    void renderItemMenuItemList(ItemMenuBox* menu,
                                int16_t stringX,
                                int16_t stringY,
                                int16_t spriteX,
                                int16_t spriteY,
                                int32_t spriteType)
    {
        const auto layer = 6 - menu->textboxId;
        auto& box        = TEXTBOX_DATA[menu->textboxId];

        renderItemMenuItemListSprite(menu, spriteX, spriteY, spriteType, layer);

        auto count     = dtl::min(static_cast<int32_t>(menu->numSlots), menu->itemCount - menu->scrollOffset);
        auto coords    = getVRAMModeCordsNew(box.vramMode);
        auto bufferId  = box.activeBufferId;
        auto lineCount = box.lineCount;
        for (auto i = 0; i < count; i++) {
            if (menu->itemList[(menu->scrollOffset + i) * 2] == 0xFF) continue;

            auto uvY = (bufferId * lineCount * 12) + menu->stringOffset[i] * 12;
            renderStringNew(0, stringX, stringY + i * 18, coords.width, 12, coords.posX / 4 + 704, uvY + 256, layer, 1);
        }
    }

    void playShopSoundOnlyInSavannah()
    {
        if (CURRENT_SCREEN == 131) playSound(0, 23);
    }

    void renderKeeperTableBox(int32_t boxId, int32_t posX, int32_t posY, int32_t width, int32_t height)
    {
        auto minX  = posX + UI_BOX_DATA[boxId].finalPos.x;
        auto minY  = posY + UI_BOX_DATA[boxId].finalPos.y;
        auto maxX  = minX + width - 1;
        auto maxY  = minY + height - 1;
        auto depth = 6 - boxId;

        drawLine3P(0xA08769, maxX, minY, minX, minY, minX, maxY, depth, 0);
        drawLine3P(0x020202, minX, maxY, maxX, maxY, maxX, minY, depth, 0);
    }

    void terminateString(uint8_t* line, bool withNewLine)
    {
        line[0] = 1;
        line[1] = 1;
        line[2] = !withNewLine ? 0xD : 0;
        line[3] = 0;
    }
}

void renderCardSprite(uint8_t cardId, int16_t posX, int16_t posY, int32_t depth)
{
    auto* prim = reinterpret_cast<POLY_FT4*>(libgs_GsGetWorkBase());
    libgpu_SetPolyFT4(prim);
    prim->tpage = 5;
    prim->clut  = getClut(0x60, 0x1ED);
    prim->r0    = 128;
    prim->b0    = 128;
    prim->g0    = 128;
    setUVDataPolyFT4(prim, cardId * 12, 192, 12, 12);
    setPosDataPolyFT4(prim, posX, posY, 12, 12);
    libgpu_AddPrim(ACTIVE_ORDERING_TABLE->origin + depth, prim);
    libgs_GsSetWorkBase(prim + 1);
}

bool handleItemMenuScrollInput(ItemMenuBox* menu, int32_t count, int32_t mode)
{
    if (isKeyDown(InputButtons::BUTTON_UP)) {
        if (isKeyPressed(InputButtons::BUTTON_R1))
            itemMenuCursorTop(menu, count, mode);
        else
            itemMenuCursorUp(menu, mode);
        return true;
    }
    else if (isKeyDown(InputButtons::BUTTON_DOWN)) {
        if (isKeyPressed(InputButtons::BUTTON_R1))
            itemMenuCursorBottom(menu, count, mode);
        else
            itemMenuCursorDown(menu, mode);
        return true;
    }

    return false;
}
