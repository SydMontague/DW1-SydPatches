

#include "Input.hpp"
#include "ItemMenu.hpp"
#include "Math.hpp"
#include "Script.hpp"
#include "VanillaTextbox.hpp"
#include "constants.hpp"
#include "extern/dw1.hpp"

namespace
{
    int32_t getRarity()
    {
        auto roll = random(100);

        if (roll == 0) return 0;
        if (roll < 5) return 1;
        if (roll < 20) return 2;
        if (roll < 50) return 3;
        return 4;
    }

    constexpr int32_t getCardLine(int32_t oldAmount, const CardEntry& card)
    {
        if (oldAmount == 0) {
            switch (card.rarity) {
                case 0: return 2;
                case 1: return 3;
                default: return 4;
            }
        }

        if (oldAmount < 6) return 5;

        return 6;
    }

    bool isCardBuyable(int32_t card)
    {
        if (card == 0xFF) return false;
        if (MONEY < CARD_PRICES[CARD_DATA[card].rarity]) return false;
        if (getCardAmount(card) >= 9) return false;

        return true;
    }

    int32_t rollCard()
    {
        auto rarity = getRarity();

        dtl::array<int32_t, CARD_DATA.size()> cards;
        auto count = 0;

        for (auto i = 0; i < CARD_DATA.size(); i++) {
            const auto& card = CARD_DATA[i];
            if (card.rarity == rarity) cards[count++] = i;
        }

        return cards[random(count)];
    }

    void showCardTextbox()
    {
        auto id          = readPStat(0xF9);
        auto oldAmount   = getCardAmount(id);
        const auto& card = CARD_DATA[id];
        auto line        = getCardLine(oldAmount, card);

        if (oldAmount < 9) setCardAmount(id, oldAmount + 1);
        writePStat(0xF9, card.type);
        showMapheadTextbox(line, 0xFD, 0, 1235);
    }

    bool fillCardItemList()
    {
        auto ptr                  = ITEM_MENU_LEFT->itemList;
        ITEM_MENU_LEFT->itemCount = 6;
        auto hasAny               = false;

        for (auto i = 0; i < 6; i++) {
            auto card    = GAME_STATE_DATA.dailySingleCards[i];
            auto buyable = isCardBuyable(card);

            ptr[0] = card;
            ptr[1] = buyable;
            hasAny |= (card != 0xFF);

            ptr += 2;
        }

        return hasAny;
    }
} // namespace

bool shopFillSellCardList()
{
    auto ptr                  = ITEM_MENU_LEFT->itemList;
    ITEM_MENU_LEFT->itemCount = 64;
    bool hasAny               = false;

    for (auto i = 1; i < CARD_DATA.size() - 1; i++) {
        auto amount = getCardAmount(i);
        if (amount == 0) {
            ptr[0] = 0xFF;
            ptr[1] = 0;
        }
        else {
            ptr[0] = i;
            ptr[1] = amount;
            hasAny = true;
        }
        ptr += 2;
    }

    return hasAny;
}

void rollCardPack()
{
    switch (SCRIPT_STATE_2) {
        case 0:
        case 1:
        case 2:
        {
            writePStat(0xF9, rollCard());
            showCardTextbox();
            SCRIPT_NEXT_STATE_2 = SCRIPT_STATE_2 + 1;
            SCRIPT_STATE_2      = 4;
            SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::CONFIRM;
            break;
        }
        case 3: ACTIVE_INSTRUCTION = 0; break;
    }
}

void openBuyCardMenu()
{
    auto speaker = readPStat(0xFE);
    switch (SCRIPT_STATE_2) {
        case 0:
        {
            allocateItemMenuBox(&ITEM_MENU_LEFT, GAME_STATE_DATA.dailySingleCards.size() * 2, 6, 178, 24, 6, 90);
            if (fillCardItemList()) {
                SCRIPT_STATE_2      = 3;
                SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::NONE;
            }
            else {
                showMapheadTextbox(1, speaker, 0, 1235);
                SCRIPT_STATE_2      = 1;
                SCRIPT_NEXT_STATE_2 = 2;
                SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::CONFIRM;
            }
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
            setInputRepeatMask(InputButtons::BUTTON_UP | InputButtons::BUTTON_DOWN);
            ITEM_MENU_TYPE = 3;
            createCardMenu();
            showMapheadTextbox(0, speaker, 0, 1235);
            SCRIPT_STATE_2      = 1;
            SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::BACKGROUND;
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

void openSellCardMenu()
{
    auto speaker = readPStat(0xFE);
    switch (SCRIPT_STATE_2) {
        case 0:
        {
            allocateItemMenuBox(&ITEM_MENU_LEFT, CARD_DATA.size() * 2, 6, 210, 24, 6, 90);
            shopFillSellCardList();
            SCRIPT_STATE_2      = 3;
            SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::NONE;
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
            setInputRepeatMask(InputButtons::BUTTON_UP | InputButtons::BUTTON_DOWN);
            ITEM_MENU_TYPE = 4;
            createCardMenu();
            showMapheadTextbox(8, speaker, 0, 1235);
            SCRIPT_STATE_2      = 1;
            SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::BACKGROUND;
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
