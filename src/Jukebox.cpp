
#include "Input.hpp"
#include "ItemMenu.hpp"
#include "Map.hpp"
#include "Script.hpp"
#include "Sound.hpp"
#include "UIElements.hpp"
#include "VanillaTextbox.hpp"
#include "extern/dw1.hpp"

namespace
{
    void tickJukeboxMenu(int32_t)
    {
        if (isItemMenuBoxBusy(ITEM_MENU_LEFT)) return;
        if (UI_BOX_DATA[0].state != 1) return;
        if (UI_BOX_DATA[1].state != 1) return;
        if (!isXPressedAfterDialogue()) return;

        auto track = readPStat(0xF9);

        if (track != JUKEBOX_SELECTED_TRACK) {
            JUKEBOX_SELECTED_TRACK = track;
            stopBGM();
            playMusic(JUKEBOX_ENTRIES[track].font, JUKEBOX_ENTRIES[track].track);
        }

        if (isKeyDown(InputButtons::BUTTON_CROSS)) {
            writePStat(0xF9,
                       ITEM_MENU_LEFT->itemList[(ITEM_MENU_LEFT->scrollOffset + ITEM_MENU_LEFT->cursorOffset) * 2]);
            auto speaker = readPStat(0xFE);
            showMapheadTextbox(2, speaker, 0, 0x4D6);
            SCRIPT_STATE_2      = 1;
            SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::BACKGROUND;
            updateItemMenuStrings(ITEM_MENU_LEFT, 9, 2);
            playSound(0, 3);
        }
        else if (isKeyDown(InputButtons::BUTTON_TRIANGLE)) {
            SCRIPT_STATE_2 = 4;
            playSound(0, 4);
        }
        else if (handleItemMenuScrollInput(ITEM_MENU_LEFT, 9, 2)) {
            // nothing to do
        }
    }

    void renderJukeboxMenu(int32_t)
    {
        const auto posX = UI_BOX_DATA[1].finalPos.x;
        const auto posY = UI_BOX_DATA[1].finalPos.y;

        renderItemMenuSprite(1, 4, posX + 8, posY + 5);
        renderItemMenuSprite(1, 5, posX + 38, posY + 5);
        renderItemMenuScrollBar(ITEM_MENU_LEFT);
        renderSelectionCursor(posX + 5, posY + ITEM_MENU_LEFT->cursorOffset * 18 + 17, 202, 18, 5);
        renderItemMenuItemList(ITEM_MENU_LEFT, posX + 8, posY + 19, 0, 0, 2);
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
} // namespace

void openJukebox()
{
    auto speaker = readPStat(0xFE);

    switch (SCRIPT_STATE_2) {
        case 0:
        {
            allocateItemMenuBox(&ITEM_MENU_LEFT, JUKEBOX_ENTRIES.size() * 2, 6, 0xd2, 0x18, 6, 0x5a);
            jukeboxFillTitleList();
            showMapheadTextbox(3, speaker, 0, 1238);
            SCRIPT_STATE_2      = 1;
            SCRIPT_NEXT_STATE_2 = 3;
            SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::CONFIRM;
            break;
        }
        case 2:
        {
            destroyItemMenuBox(&ITEM_MENU_LEFT);
            playBGM(ACTIVE_BGM_FONT);
            readMapTFS(CURRENT_SCREEN_ID);
            // vanilla reads the TFS of the current map here, but that seems pointless?
            ACTIVE_INSTRUCTION = 0;
            break;
        }
        case 3:
        {
            setInputRepeatMask(InputButtons::BUTTON_UP | InputButtons::BUTTON_DOWN);
            createJukeboxMenu();
            showMapheadTextbox(0, speaker, 0, 1238);
            SCRIPT_STATE_2      = 1;
            SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::BACKGROUND;
            break;
        }
        case 4:
        {
            setInputRepeatMask(0);
            triggerBoxCloseFlag(1);
            showMapheadTextbox(1, speaker, 0, 1238);
            SCRIPT_STATE_2      = 1;
            SCRIPT_NEXT_STATE_2 = 2;
            SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::CONFIRM;
            break;
        }
    }
}
