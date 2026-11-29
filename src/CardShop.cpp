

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
} // namespace

extern "C"
{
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

    bool hasAnyCardToBuy()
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
}
