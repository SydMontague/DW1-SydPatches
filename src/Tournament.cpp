#include "Tournament.hpp"

#include "Files.hpp"
#include "GameObjects.hpp"
#include "GameTime.hpp"
#include "Helper.hpp"
#include "Map.hpp"
#include "Math.hpp"
#include "Partner.hpp"
#include "Script.hpp"
#include "Sound.hpp"
#include "Tamer.hpp"
#include "extern/STD.hpp"
#include "extern/dw1.hpp"

namespace
{
    void reinitializeAfterTournament()
    {
        addObject(ObjectID::GAME_CLOCK, 0, tickGameClock, renderGameClock);
        addObject(ObjectID::STATUS_BAR, 0, nullptr, renderStatusBars);
        addObject(ObjectID::MAP, 0, nullptr, renderMap);
        addObject(ObjectID::POOP, 0, nullptr, renderPoop);
        Tamer_setState(0);
        Partner_setState(1);
    }
    TournamentConfig getTournamentConfig()
    {
        dtl::array<uint8_t, 0x70> array;

        auto tournamentId = readPStat(3);
        auto* scriptPtr   = getCupDataJumpTable(10, tournamentId);
        auto* scriptEntry = getCupDataJumpTableEntry(scriptPtr, 4);
        auto* entryPtr    = reinterpret_cast<uint8_t*>(scriptEntry + 2);
        int32_t count     = 0;
        TournamentConfig config;

        config.id = tournamentId;

        // TODO refactor this shit, maybe get the data from the script
        // fill viable Digimon array
        if (*entryPtr >= 0xFE) {
            for (int32_t i = 0; i < 0x70; i++) {
                if (isTriggerSet(200 + i)) continue;
                array[count++] = i;
            }
        }
        else {
            while (*entryPtr < 0xFE) {
                auto type = *entryPtr;
                entryPtr++;
                if (tournamentId != 22 && !isTriggerSet(200 + type)) continue;
                array[count++] = type;
            }
        }

        // pick participants
        if (count <= 7) {
            for (int32_t i = 0; i < count; i++)
                config.participants[i] = array[i];

            for (int32_t i = count; i < 7; i++)
                config.participants[i] = array[random(count)];
        }
        else {
            // vanilla messes with the 'count' value here, creating stupid results
            for (int32_t i = 0; i < 7; i++) {
                auto choice = random(count);
                auto type   = array[choice];
                if (type == 0xFF || type == static_cast<uint8_t>(PARTNER_ENTITY.type)) {
                    i--;
                    continue;
                }
                config.participants[i] = array[choice];
                array[choice]          = 0xFF;
            }
        }

        return config;
    }

} // namespace

extern "C"
{
    uint8_t* getCupDataJumpTableEntry(uint8_t* scriptPtr, int32_t id)
    {
        return getScript(ACTIVE_MAP_SCRIPT) + reinterpret_cast<uint16_t*>(scriptPtr)[id * 2 + 1];
    }

    uint8_t* getCupDataJumpTable(uint32_t section, uint32_t id)
    {
        auto ptr = getScript(ACTIVE_MAP_SCRIPT);
        ptr      = getScriptSection(ptr, section);
        return getCupDataJumpTableEntry(ptr, id);
    }

    void startTournament()
    {
        auto config = getTournamentConfig();
        stopBGM();
        loadDynamicLibrary(Overlay::STD_REL, nullptr, false, nullptr, nullptr);
        auto wins = STD_tournamentMain(&config);
        reinitializeAfterTournament();
        unsetTrigger(0x25);

        auto cup          = readPStat(3);
        auto requiredWins = cup == 5 ? 2 : 3;

        if (wins == requiredWins) {
            TOURNAMENTS_WON = enforceStatsLimits(ScriptStats::TOURNAMENTS_WON, TOURNAMENTS_WON + 1);
            setTrigger(cup + 15);
        }
        else {
            TOURNAMENTS_LOST = enforceStatsLimits(ScriptStats::TOURNAMENTS_LOST, TOURNAMENTS_LOST + 1);
        }

        TOURNAMENT_WINS = enforceStatsLimits(ScriptStats::TOURNAMENT_WINS, TOURNAMENT_WINS + wins);
        writePStat(255, wins);
    }

    int32_t minutesOfDay()
    {
        return MINUTE + HOUR * 60;
    }

    void updateTournamentRegistration()
    {
        // vanilla does this at the end of the function, but this would break due to the many returns
        updateMapLightState(); // TODO relocate somewhere sensible

        if (!isTriggerSet(37)) return;

        auto registeredType = readPStat(4);
        auto minutes        = minutesOfDay();

        if (static_cast<uint8_t>(PARTNER_ENTITY.type) != registeredType) {
            unsetTrigger(0x25);
            return;
        }

        auto tournamentDay = readPStat(2);
        if ((tournamentDay & 0x80) != 0) return;
        if (minutes < 720) return;
        if (IS_SCRIPT_PAUSED == 0) return;
        if (Tamer_getState() != 0) return;
        if (Partner_getState() != 1) return;

        for (const auto& val : UI_BOX_DATA)
            if (val.state != 0) return;

        if (minutes > 1380 || DAY != tournamentDay) {
            callScriptSection(0, 1242, true);
            unsetTrigger(0x25);
            return;
        }
        if (minutes < 1200) {
            if (!isTriggerSet(0x26)) return;
            unsetTrigger(0x26);
        }
        else {
            if (!isTriggerSet(0x27)) return;
            unsetTrigger(0x27);
        }

        callScriptSection(0, 1241, true);
    }
}
