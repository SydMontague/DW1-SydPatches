
#include "Script.hpp"
#include "Camera.hpp"
#include "Evolution.hpp"
#include "Files.hpp"
#include "GameTime.hpp"
#include "Helper.hpp"
#include "Input.hpp"
#include "Inventory.hpp"
#include "Math.hpp"
#include "MusicNameList.hpp"
#include "NPCEntity.hpp"
#include "Partner.hpp"
#include "RecycleShop.hpp"
#include "ScriptEngine.hpp"
#include "Sound.hpp"
#include "Tournament.hpp"
#include "VanillaText.hpp"
#include "VanillaTextbox.hpp"
#include "extern/dtl/algorithm.hpp"
#include "extern/dtl/array.hpp"
#include "extern/dtl/optional.hpp"
#include "extern/dtl/vector.hpp"
#include "extern/dw1.hpp"

namespace
{
    struct ScriptSectionEntry
    {
        uint16_t id;
        uint16_t offset;
    };

    struct MusicOverride
    {
        uint8_t font;
        uint8_t track;
    };

    dtl::array<const char*, 23> TOURNAMENT_NAME_LIST{
        "Grade D",       "Grade C",          "Grade B",       "Grade A",       "Grade S",       "Grade R",
        "Version 1 Cup", "Version 2 Cup",    "Version 3 Cup", "Version 4 Cup", "Version 0 Cup", "Fire Cup",
        "Grapple Cup",   "Thunder Wind Cup", "Cool Cup",      "Nature Cup",    "Metalic Cup",   "Filth Cup",
        "Dino Cup",      "Wing Cup",         "Animal Cup",    "Human Cup",     "Beetle Cup",
    };

    int32_t getShopkeeperScriptID()
    {
        constexpr dtl::array<DigimonType, 12> SHOPKEEPER_TYPES{
            DigimonType::NPC_PATAMON,
            DigimonType::NPC_UNIMON,
            DigimonType::NPC_BIYOMON,
            DigimonType::NPC_MONOCHROMON,
            DigimonType::NPC_DEVIMON,
            DigimonType::NPC_MAMEMON,
            DigimonType::NPC_NUMEMON,
            DigimonType::NPC_MOJYAMON,
            DigimonType::MARKET_MANAGER,
            DigimonType::NPC_BETAMON,
            DigimonType::INVALID,
            DigimonType::TAMER,
        };

        const auto speaker = readPStat(0xFE);
        if (speaker == 0xFF) return 0x4CE;

        const auto entityId = scriptIdToEntityId(speaker);
        if (entityId == 0xFF) return 0x4C4;

        const auto type = ENTITY_TABLE.getEntityById(entityId)->type;
        for (auto i = 0; i < SHOPKEEPER_TYPES.size(); i++)
            if (type == SHOPKEEPER_TYPES[i]) return 0x4C4 + i;

        return 0x4C4;
    }

    uint8_t* resolveMapHeadEntry(uint32_t sectionId, int32_t line)
    {
        auto script = getScript(0);
        auto offset = getScriptSection(script, sectionId);
        return script + *reinterpret_cast<uint16_t*>(offset + line * 4 + 2) + 2;
    }

    uint8_t* getShopkeeperLine(int32_t line)
    {
        auto scriptId = getShopkeeperScriptID();
        return resolveMapHeadEntry(scriptId, line);
    }

    constexpr uint8_t getColorFromSpeaker(uint32_t speaker)
    {
        if (speaker == 0xFD) return 6;
        if (speaker == 0xFC) return 10;
        if (speaker < 200) return 7;

        return 5;
    }

    int32_t getSpeakerName(uint32_t speaker, uint8_t* str)
    {
        constexpr dtl::array<const char*, 6> SPECIAL_SPEAKERS{
            "Sign",
            "Box",
            "Betamon",
            "Coelamon",
            "Tanemon",
            "Palmon",
        };

        const uint8_t* name = nullptr;

        if (speaker == 0xFF)
            return 0;
        else if (speaker == 0xFC)
            name = PARTNER_ENTITY.name;
        else if (speaker == 0xFD)
            name = getDigimonData(DigimonType::TAMER)->name;
        else if (speaker >= 200)
            name = reinterpret_cast<const uint8_t*>(SPECIAL_SPEAKERS[speaker - 200]);
        else
            name = getDigimonData(ENTITY_TABLE.getEntityById(scriptIdToEntityId(speaker))->type)->name;

        strcpy(str, name);
        return strlen(name);
    }

    dtl::optional<int32_t> getModelSlot(DigimonType type)
    {
        for (auto i = 0; i < LOADED_DIGIMON_MODELS.size(); i++) {
            if (LOADED_DIGIMON_MODELS[i] == type) return i;
        }
        return dtl::nullopt;
    }

    MusicOverride handleMusicOverride(uint8_t font)
    {
        auto override = readPStat(0xF5);
        switch (override) {
            case 0:
            {
                auto track = ((HOUR < 6 || HOUR > 20) ? 1 : 0);
                return {.font = font, .track = static_cast<uint8_t>(track)};
            }
            case 1: return {.font = font, .track = 0};
            case 2: return {.font = 6, .track = 2};
            case 3: return {.font = 11, .track = 2};
            case 4: return {.font = 15, .track = 2};
            case 5: return {.font = 21, .track = 0};
            case 6: return {.font = 21, .track = 1};
            case 7: return {.font = 26, .track = 0};
            case 8: return {.font = 26, .track = 1};
            case 9: return {.font = 27, .track = 0};
            case 10: return {.font = 27, .track = 1};
        }

        return {.font = font, .track = 0};
    }
} // namespace

extern "C"
{

    void initializeLoadedNPCModels()
    {
        LOADED_DIGIMON_MODELS = {
            DigimonType::INVALID,
            DigimonType::INVALID,
            DigimonType::INVALID,
            DigimonType::INVALID,
            DigimonType::INVALID,
            DigimonType::INVALID,
            DigimonType::INVALID,
            DigimonType::INVALID,
        };
    }

    void initializeScripts()
    {
        MAPHEAD_SCRIPT_PTR = MAPHEAD_SCRIPT_BUFFER.data();
        GAME_STATE_PTR     = &GAME_STATE_DATA;

        TEXTBOX_LINES_PTR = TEXTBOX_LINES_BUFFER.data();
        readFile("\\SCN\\MAPHEAD.SCN", MAPHEAD_SCRIPT_PTR);
        readFileSection("\\SCN\\DG.SCN", SCRIPT_OFFSET_TABLE.data(), 0, 0x2000);

        GAME_STATE_DATA     = {};
        CURRENT_SCRIPT_ID   = 0xFFFF;
        ACTIVE_MAP_SCRIPT   = 0xFFFF;
        MERIT               = 0;
        SCRIPT_STACK_OFFSET = 0;
        BATTLES_STARTED     = 0;
        BATTLES_FLED        = 0;
        TOURNAMENTS_WON     = 0;
        TOURNAMENT_WINS     = 0;
        TOURNAMENTS_LOST    = 0;
        TEXTBOX_ORIGIN_X    = -9999;
        TEXTBOX_ORIGIN_Y    = -9999;
        TEXTBOX_ORIGIN_Z    = -9999;
        inputInit();
        dailyPStatTrigger();
        initializeLoadedNPCModels();
    }

    void callScriptSection(int32_t scriptId, uint32_t scriptSection, uint32_t isEvent)
    {
        ACTIVE_SCRIPT             = getScript(scriptId);
        SCRIPT_POINTER            = getScriptSection(ACTIVE_SCRIPT, scriptSection);
        SCRIPT_SECTION            = scriptSection;
        TEXTBOX_CLOSE_MODE        = 0;
        CURRENT_DIALOGUE_OWNER    = 0xFD;
        SCRIPT_SECTION_IS_EVENT   = isEvent;
        TIMESPEED                 = readPStat(0);
        SOME_SCRIPT_SYNC_BIT      = 1;
        ACTIVE_INSTRUCTION        = 0;
        SCRIPT_MAP_CHANGE_ENABLED = 0;
        SCRIPT_PAUSED_GAME        = 0;
        IS_SCRIPT_PAUSED          = 0;
        ACTIVE_TALKED_TO_ENTITY   = TALKED_TO_ENTITY;

        for (auto& entry : SCRIPT_MOVEMENT)
            entry.type = ScriptMovement::NONE;

        initializeTextbox();
    }

    void runMapHeadScript(uint8_t mapId)
    {
        callScriptSection(0, mapId, true);
        tickScript();
    }

    uint8_t* getScript(uint32_t scriptId)
    {
        if (scriptId == 0) return MAPHEAD_SCRIPT_PTR;

        if (ACTIVE_MAP_SCRIPT != scriptId) {
            ACTIVE_MAP_SCRIPT = scriptId;
            readFileSection("\\SCN\\DG.SCN",
                            MAP_SCRIPT_BUFFER.data(),
                            SCRIPT_OFFSET_TABLE[scriptId],
                            SCRIPT_OFFSET_TABLE[scriptId + 1] - SCRIPT_OFFSET_TABLE[scriptId]);
        }

        return MAP_SCRIPT_BUFFER.data();
    }

    uint8_t* getScriptSection(uint8_t* ptr, int32_t section)
    {
        ScriptSectionEntry* entry = reinterpret_cast<ScriptSectionEntry*>(ptr + 2);

        while (true) {
            if (entry->id == section) return ptr + entry->offset;
            if (entry->id == 0xFFFF) return nullptr;
            entry++;
        }
    }

    int16_t enforceStatsLimits(ScriptStats type, int16_t value)
    {
        dtl::array<int16_t, 22> LIMITS{999, 999, 999, 999,  9999, 9999, 9999, 9999, 100, 100, 999,
                                       999, 999, 999, 9999, 9999, 9999, 999,  999,  999, 99,  10};

        auto limit = LIMITS[static_cast<int32_t>(type)];
        if (type == ScriptStats::CURRENT_HP) limit = PARTNER_ENTITY.stats.hp;
        if (type == ScriptStats::CURRENT_MP) limit = PARTNER_ENTITY.stats.mp;

        return dtl::min(value, limit);
    }

    int16_t* getStatsPointer(ScriptStats stat)
    {
        switch (stat) {
            case ScriptStats::OFFSENSE: return &PARTNER_ENTITY.stats.off;
            case ScriptStats::DEFENSE: return &PARTNER_ENTITY.stats.def;
            case ScriptStats::SPEED: return &PARTNER_ENTITY.stats.speed;
            case ScriptStats::BRAINS: return &PARTNER_ENTITY.stats.brain;
            case ScriptStats::MAX_HP: return &PARTNER_ENTITY.stats.hp;
            case ScriptStats::MAX_MP: return &PARTNER_ENTITY.stats.mp;
            case ScriptStats::CURRENT_HP: return &PARTNER_ENTITY.stats.currentHP;
            case ScriptStats::CURRENT_MP: return &PARTNER_ENTITY.stats.currentMP;
            case ScriptStats::TIREDNESS: return &PARTNER_PARA.tiredness;
            case ScriptStats::HAPPINESS: return &PARTNER_PARA.happiness;
            case ScriptStats::DISCIPLINE: return &PARTNER_PARA.discipline;
            case ScriptStats::ENERGY: return &PARTNER_PARA.energyLevel;
            case ScriptStats::VIRUS: return &PARTNER_PARA.virusBar;
            case ScriptStats::LIFETIME: return &PARTNER_PARA.remainingLifetime;
            case ScriptStats::MERIT: return &MERIT;
            case ScriptStats::STARTED_BATTLES: return &BATTLES_STARTED;
            case ScriptStats::FLED_BATTLES: return &BATTLES_FLED;
            case ScriptStats::TOURNAMENTS_WON: return &TOURNAMENTS_WON;
            case ScriptStats::TOURNAMENT_WINS: return &TOURNAMENT_WINS;
            case ScriptStats::TOURNAMENTS_LOST: return &TOURNAMENTS_LOST;
            case ScriptStats::WEIGHT: return &PARTNER_PARA.weight;
            case ScriptStats::TAMER_LEVEL: TMP_TAMER_LEVEL = TAMER_ENTITY.tamerLevel; return &TMP_TAMER_LEVEL;
            case ScriptStats::LIVES: TMP_LIVES = PARTNER_ENTITY.lives; return &TMP_LIVES;
        }

        return nullptr;
    }

    uint8_t scriptIdToEntityId(uint8_t scriptId)
    {
        if (scriptId == 253) return 0;
        if (scriptId == 252) return 1;

        for (auto i = 2; i < 10; i++) {
            const auto* entity = reinterpret_cast<NPCEntity*>(ENTITY_TABLE.getEntityById(i));
            if (entity && entity->scriptId == scriptId) return i;
        }

        return 0xFF;
    }

    uint32_t showTextbox(int32_t id, uint32_t speaker)
    {
        auto& textbox = TEXTBOX_DATA[id];
        auto* linePtr = TEXTBOX_LINES_PTR + textbox.lineOffset * 0x40;
        if (textbox.vramMode == VRAMMode::END_HALF) linePtr += 0x20;
        if (textbox.isDoubleBuffered) linePtr += ((textbox.activeBufferId ^ 1) * textbox.lineCount * 0x40);

        auto lineOffset = 0;
        if (speaker != 0xFF) {
            auto str = linePtr;
            str[0]   = 1;
            str[1]   = getColorFromSpeaker(speaker);
            str += 2;
            auto length = getSpeakerName(speaker, str);
            str += length;
            str[0] = 1;
            str[1] = 1;
            str[2] = 0xd;
            str[3] = 0;
            lineOffset += 0x40;
        }

        auto maxWidth     = 0;
        auto currentWidth = 0;
        auto str          = linePtr + lineOffset;
        while (true) {
            auto entry = SCRIPT_POINTER[0];
            switch (entry) {
                default:
                    str[0] = SCRIPT_POINTER[0];
                    str[1] = SCRIPT_POINTER[1];
                    str += 2;
                    SCRIPT_POINTER += 2;
                    currentWidth++;
                    break;
                case 0x01:
                case 0x02:
                case 0x0C:
                case 0x0E:
                    str[0] = SCRIPT_POINTER[0];
                    str[1] = SCRIPT_POINTER[1];
                    str += 2;
                    SCRIPT_POINTER += 2;
                    break;
                case 0x03:
                    str[0] = SCRIPT_POINTER[0];
                    str[1] = SCRIPT_POINTER[1];
                    str[2] = SCRIPT_POINTER[2];
                    str[3] = SCRIPT_POINTER[3];
                    str += 4;
                    SCRIPT_POINTER += 4;
                    break;
                case 0x04:
                {
                    auto value = readPStat(SCRIPT_POINTER[1]);
                    str        = intToStringSJIS(str, value, 3, 1);
                    SCRIPT_POINTER += 2;
                    break;
                }
                case 0x05:
                {
                    SCRIPT_POINTER += 2;
                    auto width = getSpeakerName(0xFD, str);
                    str += width;
                    currentWidth += (width / 2);
                    break;
                }
                case 0x06:
                {
                    SCRIPT_POINTER += 2;
                    auto width = getSpeakerName(0xFC, str);
                    str += width;
                    currentWidth += (width / 2);
                    break;
                }
                case 0x07:
                {
                    auto name = getDigimonData(static_cast<DigimonType>(readPStat(SCRIPT_POINTER[1])))->name;
                    strcpy(str, name);
                    auto length = strlen(name);
                    str += length;
                    currentWidth += (length / 2);
                    SCRIPT_POINTER += 2;
                    break;
                }
                case 0x08:
                {
                    auto name = MOVE_NAMES[readPStat(SCRIPT_POINTER[1])];
                    strcpy(str, name);
                    auto length = strlen(name);
                    str += length;
                    currentWidth += (length / 2);
                    SCRIPT_POINTER += 2;
                    break;
                }
                case 0x09:
                {
                    auto name = getItem(static_cast<ItemType>(readPStat(SCRIPT_POINTER[1])))->name;
                    strcpy(str, name);
                    auto length = strlen(name);
                    str += length;
                    currentWidth += (length / 2);
                    SCRIPT_POINTER += 2;
                    break;
                }
                case 0x0A:
                {
                    SCRIPT_POINTER += 2;
                    str = intToStringSJIS(str, MONEY, 6, 0);
                    break;
                }
                case 0x0B:
                {
                    SCRIPT_POINTER += 2;
                    str = intToStringSJIS(str, MERIT, 4, 0);
                    break;
                }
                case 0x0D:
                {
                    str[0] = SCRIPT_POINTER[0];
                    str[1] = SCRIPT_POINTER[1];
                    SCRIPT_POINTER += 2;
                    maxWidth     = dtl::max(maxWidth, currentWidth);
                    currentWidth = 0;

                    if (*SCRIPT_POINTER == 0) {
                        str[0] = 0;
                        str[1] = 0;
                        SCRIPT_POINTER += 2;
                        if (SCRIPT_POINTER[0] != 0x1A) textbox.pageReady = 1;
                        textbox.writeCount++;
                        ACTIVE_INSTRUCTION = 0x1A;
                        return maxWidth;
                    }

                    lineOffset += 0x40;
                    str = linePtr + lineOffset;
                    break;
                }
                case 0x10:
                {
                    SCRIPT_POINTER += 2;
                    str = intToStringSJIS(str, SHOP_VARIABLE, 5, 0);
                    break;
                }
                case 0x11:
                {
                    auto name = reinterpret_cast<const uint8_t*>(MUSIC_NAME_LIST[readPStat(SCRIPT_POINTER[1])]);
                    strcpy(str, name);
                    auto length = strlen(name);
                    str += length;
                    currentWidth += (length / 2);
                    SCRIPT_POINTER += 2;
                    break;
                }
                case 0x12:
                {
                    auto name = reinterpret_cast<const uint8_t*>(TOURNAMENT_NAME_LIST[readPStat(SCRIPT_POINTER[1])]);
                    strcpy(str, name);
                    auto length = strlen(name);
                    str += length;
                    currentWidth += (length / 2);
                    SCRIPT_POINTER += 2;
                    break;
                }
                case 0x13:
                {
                    SCRIPT_POINTER += 2;
                    str = intToStringSJIS(str, TOURNAMENTS_WON, 3, true);
                    break;
                }
                case 0x14:
                {
                    SCRIPT_POINTER += 2;
                    str = intToStringSJIS(str, TOURNAMENT_WINS, 3, true);
                    break;
                }
                case 0x15:
                {
                    SCRIPT_POINTER += 2;
                    str = intToStringSJIS(str, TOURNAMENTS_LOST, 3, true);
                    break;
                }
            }
        }
    }

    uint32_t showTextboxReady(int32_t textboxId, int32_t speaker)
    {
        TEXTBOX_DATA[textboxId].pageReady = 1;
        return showTextbox(textboxId, speaker);
    }

    void scriptStartTournament()
    {
        if (SCRIPT_STATE_2 == 3) ACTIVE_INSTRUCTION = 0;
        if (SCRIPT_STATE_2 == 2) {
            closeBox(0);
            startTournament();
            ACTIVE_INSTRUCTION = 0;
        }
        if (SCRIPT_STATE_2 == 1) return;
        if (SCRIPT_STATE_2 == 0) SCRIPT_STATE_2 = 2;
    }

    void checkTournamentMedalConditions()
    {
        // in vanilla this is leftover code that is duplicated elsewhere
        // removing this fixes the ability to get the 100 tournament won medal by winning just 100 battles
        return;
    }

    void scriptCheckTournamentMedal()
    {
        ACTIVE_INSTRUCTION = 0;
        // in vanilla this is leftover code that is duplicated elsewhere
        // removing this fixes the ability to get the 100 tournament won medal by winning just 100 battles
        return;
    }

    void handleItemLoss()
    {
        dtl::vector<int32_t> validSlots;
        validSlots.reserve(INVENTORY_SIZE);
        for (auto i = 0; i < INVENTORY_SIZE; i++) {
            if (INVENTORY_ITEM_TYPES[i] != ItemType::NONE) {
                validSlots.push_back(i);
            }
        }

        auto itemCount = validSlots.size() * 30 / 100;
        writePStat(200, itemCount); // TODO: is this ever actually used?

        for (auto i = 0; i < itemCount; i++) {
            // vanilla counts the number of taken item slots here to determine the upper limit, which means that after
            // the first iteration the last items in the bag can't be lost anymore
            // instead we're always using the full range of viable items
            auto roll        = random(validSlots.size());
            auto slot        = validSlots[roll];
            validSlots[roll] = validSlots.back();
            validSlots.pop_back();

            auto type      = INVENTORY_ITEM_TYPES[slot];
            auto recycleId = getRecycleId(type);
            if (recycleId != 0xFF) {
                auto& amount = GAME_STATE_PTR->recycleItems[recycleId];
                amount += INVENTORY_ITEM_AMOUNTS[slot];
                if (amount > 99) amount = 99;
            }
            removeItem(type, 99);
        }
    }

    void dailyPStatTrigger()
    {
        for (auto i = 0; i < 6; i++) {
            auto card = random(0x40) + 1;
            while (GAME_STATE_PTR->dailySingleCards.contains(card) || card == 4)
                card = random(0x40) + 1;

            GAME_STATE_PTR->dailySingleCards[i] = card;
        }

        for (auto i = 0x1C; i < 0x20; i++) {
            auto val = readPStat(i);
            if (val != 0xFF) writePStat(i, val + 1);
        }

        auto val = readPStat(2);
        if (val != 0xFF) writePStat(2, val & 0x7F);
    }

    bool isPartnerBaby()
    {
        // vanilla compares against a list of Digimon IDs, but why do that when we can just check the data?
        auto level = getDigimonData(PARTNER_ENTITY.type)->level;
        return level == Level::FRESH || level == Level::IN_TRAINING;
    }

    void setDialogueOwner(int32_t speaker)
    {
        if (CURRENT_DIALOGUE_OWNER == speaker) return;

        CURRENT_DIALOGUE_OWNER = speaker;
        scriptPauseGame(speaker);
        setupDialogueBox(speaker);
    }

    void showMapheadSelection(int32_t line,
                              int32_t speaker,
                              int32_t selectionCount,
                              uint32_t* usePreviousSelection,
                              uint16_t sectionId)
    {
        if (speaker == 0xFE) {
            CURRENT_DIALOGUE_OWNER = 0xFF;
            speaker                = 0xFD;
        }
        else
            setDialogueOwner(speaker);

        auto backup = SCRIPT_POINTER;
        if (sectionId == 0xFF)
            SCRIPT_POINTER = getShopkeeperLine(line);
        else
            SCRIPT_POINTER = resolveMapHeadEntry(sectionId, line);
        SELECTION_COUNT = selectionCount;
        if (*usePreviousSelection == 0) {
            *usePreviousSelection = 1;
            SELECTION_CURRENT     = 0;
        }
        auto glypthCount          = showTextboxReady(0, CURRENT_DIALOGUE_OWNER);
        SELECTION_CURSOR_WIDTH    = glypthCount * 12 + 2;
        SELECTION_CURSOR_OFFSET_Y = speaker == 0xFF ? 0 : 13;
        ACTIVE_INSTRUCTION        = 100;
        SCRIPT_POINTER            = backup;
    }

    void scriptShowSelection()
    {
        SELECTION_COUNT   = readScriptUByte();
        SELECTION_CURRENT = 0;
        SELECTION_POINTER = reinterpret_cast<uint16_t*>(SCRIPT_POINTER);
        SCRIPT_POINTER += ((SELECTION_COUNT + 1) * 2);

        auto width             = showTextbox(0, CURRENT_DIALOGUE_OWNER);
        SELECTION_CURSOR_WIDTH = dtl::min(width * 12 + 2, 240U);
        SCRIPT_POINTER += 2;
        SELECTION_END_POINTER     = SCRIPT_POINTER;
        SELECTION_CURSOR_OFFSET_Y = CURRENT_DIALOGUE_OWNER == 0xFF ? 0 : 13;
        ACTIVE_INSTRUCTION        = 0x10;
    }

    void showMapheadTextbox(int32_t line, int32_t speaker, int32_t textboxId, int32_t sectionId)
    {
        if (textboxId == 0 && speaker != 0xFE) setDialogueOwner(speaker);

        auto backup    = SCRIPT_POINTER;
        SCRIPT_POINTER = sectionId == 0xFF ? getShopkeeperLine(line) : resolveMapHeadEntry(sectionId, line);
        if (speaker == 0xFE) speaker = 0xFF;

        showTextboxReady(textboxId, speaker);
        ACTIVE_INSTRUCTION = 100;
        SCRIPT_POINTER     = backup;
    }

    void lostAllLives()
    {
        switch (SCRIPT_STATE_2) {
            case 0:
            {
                auto masteredMoves = getNumMasteredMoves();
                // lose (20 - TamerLevel * 2) percent of moves, rounded up
                auto loseCount = ((10 - TAMER_ENTITY.tamerLevel) * 2 * masteredMoves + 50) / 100;
                if (loseCount == 0)
                    ACTIVE_INSTRUCTION = 0;
                else {
                    writePStat(0xF4, loseCount);
                    SCRIPT_STATE_2 = 2;
                }
                break;
            }
            case 1: break;
            case 2:
            {
                dtl::array<uint8_t, 58> moveArray;
                auto moveCount = 0;

                for (auto i = 0; i < moveArray.size(); i++) {
                    if (!hasMove(i)) continue;
                    moveArray[moveCount++] = i;
                }

                auto move = moveArray[random(moveCount)];
                unlearnMove(move);
                writePStat(0xF3, move);
                showMapheadTextbox(7, 0xFF, 0, 1240);
                SCRIPT_STATE_2      = 1;
                SCRIPT_NEXT_STATE_2 = 3;
                SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::CONFIRM;
                break;
            }
            case 3:
            {
                auto remaining = readPStat(0xF4) - 1;
                if (remaining <= 0) {
                    ACTIVE_INSTRUCTION = 0;
                }
                else {
                    writePStat(0xF4, remaining);
                    SCRIPT_STATE_2 = 2;
                }
                break;
            }
        }
    }

    bool flipTextboxPage(int32_t id)
    {
        auto& box = TEXTBOX_DATA[id];

        if (!box.isDoubleBuffered) return false;
        if (!box.registered) return true;
        if (box.writeCount != box.renderCount) return true;
        if (!box.pageReady) return false;

        box.activeBufferId ^= 1;
        box.flipCount++;
        box.pageReady = false;
        return true; // vanilla lacks a return, causing UB
    }

    void loadShopLibrary()
    {
        // SHOP_REL is never actually used
    }

    uint8_t readPStat(uint32_t address)
    {
        return GAME_STATE_DATA.pstats[address];
    }

    void writePStat(uint32_t address, uint8_t value)
    {
        GAME_STATE_DATA.pstats[address] = value;
    }

    bool isTriggerSet(uint32_t trigger)
    {
        auto byte = trigger / 8;
        auto bit  = trigger % 8;
        return GAME_STATE_DATA.triggers[byte] & (1 << bit);
    }

    void setTrigger(uint32_t trigger)
    {
        auto byte = trigger / 8;
        auto bit  = trigger % 8;
        GAME_STATE_DATA.triggers[byte] |= (1 << bit);
    }

    void unsetTrigger(uint32_t trigger)
    {
        auto byte = trigger / 8;
        auto bit  = trigger % 8;
        GAME_STATE_DATA.triggers[byte] &= ~(1 << bit);
    }

    void resetBGM()
    {
        ACTIVE_BGM_FONT = 0xFF;
        stopBGM();
    }

    void playBGM(uint8_t soundFont)
    {
        if (soundFont == 0xFF) {
            resetBGM();
            return;
        }

        auto music       = handleMusicOverride(soundFont);
        ACTIVE_BGM_FONT  = music.font;
        ACTIVE_BGM_TRACK = music.track;
        stopBGM();
        playMusic(ACTIVE_BGM_FONT, ACTIVE_BGM_TRACK);
    }

    void updateBGM()
    {
        if (ACTIVE_BGM_FONT == 0xFF) {
            resetBGM();
            return;
        }

        auto music = handleMusicOverride(ACTIVE_BGM_FONT);
        if (ACTIVE_BGM_FONT == music.font && ACTIVE_BGM_TRACK == music.track) return;

        ACTIVE_BGM_FONT  = music.font;
        ACTIVE_BGM_TRACK = music.track;
        stopBGM();
        playMusic(ACTIVE_BGM_FONT, ACTIVE_BGM_TRACK);
    }

    void forceUpdateBGM()
    {
        playBGM(ACTIVE_BGM_FONT);
    }

    int32_t getCardAmount(uint8_t cardId)
    {
        const auto& entry = GAME_STATE_DATA.cards[cardId / 2];
        if ((cardId % 2) == 0)
            return (entry & 0x0F);
        else
            return (entry & 0xF0) >> 4;
    }

    void setCardAmount(uint8_t cardId, int32_t amount)
    {
        auto& entry = GAME_STATE_DATA.cards[cardId / 2];
        if ((cardId % 2) == 0)
            entry = (entry & 0xF0) | amount;
        else
            entry = (entry & 0x0F) | (amount << 4);
    }

    void scriptLoadModel(DigimonType type)
    {
        auto slot = getModelSlot(DigimonType::INVALID);
        if (!slot.has_value()) return;

        LOADED_DIGIMON_MODELS[slot.value()] = type;
        loadNPCModel(type);
    }

    void scriptUnloadModel(DigimonType type)
    {
        auto slot = getModelSlot(type);
        if (!slot.has_value()) return;

        LOADED_DIGIMON_MODELS[slot.value()] = DigimonType::INVALID;
        unloadDigimonModel(type);
    }
}

void triggerSeadramonCutscene()
{
    callScriptSection(0, 1252, 0);
}

void checkArenaMap(int32_t mapId)
{
    constexpr dtl::array<uint16_t, 2> arenaMaps{0xD0, 0xDF};

    if (!arenaMaps.contains(mapId)) return;

    loadDynamicLibrary(Overlay::DGET_REL, nullptr, false, nullptr, nullptr);
}

uint8_t readScriptUByte()
{
    return *SCRIPT_POINTER++;
}

uint16_t readScriptUShort()
{
    auto value = *reinterpret_cast<uint16_t*>(SCRIPT_POINTER);
    SCRIPT_POINTER += 2;
    return value;
}

int16_t readScriptShort()
{
    auto value = *reinterpret_cast<int16_t*>(SCRIPT_POINTER);
    SCRIPT_POINTER += 2;
    return value;
}

int32_t readScriptInt()
{
    return readScriptUShort() + (readScriptShort() << 16);
}

void scriptPauseGame(int32_t speaker)
{
    if (SCRIPT_PAUSED_GAME == 0) {
        SCRIPT_PAUSED_GAME = 1;
        setMovementEnabled(0, 1);
        setMovementEnabled(1, 1);
        unsetCameraFollowPlayer();
        writePStat(0, 3);
        clearTextArea();
        stopGameTime();
        if (SCRIPT_SECTION_IS_EVENT != 0 && !isTriggerSet(44)) {
            auto id = scriptIdToEntityId(SCRIPT_SECTION);
            if (id != 0xFF) {
                SCRIPT_MOVEMENT[0].type        = ScriptMovement::LOOK_AT_ENTITY;
                SCRIPT_MOVEMENT[0].targetId    = SCRIPT_SECTION;
                SCRIPT_MOVEMENT[0].selfEntity  = 0xFD;
                SCRIPT_MOVEMENT[id].type       = ScriptMovement::LOOK_AT_ENTITY;
                SCRIPT_MOVEMENT[id].selfEntity = SCRIPT_SECTION;
                SCRIPT_MOVEMENT[id].targetId   = 0xFD;
            }
        }
    }

    unsetTrigger(44);
    if (speaker < 200) {
        auto id = scriptIdToEntityId(speaker);
        if (id != 0xFF) setMovementEnabled(id, 1);
    }
}
