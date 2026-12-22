#include "BitsBox.hpp"
#include "Helper.hpp"
#include "Input.hpp"
#include "Inventory.hpp"
#include "ItemMenu.hpp"
#include "Script.hpp"
#include "VanillaTextbox.hpp"
#include "extern/dw1.hpp"

namespace
{
    constexpr dtl::array<ItemType, 78> recycleable{
        ItemType::RESTORE,
        ItemType::SUPER_RESTORE,
        ItemType::OFFENSE_CHIP,
        ItemType::DEFENSE_CHIP,
        ItemType::BRAIN_SHIP,
        ItemType::SPEED_CHIP,
        ItemType::HP_CHIP,
        ItemType::MP_CHIP,
        ItemType::DV_CHIP_A,
        ItemType::DV_CHIP_D,
        ItemType::DV_CHIP_E,
        ItemType::TRAINING_MANUAL,
        ItemType::ENEMY_REPEL,
        ItemType::ENEMY_BELL,
        ItemType::DELUXE_MUSHROOM,
        ItemType::GOLD_ACORN,
        ItemType::POWER_FRUIT,
        ItemType::POWER_ICE,
        ItemType::SPEED_LEAF,
        ItemType::SAGE_FRUIT,
        ItemType::MUSCLE_YAM,
        ItemType::CALM_BERRY,
        ItemType::DIGISEABASS,
        ItemType::CHAIN_MELON,
        ItemType::GREY_CLAWS,
        ItemType::FIREBALL,
        ItemType::FLAMEWING,
        ItemType::IRON_HOOF,
        ItemType::MONO_STONE,
        ItemType::STEEL_DRILL,
        ItemType::BLACK_WING,
        ItemType::SPIKE_CLUB,
        ItemType::FLAMEINGMANE,
        ItemType::WHITE_WING,
        ItemType::TORN_TATTER,
        ItemType::ELECTRO_RING,
        ItemType::RAINBOWHORN,
        /*
         * RAINBOWHORN exists twice in vanilla, making one entry redundant/unused, meanwhile WHITE_FANG is missing.
         * We'using the second RAINBOWHORN slot for WHITE_FANG instead
         */
        ItemType::WHITE_FANG,
        ItemType::ROOSTER,
        ItemType::UNIHORN,
        ItemType::HORN_HELMET,
        ItemType::SCISSOR_JAW,
        ItemType::FERTILIZER,
        ItemType::KOGA_LAWS,
        ItemType::WATERBOTTLE,
        ItemType::NORTH_STAR,
        ItemType::RED_SHELL,
        ItemType::HARD_SCALE,
        ItemType::BLUECRYSTAL,
        ItemType::ICE_CRYSTAL,
        ItemType::HAIR_GROWER,
        ItemType::SUNGLASSES,
        ItemType::METAL_PART,
        ItemType::FATAL_BONE,
        ItemType::CYBER_PART,
        ItemType::MEGA_HAND,
        ItemType::SILVER_BALL,
        ItemType::METAL_ARMOR,
        ItemType::CHAINSAW,
        ItemType::SMALL_SPEAR,
        ItemType::X_BANDAGE,
        ItemType::RAY_GUN,
        ItemType::GOLD_BANANA,
        ItemType::MYSTY_EGG,
        ItemType::RED_RUBY,
        ItemType::BETTLEPEARL,
        ItemType::CORAL_CHARM,
        ItemType::MOON_MIRROR,
        ItemType::BLUE_FLUTE,
        ItemType::OLD_ROD,
        ItemType::AMAZING_ROD,
        ItemType::LEOMONSTONE,
        ItemType::MANSION_KEY,
        ItemType::GEAR,
        ItemType::RAIN_PLANT,
        ItemType::STEAK,
        ItemType::FRIDGE_KEY,
        ItemType::AS_DECODER,
    };

    bool fillRecycleShopItemList()
    {
        bool hasSpace             = false;
        ITEM_MENU_LEFT->itemCount = 0;

        for (auto i = 0; i < INVENTORY_SIZE; i++) {
            if (INVENTORY_ITEM_TYPES[i] == ItemType::NONE) {
                hasSpace = true;
                break;
            }
        }

        for (auto i = 0; i < recycleable.size(); i++) {
            auto amount = GAME_STATE_DATA.recycleItems[i];
            if (amount == 0) continue;

            auto type = recycleable[i];
            auto ptr  = ITEM_MENU_LEFT->itemList + (ITEM_MENU_LEFT->itemCount * 2);
            ITEM_MENU_LEFT->itemCount++;
            ptr[0] = static_cast<uint8_t>(type);

            auto buyable = true;
            if (MONEY < getItem(type)->value)
                buyable = false;
            else {
                auto itemCount = getItemCount(type);
                if (itemCount == 99 || (!hasSpace && itemCount == 0)) buyable = false;
            }

            ptr[1] = amount | (buyable ? 0x80 : 0x00);
        }

        return ITEM_MENU_LEFT->itemCount != 0;
    }
} // namespace

int32_t getRecycleId(ItemType type)
{
    for (auto i = 0; i < recycleable.size(); i++)
        if (recycleable[i] == type) return i;

    return 0xFF;
}

void openRecycleShop()
{
    auto speaker = readPStat(0xFE);
    switch (SCRIPT_STATE_2) {
        case 0:
        {
            allocateItemMenuBox(&ITEM_MENU_LEFT, recycleable.size() * 2, 6, 210, 24, 6, 90);
            SHOP_ACTION_SELECTED = 0;
            HAS_BOUGHT_ANYTHING  = 0;
            SCRIPT_STATE_2       = 1;
            SCRIPT_TEXTBOX_MODE  = ScriptTextboxMode::CONFIRM;
            if (fillRecycleShopItemList()) {
                showShopkeeperTextbox(0, speaker, 0);
                SCRIPT_NEXT_STATE_2 = 3;
            }
            else {
                showShopkeeperTextbox(1, speaker, 0);
                SCRIPT_NEXT_STATE_2 = 2;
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
            createShopBitsBox(1);
            showShopkeepSelection(3, 0xFD, 2, &SHOP_ACTION_SELECTED);
            SCRIPT_STATE_2      = 1;
            SCRIPT_NEXT_STATE_2 = 4;
            SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::SELECTION;
            break;
        }
        case 4:
        {
            setInputRepeatMask(InputButtons::BUTTON_UP | InputButtons::BUTTON_DOWN);
            ITEM_MENU_TYPE = 2;
            createItemMenu();
            showShopkeeperTextbox(8, speaker, 0);
            SCRIPT_STATE_2      = 1;
            SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::BACKGROUND;
            break;
        }
        case 5:
        case 6:
        {
            triggerBoxCloseFlag(2);
            showShopkeeperTextbox(HAS_BOUGHT_ANYTHING ? 4 : 5, speaker, 0);
            SCRIPT_STATE_2      = 1;
            SCRIPT_NEXT_STATE_2 = 2;
            SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::CONFIRM;
            break;
        }
        case 7:
        {
            setInputRepeatMask(0);
            triggerBoxCloseFlag(1);

            showShopkeeperTextbox(isPartnerBaby() ? 13 : 10, speaker, 0);
            HAS_BOUGHT_ANYTHING = 1;
            SCRIPT_STATE_2      = 1;
            // bug: buying the item at the end of the list will leave the cursor stuck there and a ghost entry that can
            // be used to obtain an infinite amount of that item
            SCRIPT_NEXT_STATE_2 = fillRecycleShopItemList() ? 3 : 9;
            SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::CONFIRM;
            break;
        }
        case 8:
        {
            setInputRepeatMask(0);
            triggerBoxCloseFlag(1);
            showShopkeeperTextbox(11, speaker, 0);
            SCRIPT_STATE_2      = 1;
            SCRIPT_NEXT_STATE_2 = 3;
            SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::CONFIRM;
            break;
        }
        case 9:
        {
            setInputRepeatMask(0);
            triggerBoxCloseFlag(1);
            showShopkeeperTextbox(12, speaker, 0);
            SCRIPT_STATE_2      = 1;
            SCRIPT_NEXT_STATE_2 = 6;
            SCRIPT_TEXTBOX_MODE = ScriptTextboxMode::CONFIRM;
            break;
        }
    }
}
