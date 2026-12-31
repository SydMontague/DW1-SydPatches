
#include "AtlasFont.hpp"
#include "DigimonData.hpp"
#include "Entity.hpp"
#include "Helper.hpp"
#include "UIElements.hpp"
#include "extern/dtl/algorithm.hpp"
#include "extern/dw1.hpp"
#include "extern/libgpu.hpp"
#include "extern/libgs.hpp"
#include "extern/libgte.hpp"

namespace
{
    constexpr dtl::array<const char*, 11> errorStrings{
        "",
        "Not Inserted",
        "Data Error",
        "Do not insert or remove",
        "Not formatted",
        "File does not exist",
        "",
        "No open block",
        "Digimon not registered",
        "", // used be demo disc
        "", // used be demo disc
    };

    void renderMenuBox(int16_t posX, int16_t posY, int16_t width, int16_t height)
    {
        constexpr auto layer = 0;
        const RECT rect{
            .x      = posX,
            .y      = posY,
            .width  = width,
            .height = height,
        };
        renderUIBoxBorder(&rect, layer);
        auto prim = reinterpret_cast<POLY_G4*>(libgs_GsGetWorkBase());
        libgpu_SetPolyG4(prim);
        prim->r0 = 0x00;
        prim->g0 = 0x00;
        prim->b0 = 0x70;
        prim->r1 = 0x00;
        prim->g1 = 0x00;
        prim->b1 = 0x50;
        prim->r2 = 0x00;
        prim->g2 = 0x00;
        prim->b2 = 0x30;
        prim->r3 = 0x00;
        prim->g3 = 0x00;
        prim->b3 = 0x10;

        const auto minX = rect.x + 3;
        const auto maxX = rect.x + rect.width - 3;
        const auto minY = rect.y + 3;
        const auto maxY = rect.y + rect.height - 3;

        prim->x0 = minX;
        prim->y0 = minY;
        prim->x1 = maxX;
        prim->y1 = minY;
        prim->x2 = minX;
        prim->y2 = maxY;
        prim->x3 = maxX;
        prim->y3 = maxY;
        libgpu_AddPrim(ACTIVE_ORDERING_TABLE->origin + layer, prim);
        libgs_GsSetWorkBase(prim + 1);
    }

    void renderNormalTextbox(const uint8_t* string, int16_t posX, int16_t posY, int16_t width, int16_t height)
    {
        const RenderSettings settings{
            .x        = static_cast<int16_t>(posX + 10),
            .y        = static_cast<int16_t>(posY + 5),
            .baseClut = 1,
        };
        getAtlasVanilla().renderSlow(string, 0, settings);
        renderMenuBox(posX, posY, width, height);
    }

    void renderNormalTextbox(const char* string, int16_t posX, int16_t posY, int16_t width, int16_t height)
    {
        renderNormalTextbox(reinterpret_cast<const uint8_t*>(string), posX, posY, width, height);
    }

    void nullRenderer() {}

    void renderInitialMenu()
    {
        static constexpr auto posX   = toRelativeX(72);
        static constexpr auto posY   = toRelativeY(50);
        static constexpr auto width  = 176;
        static constexpr auto height = 61;
        static constexpr auto string = "NEW GAME\n"
                                       "%sCONTINUE GAME\n"
                                       "%sDELETE GAME\n"
                                       "BATTLE MODE";
        auto color                   = CONNECTED_CARDS != 0 ? COLORCODE_WHITE : COLORCODE_GREY;
        renderNormalTextbox(format<64>(string, color, COLORCODE_WHITE).data(), posX, posY, width, height);
    }

    void renderSelectNewGameCard()
    {
        static constexpr auto posX   = toRelativeX(65);
        static constexpr auto posY   = toRelativeY(50);
        static constexpr auto width  = 190;
        static constexpr auto height = 46;
        static constexpr auto string = "%sSTART SLOT 1\n"
                                       "%sSTART SLOT 2\n"
                                       "%sNO MEMORY CARD";

        auto color1 = CONNECTED_CARDS & 0x01 ? COLORCODE_WHITE : COLORCODE_GREY;
        auto color2 = CONNECTED_CARDS & 0x10 ? COLORCODE_WHITE : COLORCODE_GREY;
        renderNormalTextbox(format<64>(string, color1, color2, COLORCODE_WHITE).data(), posX, posY, width, height);
    }

    void renderSelectContinueGameCard()
    {
        static constexpr auto posX   = toRelativeX(60);
        static constexpr auto posY   = toRelativeY(50);
        static constexpr auto width  = 183;
        static constexpr auto height = 34;
        static constexpr auto string = "%sCONTINUE SLOT 1\n"
                                       "%sCONTINUE SLOT 2\n";
        auto color1                  = CONNECTED_CARDS & 0x01 ? COLORCODE_WHITE : COLORCODE_GREY;
        auto color2                  = CONNECTED_CARDS & 0x10 ? COLORCODE_WHITE : COLORCODE_GREY;

        renderNormalTextbox(format<64>(string, color1, color2).data(), posX, posY, width, height);
    }

    void renderSelectEraseGameCard()
    {
        static constexpr auto posX   = toRelativeX(60);
        static constexpr auto posY   = toRelativeY(50);
        static constexpr auto width  = 183;
        static constexpr auto height = 34;
        static constexpr auto string = "%sERASE SLOT 1\n"
                                       "%sERASE SLOT 2\n";

        auto color1 = CONNECTED_CARDS & 0x01 ? COLORCODE_WHITE : COLORCODE_GREY;
        auto color2 = CONNECTED_CARDS & 0x10 ? COLORCODE_WHITE : COLORCODE_GREY;
        renderNormalTextbox(format<64>(string, color1, color2).data(), posX, posY, width, height);
    }

    void renderCheckingCard()
    {
        static constexpr dtl::array<const char*, 6> stateStrings{
            "Checking Memory Card",
            "Saving Data",
            "Loading Data",
            "Copying Data",
            "Deleting Data",
            "Formatting Memory Card",
        };

        static constexpr auto posX   = toRelativeX(54);
        static constexpr auto posY   = toRelativeY(50);
        static constexpr auto width  = 212;
        static constexpr auto height = 46;
        static constexpr auto string = "%s%s\n"
                                       "Don't remove or insert\n"
                                       "a Memory Card.";

        renderNormalTextbox(format<64>(string, COLORCODE_YELLOW, stateStrings[SAVING_STATE]).data(),
                            posX,
                            posY,
                            width,
                            height);
    }

    void renderConfirmNoCard()
    {
        {
            static constexpr auto posX   = toRelativeX(48);
            static constexpr auto posY   = toRelativeY(19);
            static constexpr auto width  = 190;
            static constexpr auto height = 22;
            renderNormalTextbox("NO MEMORY CARD", posX, posY, width, height);
        }
        {
            static constexpr auto posX   = toRelativeX(100);
            static constexpr auto posY   = toRelativeY(50);
            static constexpr auto width  = 56;
            static constexpr auto height = 34;
            renderNormalTextbox("Yes\nNo", posX, posY, width, height);
        }
        {
            static constexpr auto posX   = toRelativeX(24);
            static constexpr auto posY   = toRelativeY(85);
            static constexpr auto width  = 272;
            static constexpr auto height = 70;
            static constexpr auto string = "YOU WON'T BE ABLE TO\n"
                                           "SAVE TO A MEMORY CARD\n"
                                           "EVEN IF YOU INSERT\n"
                                           "ONE DURING GAMEPLAY.";
            renderNormalTextbox(string, posX, posY, width, height);
        }
    }

    void renderSaveSlotBox(int32_t slotId, int32_t posX, int32_t posY, bool activeSlot)
    {
        static constexpr auto width  = 224;
        static constexpr auto height = 36;

        const auto& slot          = SAVEGAME_SLOT_INFO[slotId];
        const auto& font          = getAtlasVanilla();
        const auto& font2         = getAtlas5px();
        const auto areaName       = "File City";          // dummy, replace with slot info data once its added
        const auto type           = DigimonType::GABUMON; // dummy, replace with slot info data once its added
        const auto playtimeHour   = 42;                   // dummy, replace with slot info data once its added
        const auto playtimeMinute = 42;                   // dummy, replace with slot info data once its added
        const auto pp             = 69;                   // dummy, replace with slot info data once its added
        const auto color          = slot.isFilled == activeSlot ? TEXT_COLOR_WHITE : TEXTBOX_COLOR_GREY;

        const RenderSettings slotIdSettings{
            .x     = static_cast<int16_t>(posX + 10),
            .y     = static_cast<int16_t>(posY + 5),
            .color = color,
        };

        font.renderSlow(format<16>("%d", slotId + 1).data(), 0, slotIdSettings);
        if (slot.isFilled) {
            const RenderSettings playerSettings{
                .x     = static_cast<int16_t>(posX + 32),
                .y     = static_cast<int16_t>(posY + 5),
                .color = color,
            };
            const RenderSettings partnerSettings{
                .x     = static_cast<int16_t>(posX + 32),
                .y     = static_cast<int16_t>(posY + 19),
                .color = color,
            };
            const RenderSettings playtimeSettings{
                .x      = static_cast<int16_t>(posX + 160),
                .y      = static_cast<int16_t>(posY + 6),
                .color  = color,
                .width  = 54,
                .alignX = AlignmentX::RIGHT,
            };
            const RenderSettings prosperitySettings{
                .x      = static_cast<int16_t>(posX + 160),
                .y      = static_cast<int16_t>(posY + 15),
                .color  = color,
                .width  = 54,
                .alignX = AlignmentX::RIGHT,
            };
            const RenderSettings areaSettings{
                .x      = static_cast<int16_t>(posX + 160),
                .y      = static_cast<int16_t>(posY + 24),
                .color  = color,
                .width  = 54,
                .alignX = AlignmentX::RIGHT,
            };
            font.renderSlow(slot.playerName.data(), 0, playerSettings);
            font.renderSlow(slot.digimonName.data(), 0, partnerSettings);
            font2.renderSlow(format("%d:%02d", playtimeHour, playtimeMinute).data(), 0, playtimeSettings);
            font2.renderSlow(format("Prosperity: %3d", pp).data(), 0, prosperitySettings);
            font2.renderSlow("File City", 0, areaSettings);
            getDigimonSprite(type).render(posX + 5, posY + 16, 0, 0, 0);
        }
        renderMenuBox(posX, posY, width, height);
    }

    void renderSelectSlot(const uint8_t* title, bool activeSlot)
    {
        static constexpr auto posX   = toRelativeX(48);
        static constexpr auto posY   = toRelativeY(19);
        static constexpr auto width  = 224;
        static constexpr auto height = 22;
        static constexpr auto minY   = posY + height;
        static constexpr auto maxY   = minY + 144;
        toRelativeY(41);

        renderNormalTextbox(title, posX, posY, width, height);

        if (SAVE_SLOT_SCROLL_OFFSET < MENU_DATA[7].scrollOffset * 10) SAVE_SLOT_SCROLL_OFFSET += 2;
        if (SAVE_SLOT_SCROLL_OFFSET > MENU_DATA[7].scrollOffset * 10) SAVE_SLOT_SCROLL_OFFSET -= 2;
        auto baseSlot   = SAVE_SLOT_SCROLL_OFFSET / 10;
        auto baseOffset = minY + (-(SAVE_SLOT_SCROLL_OFFSET % 10) * 36 / 10);

        for (auto i = 1; i < 6; i++) {
            auto offset = dtl::clamp(i * 36 + baseOffset, minY, maxY);
            renderSaveSlotBox(baseSlot + i, posX, offset, activeSlot);
        }

        renderSaveSlotBox(baseSlot, posX, dtl::clamp(baseOffset, minY, maxY), activeSlot);
    }

    void renderSelectSlotNewGame()
    {
        renderSelectSlot(reinterpret_cast<const uint8_t*>("NEW GAME"), false);
    }
    void renderSelectSlotContinueGame()
    {
        renderSelectSlot(reinterpret_cast<const uint8_t*>("CONTINUE GAME"), true);
    }
    void renderSelectSlotDeleteGame()
    {
        renderSelectSlot(reinterpret_cast<const uint8_t*>("DELETE GAME"), true);
    }
    void renderSelectSlotBattleMode()
    {
        renderSelectSlot(reinterpret_cast<const uint8_t*>("BATTLE MODE"), true);
    }

    void renderConfirmSlotSelection(const uint8_t* title, const uint8_t* prompt, int32_t slot)
    {
        static constexpr auto posX    = toRelativeX(48);
        static constexpr auto posY    = toRelativeY(19);
        static constexpr auto width1  = 224;
        static constexpr auto width2  = 56;
        static constexpr auto height1 = 22;
        static constexpr auto height2 = 36;
        renderNormalTextbox(title, posX, posY, width1, height1);
        renderSaveSlotBox(slot, posX, posY + height1, true);
        renderNormalTextbox("Yes\nNo", posX, posY + height1 + height2, width2, height2);
        renderNormalTextbox(prompt, posX, posY + height1 + height2 * 2, width1, height1);
    }

    void renderConfirmSlotSelectionNewGame()
    {
        static constexpr auto title  = "NEW GAME";
        static constexpr auto prompt = "Start new adventure?";
        renderConfirmSlotSelection(reinterpret_cast<const uint8_t*>(title),
                                   reinterpret_cast<const uint8_t*>(prompt),
                                   MEMORY_CARD_SLOT);
    }

    void renderConfirmSlotSelectionContinueGame()
    {
        static constexpr auto title  = "CONTINUE GAME";
        static constexpr auto prompt = "Continue adventure?";
        renderConfirmSlotSelection(reinterpret_cast<const uint8_t*>(title),
                                   reinterpret_cast<const uint8_t*>(prompt),
                                   MEMORY_CARD_SLOT);
    }

    void renderConfirmSlotSelectionDeleteGame()
    {
        static constexpr auto title  = "DELETE GAME";
        static constexpr auto prompt = "Delete adventure?";
        renderConfirmSlotSelection(reinterpret_cast<const uint8_t*>(title),
                                   reinterpret_cast<const uint8_t*>(prompt),
                                   MEMORY_CARD_SLOT);
    }

    void renderConfirmSlotSelectionBattleMode()
    {
        static constexpr auto title  = "BATTLE MODE";
        static constexpr auto prompt = "Use recorded Digimon?";
        renderConfirmSlotSelection(reinterpret_cast<const uint8_t*>(title),
                                   reinterpret_cast<const uint8_t*>(prompt),
                                   MEMORY_CARD_SLOT);
    }

    void renderFormatMemoryCard()
    {
        static constexpr auto posX    = toRelativeX(48);
        static constexpr auto posY    = toRelativeY(19);
        static constexpr auto width1  = 224;
        static constexpr auto width2  = 56;
        static constexpr auto height1 = 50;
        static constexpr auto height2 = 36;
        static constexpr auto string  = "%sMemory Card in Slot %d is\nnot formatted.\nDo you want to format?";

        renderNormalTextbox(format(string, COLORCODE_YELLOW, MEMORY_CARD_ID + 1).data(), posX, posY, width1, height1);
        renderNormalTextbox("Yes\nNo", posX, posY + height1, width2, height2);
    }

    void renderMemoryCardError()
    {

        static constexpr auto posX   = toRelativeX(48);
        static constexpr auto posY   = toRelativeY(19);
        static constexpr auto width  = 212;
        static constexpr auto height = 36;
        static constexpr auto string = "%sError in Slot %d:\n%s";
        const auto error             = errorStrings[MEMORY_CARD_ERROR_ID]; // TODO internalize, bound check

        renderNormalTextbox(format(string, COLORCODE_RED, MEMORY_CARD_ID + 1, error).data(), posX, posY, width, height);
    }

    void renderSleepMenu()
    {
        static constexpr auto posX   = toRelativeX(108);
        static constexpr auto posY   = toRelativeY(101);
        static constexpr auto width  = 120;
        static constexpr auto height = 36;
        static constexpr auto string = "Sleep\nSave + Sleep";

        renderNormalTextbox(string, posX, posY, width, height);
    }

    void renderConfirmOverwrite()
    {
        static constexpr auto posX        = toRelativeX(54);
        static constexpr auto posY        = toRelativeY(51);
        static constexpr auto width       = 212;
        static constexpr auto height      = 36;
        static constexpr auto string      = "Data will be overwritten\nDo you still want to save?";
        static constexpr auto yesnoString = "%sYes\n%sNo";
        static constexpr auto errorString = "%sError:\n%s";

        const auto cardMask = MEMORY_CARD_ID == 0 ? 0x01 : 0x10;
        const auto hasCard  = (CONNECTED_CARDS & cardMask) != 0;
        const auto color    = hasCard ? COLORCODE_WHITE : COLORCODE_GREY;

        // TODO this belongs in tick?!
        if (!hasCard)
            MEMORY_CARD_ERROR_ID = 1;
        else if (MEMORY_CARD_ERROR_ID == 1)
            MEMORY_CARD_ERROR_ID = -1;

        renderNormalTextbox(string, posX, posY, width, height);
        renderNormalTextbox(format<32>(yesnoString, color, COLORCODE_WHITE).data(), posX, posY + height, 56, height);

        if (MEMORY_CARD_ERROR_ID != -1) {
            const auto error = errorStrings[MEMORY_CARD_ERROR_ID]; // TODO internalize, bound check
            renderNormalTextbox(format(errorString, COLORCODE_YELLOW, MEMORY_CARD_ID + 1, error).data(),
                                posX,
                                posY + height * 2,
                                width,
                                height);
        }
    }

    void renderConfirmVSSlot()
    {
        static constexpr auto posX    = toRelativeX(60);
        static constexpr auto posY    = toRelativeY(28);
        static constexpr auto width1  = 224;
        static constexpr auto width2  = 56;
        static constexpr auto height1 = 22;
        static constexpr auto height2 = 46;
        static constexpr auto height3 = 34;
        static constexpr auto string2 =
            "Please insert a Memory Card\nwhich contains Competition\nData for Player %d in Slot %d";

        const auto mask  = MEMORY_CARD_ID == 0 ? 0x01 : 0x10;
        const auto color = (CONNECTED_CARDS & mask) != 0 ? COLORCODE_WHITE : COLORCODE_GREY;

        renderNormalTextbox("BATTLE MODE", posX, posY, width1, height1);
        renderNormalTextbox(format(string2, BATTLE_SELECT_PLAYER_ID + 1, BATTLE_SELECT_PLAYER_ID + 1).data(),
                            posX,
                            posY + height1,
                            width1,
                            height2);
        renderNormalTextbox(format("%sYes\n%sNo", color, COLORCODE_WHITE).data(),
                            posX,
                            posY + height1 + height2,
                            width2,
                            height3);
    }

    void renderRegisterDigimon()
    {
        {
            static constexpr auto posX   = toRelativeX(40);
            static constexpr auto posY   = toRelativeY(20);
            static constexpr auto width  = 240;
            static constexpr auto height = 22;
            renderNormalTextbox("BATTLE REGISTRATION", posX, posY, width, height);
        }
        {
            static constexpr auto posX   = toRelativeX(40);
            static constexpr auto posY   = toRelativeY(42);
            static constexpr auto width  = 240;
            static constexpr auto height = 126;
            static constexpr auto string =
                "Name\nDigimon\nHP\nMP\nOffense\nDefense\nTechnique 1\nTechnique 2\nTechnique 3";
            static constexpr auto string2 = "%s\n%s\n%d\n%d\n%d\n%d\n%s\n%s\n%s";
            const RenderSettings settings{
                .x        = posX + 110,
                .y        = posY + 5,
                .baseClut = 1,
            };

            const auto& data       = getDigimonData(PARTNER_ENTITY.type);
            const auto getMoveName = [&](int32_t animId) {
                if (animId == 0xFF) return reinterpret_cast<const uint8_t*>("");
                return MOVE_NAMES[data->moves[animId - 46]];
            };

            auto column2 = format(string2,
                                  PARTNER_ENTITY.name,
                                  data->name,
                                  PARTNER_ENTITY.stats.hp,
                                  PARTNER_ENTITY.stats.mp,
                                  PARTNER_ENTITY.stats.off,
                                  PARTNER_ENTITY.stats.def,
                                  getMoveName(PARTNER_ENTITY.stats.moves[0]),
                                  getMoveName(PARTNER_ENTITY.stats.moves[1]),
                                  getMoveName(PARTNER_ENTITY.stats.moves[2]));

            getAtlasVanilla().renderSlow(column2.data(), 0, settings);
            renderNormalTextbox(string, posX, posY, width, height);
        }
        {

            static constexpr auto posX   = toRelativeX(60);
            static constexpr auto posY   = toRelativeY(168);
            static constexpr auto width  = 200;
            static constexpr auto height = 22;
            renderNormalTextbox("Register for VS Mode?", posX, posY, width, height);
        }
        {
            static constexpr auto posX   = toRelativeX(60);
            static constexpr auto posY   = toRelativeY(190);
            static constexpr auto width  = 56;
            static constexpr auto height = 36;
            renderNormalTextbox("Yes\nNo", posX, posY, width, height);
        }
    }

    void renderSelectRegisterSlot()
    {
        {
            static constexpr auto posX   = toRelativeX(40);
            static constexpr auto posY   = toRelativeY(28);
            static constexpr auto width  = 240;
            static constexpr auto height = 22;
            renderNormalTextbox("BATTLE REGISTRATION", posX, posY, width, height);
        }
        {
            static constexpr auto posX   = toRelativeX(40);
            static constexpr auto posY   = toRelativeY(50);
            static constexpr auto width  = 240;
            static constexpr auto height = 140;

            const auto& font     = getAtlasVanilla();
            const auto startSlot = MENU_DATA[15].scrollOffset;

            for (auto i = 0; i < 10; i++) {
                const RenderSettings idSettings{
                    .x      = posX + 10,
                    .y      = static_cast<int16_t>(posY + 5 + i * 13),
                    .width  = 14,
                    .alignX = AlignmentX::RIGHT,
                };
                const RenderSettings nameSettings{
                    .x = posX + 32,
                    .y = static_cast<int16_t>(posY + 5 + i * 13),
                };
                const RenderSettings typeSettings{
                    .x = posX + 124,
                    .y = static_cast<int16_t>(posY + 5 + i * 13),
                };

                font.renderSlow(format<64>("%d", i + startSlot + 1).data(), 0, idSettings);
                const auto& slot = SAVEGAME.registeredDigimon[startSlot + i];
                if (slot.digimonId != 0) {
                    font.renderSlow(slot.name.data(), 0, nameSettings);
                    font.renderSlow(getDigimonData(static_cast<DigimonType>(slot.digimonId))->name, 0, typeSettings);
                }
                else {
                    font.renderSlow(format<32>("%s.", COLORCODE_GREY).data(), 0, nameSettings);
                }
            }

            renderMenuBox(posX, posY, width, height);
        }
        {
            static constexpr auto posX   = toRelativeX(60);
            static constexpr auto posY   = toRelativeY(190);
            static constexpr auto width  = 200;
            static constexpr auto height = 22;
            renderNormalTextbox("Select registration slot", posX, posY, width, height);
        }
    }

    void renderConfirmRegister()
    {
        {
            static constexpr auto posX   = toRelativeX(40);
            static constexpr auto posY   = toRelativeY(28);
            static constexpr auto width  = 240;
            static constexpr auto height = 22;
            renderNormalTextbox("BATTLE REGISTRATION", posX, posY, width, height);
        }
        {
            static constexpr auto posX   = toRelativeX(56);
            static constexpr auto posY   = toRelativeY(50);
            static constexpr auto width  = 212;
            static constexpr auto height = 36;
            static constexpr auto string = "Do you want to register\n%s?";
            renderNormalTextbox(format(string, PARTNER_ENTITY.name).data(), posX, posY, width, height);
        }
        {
            static constexpr auto posX   = toRelativeX(56);
            static constexpr auto posY   = toRelativeY(86);
            static constexpr auto width  = 56;
            static constexpr auto height = 36;
            renderNormalTextbox("Yes\nNo", posX, posY, width, height);
        }
        {
            static constexpr auto posX   = toRelativeX(56);
            static constexpr auto posY   = toRelativeY(122);
            static constexpr auto width  = 212;
            static constexpr auto height = 36;
            static constexpr auto string = "%sThe registration will\nalso save the game.";
            renderNormalTextbox(format(string, COLORCODE_YELLOW).data(), posX, posY, width, height);
        }
    }

    void renderCantRegister()
    {
        static constexpr auto posX   = toRelativeX(40);
        static constexpr auto posY   = toRelativeY(64);
        static constexpr auto width  = 240;
        static constexpr auto height = 60;
        static constexpr auto string =
            "%sSince you started the game\nwithout a Memory Card you\ncan't save or register\nDigimon for VS mode.";
        renderNormalTextbox(format(string, COLORCODE_RED).data(), posX, posY, width, height);
    }

    void renderDoYouWantToSave()
    {
        {
            static constexpr auto posX   = toRelativeX(60);
            static constexpr auto posY   = toRelativeY(60);
            static constexpr auto width  = 188;
            static constexpr auto height = 22;
            static constexpr auto string = "Do you want to save?";
            renderNormalTextbox(string, posX, posY, width, height);
        }
        {
            static constexpr auto posX   = toRelativeX(60);
            static constexpr auto posY   = toRelativeY(82);
            static constexpr auto width  = 56;
            static constexpr auto height = 36;
            renderNormalTextbox("Yes\nNo", posX, posY, width, height);
        }
    }

    void renderCantRegisterBaby()
    {
        static constexpr auto posX   = toRelativeX(40);
        static constexpr auto posY   = toRelativeY(64);
        static constexpr auto width  = 240;
        static constexpr auto height = 48;
        static constexpr auto string = "%sYou can't register your\nPartner while it is still\nin a baby level.";
        renderNormalTextbox(format(string, COLORCODE_RED).data(), posX, posY, width, height);
    }

    using MainMenuFunction = void (*)();

    dtl::array<MainMenuFunction, 80> renderFunctions{
        renderInitialMenu,
        renderFormatMemoryCard,
        renderCheckingCard,
        renderMemoryCardError,
        nullRenderer,
        nullRenderer,
        nullRenderer,
        nullRenderer,
        nullRenderer,
        nullRenderer,
        renderSelectNewGameCard,
        renderCheckingCard,
        renderCheckingCard,
        renderCheckingCard,
        renderSelectSlotNewGame,
        renderConfirmSlotSelectionNewGame,
        renderCheckingCard,
        renderCheckingCard,
        nullRenderer,
        renderConfirmNoCard,
        renderSelectContinueGameCard,
        renderCheckingCard,
        renderCheckingCard,
        renderSelectSlotContinueGame,
        renderConfirmSlotSelectionContinueGame,
        renderCheckingCard,
        nullRenderer,
        nullRenderer,
        nullRenderer,
        nullRenderer,
        renderSelectEraseGameCard,
        renderCheckingCard,
        renderCheckingCard,
        renderSelectSlotDeleteGame,
        renderConfirmSlotSelectionDeleteGame,
        renderCheckingCard,
        nullRenderer,
        nullRenderer,
        nullRenderer,
        nullRenderer,
        renderSleepMenu,
        renderCheckingCard,
        renderCheckingCard,
        renderCheckingCard,
        nullRenderer,
        nullRenderer,
        nullRenderer,
        nullRenderer,
        renderConfirmOverwrite,
        renderCheckingCard,
        renderConfirmVSSlot,
        renderCheckingCard,
        renderSelectSlotBattleMode,
        renderConfirmSlotSelectionBattleMode,
        renderCheckingCard,
        nullRenderer,
        nullRenderer,
        nullRenderer,
        nullRenderer,
        nullRenderer,
        renderRegisterDigimon,
        renderSelectRegisterSlot,
        renderConfirmRegister,
        renderCheckingCard,
        renderCheckingCard,
        renderCheckingCard,
        renderConfirmOverwrite,
        renderCheckingCard,
        renderCantRegister,
        renderDoYouWantToSave,
        renderCantRegisterBaby,
        nullRenderer, // demo menu
        nullRenderer,
        nullRenderer, // demo menu option
        renderCheckingCard,
        renderCheckingCard,
        nullRenderer, // select slot in demo disc
        nullRenderer, // confirm select slot in demo disc
        renderCheckingCard,
        renderCheckingCard,
    };

    dtl::array<MainMenuFunction, 80> tickFunctions{
        tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld,
        tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld,
        tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld,
        tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld,
        tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld,
        tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld,
        tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld,
        tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld,
        tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld,
        tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld,
        tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld,
        tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld,
        tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld, tickMainMenuOld,
        tickMainMenuOld, tickMainMenuOld,
    };

    void drawMainMenuStrings(int32_t target)
    {
        MENU_ACTIVE_TIME = 0;
        CURRENT_MENU     = target;
        if (target == -1) return;
        auto offset = MENU_RENDER_MAPPING[target];
        if (offset == -1) return;

        MENU_DATA[offset].selectedIndex = MENU_DATA[offset].initialIndex;
        MENU_DATA[offset].scrollOffset  = 0;
        SAVE_SLOT_SCROLL_OFFSET         = 0;
        NEW_CARDS                       = 0;
    }
} // namespace

extern "C"
{
    void renderMainMenu(int32_t)
    {
        if (CURRENT_MENU < 0) return;

        auto offset = MENU_RENDER_MAPPING[CURRENT_MENU];
        if (offset != -1) renderMenuSelector(&MENU_DATA[offset]);

        renderFunctions[CURRENT_MENU]();
    }

    void tickMainMenu(int32_t)
    {
        if (TARGET_MENU != CURRENT_MENU) drawMainMenuStrings(TARGET_MENU);

        if (CURRENT_MENU < 0) return;

        tickFunctions[CURRENT_MENU]();
    }
}
