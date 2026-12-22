#include "BitsBox.hpp"
#include "Input.hpp"
#include "ItemMenu.hpp"
#include "Script.hpp"
#include "Sound.hpp"
#include "UIElements.hpp"
#include "VanillaTextbox.hpp"
#include "extern/dw1.hpp"

namespace
{
    void tickBirdraTransportWindow(int32_t)
    {
        if (isItemMenuBoxBusy(ITEM_MENU_LEFT)) return;
        if (UI_BOX_DATA[0].state != 1) return;
        if (UI_BOX_DATA[1].state != 1) return;
        if (!isXPressedAfterDialogue()) return;
        if (SHOP_VARIABLE != 0) return;

        if (isKeyDown(InputButtons::BUTTON_CROSS)) {
            auto entry = ITEM_MENU_LEFT->itemList[(ITEM_MENU_LEFT->scrollOffset + ITEM_MENU_LEFT->cursorOffset) * 2];
            if ((entry & 0x80) == 0) {
                playSound(0, 11);
            }
            else {
                auto speaker = readPStat(0xFE);
                showMapheadTextbox(6, speaker, 0, 0x4D6);
                SHOP_VARIABLE       = BIRDRA_TRANSPORT_TARGETS[entry & 0x7F].price;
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
        else if (handleItemMenuScrollInput(ITEM_MENU_LEFT, 9, 3)) {
            // nothing to do
        }
    }

    void renderBirdraTransportWindow(int32_t)
    {
        const auto posX = UI_BOX_DATA[1].finalPos.x;
        const auto posY = UI_BOX_DATA[1].finalPos.y;

        renderItemMenuSprite(1, 6, posX + 8, posY + 5);
        renderItemMenuSprite(1, 2, posX + 162, posY + 5);
        renderItemMenuScrollBar(ITEM_MENU_LEFT);
        renderSelectionCursor(posX + 5, posY + ITEM_MENU_LEFT->cursorOffset * 18 + 17, 202, 18, 5);
        renderItemMenuItemList(ITEM_MENU_LEFT, posX + 8, posY + 19, 0, 0, 2);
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
} // namespace

void tickBirdraTransport(void)
{
    uint32_t usePreviousSelection = 0;
    auto speaker                  = readPStat(0xfe);
    switch (SCRIPT_STATE_2) {
        case 0:
        {
            allocateItemMenuBox(&ITEM_MENU_LEFT, BIRDRA_TRANSPORT_TARGETS.size() * 2, 6, 0xd2, 0x18, 6, 0x5a);
            birdraFillTargetList();
            showMapheadTextbox(4, speaker, 0, 1238);
            SCRIPT_STATE_2      = 1;
            SCRIPT_NEXT_STATE_2 = 3;
            SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::CONFIRM;
            break;
        }
        case 2:
        {
            destroyItemMenuBox(&ITEM_MENU_LEFT);
            ACTIVE_INSTRUCTION = 0;
            break;
        }
        case 3:
        {
            createShopBitsBox(1);
            createBirdraTransportMenu();
            setInputRepeatMask(InputButtons::BUTTON_UP | InputButtons::BUTTON_DOWN);
            SCRIPT_STATE_2 = 1;
            break;
        }
        case 4:
        {
            setInputRepeatMask(0);
            showMapheadSelection(7, 0xfd, 2, &usePreviousSelection, 0x4d6);
            SCRIPT_STATE_2      = 1;
            SCRIPT_NEXT_STATE_2 = 5;
            SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::SELECTION;
            break;
        }
        case 5:
        {
            triggerBoxCloseFlag(2);
            triggerBoxCloseFlag(1);
            auto offset = (ITEM_MENU_LEFT->scrollOffset + ITEM_MENU_LEFT->cursorOffset) * 2;
            auto index  = ITEM_MENU_LEFT->itemList[offset] & 0x7f;
            writePStat(0xf7, BIRDRA_TRANSPORT_TARGETS[index].map);
            writePStat(0xf8, BIRDRA_TRANSPORT_TARGETS[index].spot);
            ACTIVE_SCRIPT  = getScript(0);
            SCRIPT_POINTER = getScriptSection(ACTIVE_SCRIPT, 1251);
            MONEY -= SHOP_VARIABLE;
            SCRIPT_STATE_2 = 2;
            break;
        }
        case 6:
        {
            setInputRepeatMask(0);
            triggerBoxCloseFlag(2);
            triggerBoxCloseFlag(1);
            showMapheadTextbox(5, speaker, 0, 0x4d6);
            SCRIPT_STATE_2      = 1;
            SCRIPT_NEXT_STATE_2 = 2;
            SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::CONFIRM;
            break;
        }
    }
}
