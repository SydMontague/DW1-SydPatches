#include "ItemKeeper.hpp"

#include "AtlasFont.hpp"
#include "Font.hpp"
#include "Helper.hpp"
#include "Input.hpp"
#include "Inventory.hpp"
#include "ItemDescriptionBox.hpp"
#include "ItemMenu.hpp"
#include "Script.hpp"
#include "Sound.hpp"
#include "UIElements.hpp"
#include "VanillaTextbox.hpp"
#include "extern/dtl/optional.hpp"
#include "extern/dw1.hpp"
#include "extern/libgs.hpp"

extern uint8_t ITEM_KEEPER_ACTIVE_SIDE;

namespace
{
    void updateKeeperTextbox(int32_t side)
    {
        if (side == 0) {
            showMapheadTextbox(4, 0xFF, 1, 1237);
            TEXTBOX_DATA[1].writeCount--;
            TEXTBOX_LINES_PTR[0x246] = 0xD;
            TEXTBOX_LINES_PTR[0x3C6] = 0xD;
            updateItemMenuStrings(ITEM_MENU_LEFT, 10, 0);
        }
        else {
            showMapheadTextbox(5, 0xFF, 2, 1237);
            TEXTBOX_DATA[2].writeCount--;
            TEXTBOX_LINES_PTR[0x266] = 0xD;
            TEXTBOX_LINES_PTR[0x3E6] = 0xD;
            updateItemMenuStrings(ITEM_MENU_RIGHT, 10, 0);
        }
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

    void renderKeeperBox(ItemMenuBox* menu, int32_t side)
    {
        auto title      = side == 0 ? "Keeping" : "In hand";
        auto boxId      = menu->textboxId;
        const auto& box = UI_BOX_DATA[boxId];
        auto depth      = 6 - boxId;
        auto posX       = box.finalPos.x;
        auto posY       = box.finalPos.y;

        renderKeeperTableBox(boxId, 4, 21, 0x67, 11);
        renderItemMenuSprite(boxId, 0, posX + 8, posY + 23);
        renderKeeperTableBox(boxId, 0x6B, 0x15, 0x25, 11);
        renderItemMenuSprite(boxId, 3, posX + 0x6E, posY + 0x17);
        renderItemMenuScrollBar(menu);
        renderSelectionCursor(posX + 5, posY + 0x21 + menu->cursorOffset * 18, 0x80, 18, depth);

        const RenderSettings settings{
            .x        = posX,
            .y        = static_cast<int16_t>(posY + 3),
            .baseClut = 1,
            .color    = TEXT_COLOR_WHITE,
            .width    = box.finalPos.width,
            .height   = 18,
            .alignX   = AlignmentX::CENTER,
            .alignY   = AlignmentY::CENTER,
        };
        getAtlasVanilla().renderSlow(title, depth, settings);

        if (ITEM_KEEPER_ACTIVE_SIDE == side) {
            GsBOXF box{
                .attribute = 0x40000000,
                .x         = static_cast<int16_t>(posX + 4),
                .y         = static_cast<int16_t>(posY + 3),
                .width     = 0x8C,
                .height    = 18,
                .r         = 0x80,
                .g         = 0x80,
                .b         = 0xFF,
            };
            libgs_GsSortBoxFill(&box, ACTIVE_ORDERING_TABLE, depth);
        }

        renderItemMenuItemList(menu, posX + 8, posY + 36, 0, 0, 2);
    }

    void renderKeeperBoxLeft(int32_t)
    {
        renderKeeperBox(ITEM_MENU_LEFT, 0);
    }

    void renderKeeperBoxRight(int32_t)
    {
        renderKeeperBox(ITEM_MENU_RIGHT, 1);
    }

    dtl::optional<int32_t> getItemIndex(ItemMenuBox* menu, ItemType type)
    {

        for (auto i = 0; i < menu->itemCount; i++) {
            if (type == static_cast<ItemType>(menu->itemList[i * 2])) return i;
        }
        return dtl::nullopt;
    }

    void keeperScrollRightToItem(ItemType item)
    {
        auto menu        = ITEM_MENU_RIGHT;
        menu->prevScroll = menu->scrollOffset;
        menu->prevCursor = menu->cursorOffset;
        auto index       = getItemIndex(menu, item);

        if (!index.has_value()) {
            updateKeeperTextbox(1);
            return;
        }

        if (*index >= menu->scrollOffset && *index < (menu->scrollOffset + menu->numSlots)) {
            menu->cursorOffset = *index - menu->scrollOffset;
            updateKeeperTextbox(1);
            return;
        }

        auto offset = *index - menu->numSlots;
        if (offset < 0) {
            menu->scrollOffset = 0;
            menu->cursorOffset = *index;
        }
        else {
            menu->scrollOffset = offset + 1;
            menu->cursorOffset = menu->numSlots - 1;
        }

        updateKeeperTextbox(1);
    }

    void keeperScrollLeftToItem(ItemType item)
    {
        auto menu        = ITEM_MENU_LEFT;
        menu->prevScroll = menu->scrollOffset;
        menu->prevCursor = menu->cursorOffset;

        auto index = getItemIndex(menu, item);
        if (!index.has_value()) {
            if (menu->itemCount == 0) {
                menu->scrollOffset = 0;
                menu->cursorOffset = 0;
                updateKeeperTextbox(0);
                return;
            }

            if (menu->scrollOffset + menu->numSlots >= menu->itemCount && menu->scrollOffset != 0) {
                menu->scrollOffset--;
                updateKeeperTextbox(0);
                return;
            }

            index = dtl::min(menu->scrollOffset + menu->cursorOffset, menu->itemCount - 1);
        }

        if (*index >= menu->scrollOffset && *index < (menu->scrollOffset + menu->numSlots)) {
            menu->cursorOffset = *index - menu->scrollOffset;
            updateKeeperTextbox(0);
            return;
        }

        auto offset = *index - menu->numSlots;
        if (offset < 0) {
            menu->scrollOffset = 0;
            menu->cursorOffset = *index;
        }
        else {
            menu->scrollOffset = offset + 1;
            menu->cursorOffset = menu->numSlots - 1;
        }

        updateKeeperTextbox(0);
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

    void keeperMoveItemToInventory(int32_t amount)
    {
        auto offset = (ITEM_MENU_LEFT->scrollOffset + ITEM_MENU_LEFT->cursorOffset) * 2;
        auto item   = static_cast<ItemType>(ITEM_MENU_LEFT->itemList[offset]);
        auto count  = ITEM_MENU_LEFT->itemList[offset + 1];

        if (item == ItemType::NONE) return;
        if ((count & 0x80) == 0) return;

        count &= 0x7F;
        auto max = dtl::min(static_cast<int32_t>(count), 99 - getItemCount(item));
        amount   = dtl::min(amount, max);

        GAME_STATE_DATA.bank[static_cast<uint8_t>(item)] -= amount;
        giveItem(item, amount);
        itemKeeperFillItemList();
        keeperScrollLeftToItem(item);
        keeperScrollRightToItem(item);
    }

    void keeperMoveItemToBank(int32_t amount)
    {
        auto offset = (ITEM_MENU_RIGHT->scrollOffset + ITEM_MENU_RIGHT->cursorOffset) * 2;
        auto item   = static_cast<ItemType>(ITEM_MENU_RIGHT->itemList[offset]);
        auto count  = ITEM_MENU_RIGHT->itemList[offset + 1];

        if (item == ItemType::NONE) return;
        if ((count & 0x80) == 0) return;

        count &= 0x7F;
        auto max = dtl::min(static_cast<int32_t>(count), 99 - GAME_STATE_DATA.bank[static_cast<uint8_t>(item)]);
        amount   = dtl::min(amount, max);

        removeItem(item, amount);
        GAME_STATE_DATA.bank[static_cast<uint8_t>(item)] += amount;
        itemKeeperFillItemList();
        keeperScrollLeftToItem(item);
        keeperScrollRightToItem(item);
    }

    void keeperMoveItem(int32_t amount)
    {
        if (ITEM_KEEPER_ACTIVE_SIDE == 0)
            keeperMoveItemToInventory(amount);
        else
            keeperMoveItemToBank(amount);
    }

    void tickItemKeeperWindow(int32_t)
    {
        if (isItemMenuBoxBusy(ITEM_MENU_LEFT)) return;
        if (isItemMenuBoxBusy(ITEM_MENU_RIGHT)) return;
        if (UI_BOX_DATA[3].state != 0) return;
        if (UI_BOX_DATA[2].state != 1) return;
        if (UI_BOX_DATA[1].state != 1) return;
        if (!isXPressedAfterDialogue()) return;
        if (SCRIPT_STATE_2 != 1) return;

        auto active = ITEM_KEEPER_ACTIVE_SIDE == 0 ? ITEM_MENU_LEFT : ITEM_MENU_RIGHT;

        if (isKeyDown(InputButtons::BUTTON_TRIANGLE)) {
            SCRIPT_STATE_2 = 6;
            playSound(0, 4);
        }
        else if (isKeyDown(InputButtons::BUTTON_LEFT)) {
            ITEM_KEEPER_ACTIVE_SIDE = 0;
            playSound(0, 2);
        }
        else if (isKeyDown(InputButtons::BUTTON_RIGHT)) {
            ITEM_KEEPER_ACTIVE_SIDE = 1;
            playSound(0, 2);
        }
        else if (active->itemCount != 0) {
            if (isKeyDown(InputButtons::BUTTON_CROSS)) {
                keeperMoveItem(1);
                playSound(0, 3);
            }
            else if (isKeyDown(InputButtons::BUTTON_CIRCLE)) {
                keeperMoveItem(10);
                playSound(0, 3);
            }
            else if (isKeyDown(InputButtons::BUTTON_SQUARE)) {
                keeperMoveItem(99);
                playSound(0, 3);
            }
            else if (isKeyDown(InputButtons::BUTTON_UP)) {
                if (isKeyPressed(InputButtons::BUTTON_R1)) {
                    itemMenuCursorMoveToTop(active);
                    updateKeeperTextbox(ITEM_KEEPER_ACTIVE_SIDE);
                }
                else
                    itemMenuCursorUp(active, 0);
            }
            else if (isKeyDown(InputButtons::BUTTON_DOWN)) {
                if (isKeyPressed(InputButtons::BUTTON_R1)) {
                    itemMenuCursorMoveToBottom(active);
                    updateKeeperTextbox(ITEM_KEEPER_ACTIVE_SIDE);
                }
                else
                    itemMenuCursorDown(active, 0);
            }
            else if (isKeyDown(InputButtons::BUTTON_START)) {
                RECT box{.x = 5, .y = 32, .width = 128, .height = 18};
                createItemMenuDescriptionBox(active, &box, ITEM_KEEPER_ACTIVE_SIDE + 1);
                playSound(0, 3);
            }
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
} // namespace

void tickItemKeeper()
{
    uint32_t usePreviousSelection = 0;
    auto speaker                  = readPStat(0xFE);
    switch (SCRIPT_STATE_2) {
        case 0:
        {
            allocateItemMenuBox(&ITEM_MENU_LEFT, 256, 5, 136, 40, 6, 74);
            allocateItemMenuBox(&ITEM_MENU_RIGHT, INVENTORY_SIZE * 2, 5, 136, 40, 6, 74);
            showMapheadTextbox(0, speaker, 0, 1237);
            SCRIPT_STATE_2      = 1;
            SCRIPT_NEXT_STATE_2 = 3;
            SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::CONFIRM;
            break;
        }
        case 2:
        {
            destroyItemMenuBox(&ITEM_MENU_LEFT);
            destroyItemMenuBox(&ITEM_MENU_RIGHT);
            ACTIVE_INSTRUCTION = 0;
            break;
        }
        case 3:
        {
            ITEM_KEEPER_ACTIVE_SIDE = 0;
            showMapheadSelection(1, 253, 2, &usePreviousSelection, 1237);
            SCRIPT_STATE_2      = 1;
            SCRIPT_NEXT_STATE_2 = 4;
            SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::SELECTION;
            break;
        }
        case 4:
        {
            setInputRepeatMask(InputButtons::BUTTON_UP | InputButtons::BUTTON_DOWN | InputButtons::BUTTON_CROSS |
                               InputButtons::BUTTON_CIRCLE);
            ITEM_MENU_TYPE = 5;
            itemKeeperFillItemList();
            createItemKeeperWindow();
            showMapheadTextbox(3, speaker, 0, 1237);
            SCRIPT_STATE_2      = 1;
            SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::BACKGROUND;
            break;
        }
        case 5:
        {
            showMapheadTextbox(2, speaker, 0, 1237);
            SCRIPT_STATE_2      = 1;
            SCRIPT_NEXT_STATE_2 = 2;
            SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::CONFIRM;
            break;
        }
        case 6:
        {
            setInputRepeatMask(0);
            triggerBoxCloseFlag(1);
            triggerBoxCloseFlag(2);
            SCRIPT_STATE_2 = 5;
            break;
        }
    }
}
