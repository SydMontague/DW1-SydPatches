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
} // namespace
extern "C"
{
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
}
