
#include "AtlasFont.hpp"
#include "Input.hpp"
#include "Inventory.hpp"
#include "ItemMenu.hpp"
#include "Script.hpp"
#include "Sound.hpp"
#include "VanillaTextbox.hpp"
#include "extern/dw1.hpp"

namespace
{
    void renderMojyaTradeMenu(int32_t)
    {
        auto posX = UI_BOX_DATA[1].finalPos.x;
        auto posY = UI_BOX_DATA[1].finalPos.y;
        renderHorizontalLine(1, 4, 21, 215);

        const RenderSettings youHave{
            .x        = static_cast<int16_t>(posX + 4),
            .y        = static_cast<int16_t>(posY + 3),
            .baseClut = 1,
            .color    = TEXT_COLOR_WHITE,
            .width    = 107,
            .height   = 18,
            .alignX   = AlignmentX::CENTER,
            .alignY   = AlignmentY::CENTER,
        };

        const RenderSettings willTrade{
            .x        = static_cast<int16_t>(posX + 112),
            .y        = static_cast<int16_t>(posY + 3),
            .baseClut = 1,
            .color    = TEXT_COLOR_WHITE,
            .width    = 107,
            .height   = 18,
            .alignX   = AlignmentX::CENTER,
            .alignY   = AlignmentY::CENTER,
        };

        getAtlasVanilla().renderSlow("You have", 5, youHave);
        getAtlasVanilla().renderSlow("Will trade", 5, willTrade);
        renderSelectionCursor(posX + 5, posY + ITEM_MENU_LEFT->cursorOffset * 18 + 25, 212, 18, 5);
        renderItemMenuItemList(ITEM_MENU_LEFT, posX + 8, posY + 27, 0, 0, 2);
    }

    void updateMojyaTradeStrings()
    {
        showMapheadTextbox(15, 0xFF, 1, 1238);
        TEXTBOX_DATA[1].writeCount--;
        TEXTBOX_LINES_PTR[0x254] = 0xD;
        TEXTBOX_LINES_PTR[0x354] = 0xD;
        updateItemMenuStrings(ITEM_MENU_LEFT, 10, 4);
    }

    void tickMojyaTradeMenu(int32_t)
    {
        if (isItemMenuBoxBusy(ITEM_MENU_LEFT)) return;
        if (UI_BOX_DATA[0].state != 1) return;
        if (UI_BOX_DATA[1].state != 1) return;
        if (!isXPressedAfterDialogue()) return;
        if (readPStat(0xF9) != 0xFF) return;

        if (isKeyDown(InputButtons::BUTTON_CROSS)) {
            auto entry = ITEM_MENU_LEFT->itemList[(ITEM_MENU_LEFT->scrollOffset + ITEM_MENU_LEFT->cursorOffset) * 2];
            if ((entry & 0x80) == 0) {
                playSound(0, 11);
            }
            else {
                writePStat(0xF9, entry & 0x7F);
                auto speaker = readPStat(0xFE);
                showMapheadTextbox(11, speaker, 0, 0x4D6);
                SCRIPT_STATE_2      = 1;
                SCRIPT_NEXT_STATE_2 = 4;
                SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::CONFIRM;
                playSound(0, 3);
            }
        }
        else if (isKeyDown(InputButtons::BUTTON_TRIANGLE)) {
            SCRIPT_STATE_2 = 6;
            playSound(0, 4);
        }
        else if (isKeyDown(InputButtons::BUTTON_UP)) {
            if (isKeyPressed(InputButtons::BUTTON_R1)) {
                itemMenuCursorMoveToTop(ITEM_MENU_LEFT);
                updateMojyaTradeStrings();
            }
            else
                itemMenuCursorUp(ITEM_MENU_LEFT, 4);
        }
        else if (isKeyDown(InputButtons::BUTTON_DOWN)) {
            if (isKeyPressed(InputButtons::BUTTON_R1)) {
                itemMenuCursorMoveToBottom(ITEM_MENU_LEFT);
                updateMojyaTradeStrings();
            }
            else
                itemMenuCursorDown(ITEM_MENU_LEFT, 4);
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
} // namespace

void openMojyamonShop(void)
{
    uint32_t usePreviousSelection = 0;
    auto speaker                  = readPStat(0xfe);
    switch (SCRIPT_STATE_2) {
        case 0:
        {
            allocateItemMenuBox(&ITEM_MENU_LEFT, 6, 3, 0, 0, 0, 0);
            allocateItemMenuBox(&ITEM_MENU_RIGHT, 6, 3, 0, 0, 0, 0);
            mojyaTradeFillItemList();
            writePStat(0xf9, 0xff);
            showMapheadTextbox(8, speaker, 0, 0x4d6);
            SCRIPT_STATE_2      = 1;
            SCRIPT_NEXT_STATE_2 = 3;
            SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::CONFIRM;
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
            setInputRepeatMask(0x5000);
            createMojyaTradeMenu();
            showMapheadTextbox(9, speaker, 0, 1238);
            SCRIPT_STATE_2      = 1;
            SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::BACKGROUND;
            break;
        }
        case 4:
        {
            setInputRepeatMask(0);
            showMapheadSelection(12, 0xfd, 2, &usePreviousSelection, 1238);
            SCRIPT_STATE_2      = 1;
            SCRIPT_NEXT_STATE_2 = 5;
            SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::SELECTION;
            break;
        }
        case 5:
        {
            triggerBoxCloseFlag(1);
            auto offset = (ITEM_MENU_LEFT->scrollOffset + ITEM_MENU_LEFT->cursorOffset) * 2;
            auto result = giveItem(static_cast<ItemType>(ITEM_MENU_RIGHT->itemList[offset]), 1);
            if (!result) {
                showMapheadTextbox(0xe, speaker, 0, 1238);
            }
            else {
                removeItem(static_cast<ItemType>(readPStat(0xf9)), 1);
                setMojyaItemTradedTrigger();
                showMapheadTextbox(0xd, speaker, 0, 1238);
            }
            SCRIPT_STATE_2      = 1;
            SCRIPT_NEXT_STATE_2 = 2;
            SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::CONFIRM;
            playShopSoundOnlyInSavannah();
            break;
        }
        case 6:
        {
            setInputRepeatMask(0);
            triggerBoxCloseFlag(1);
            showMapheadTextbox(10, speaker, 0, 0x4d6);
            SCRIPT_STATE_2      = 1;
            SCRIPT_NEXT_STATE_2 = 2;
            SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::CONFIRM;
            break;
        }
    }
}
