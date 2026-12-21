#include "ItemFunctions.hpp"

#include "Entity.hpp"
#include "HealingParticles.hpp"
#include "Helper.hpp"
#include "InventoryUI.hpp"
#include "ItemEffects.hpp"
#include "Math.hpp"
#include "Model.hpp"
#include "Partner.hpp"
#include "Script.hpp"
#include "Tamer.hpp"
#include "constants.hpp"
#include "extern/BTL.hpp"
#include "extern/dtl/optional.hpp"
#include "extern/dw1.hpp"

namespace
{
    void handleAutopilot(ItemType itemId)
    {
        if (!IS_SCRIPT_PAUSED) return;

        callScriptSection(0, 1245, 0);
    }

    void handleOffChip(ItemType itemId)
    {
        addWithLimit(&PARTNER_ENTITY.stats.off, 50, 999);
    }

    void handleDefChip(ItemType itemId)
    {
        addWithLimit(&PARTNER_ENTITY.stats.def, 50, 999);
    }

    void handleSpeedChip(ItemType itemId)
    {
        addWithLimit(&PARTNER_ENTITY.stats.speed, 50, 999);
    }

    void handleBrainChip(ItemType itemId)
    {
        addWithLimit(&PARTNER_ENTITY.stats.brain, 50, 999);
    }

    void handleHPChip(ItemType itemId)
    {
        addWithLimit(&PARTNER_ENTITY.stats.hp, 500, 9999);
    }

    void handleMPChip(ItemType itemId)
    {
        addWithLimit(&PARTNER_ENTITY.stats.mp, 500, 9999);
    }

    void handleDVChipA(ItemType itemId)
    {
        addWithLimit(&PARTNER_ENTITY.stats.off, 100, 999);
        addWithLimit(&PARTNER_ENTITY.stats.brain, 100, 999);
        addLifetime(-24);
        addTamerLevel(10, -1);
    }

    void handleDVChipD(ItemType itemId)
    {
        addWithLimit(&PARTNER_ENTITY.stats.def, 100, 999);
        addWithLimit(&PARTNER_ENTITY.stats.speed, 100, 999);
        addLifetime(-24);
        addTamerLevel(10, -1);
    }

    void handleDVChipE(ItemType itemId)
    {
        addWithLimit(&PARTNER_ENTITY.stats.hp, 1000, 9999);
        addWithLimit(&PARTNER_ENTITY.stats.mp, 1000, 9999);
        addLifetime(-24);
        addTamerLevel(10, -1);
    }

    void handlePortaPottyItem(ItemType itemId)
    {
        handlePortaPotty();
    }

    void handleBandage(ItemType itemId)
    {
        if (handleMedicineHealing(100, 20)) addHealingParticleEffect(&PARTNER_ENTITY, false);
    }

    void handleMedicine(ItemType itemId)
    {
        if (handleMedicineHealing(100, 100)) addHealingParticleEffect(&PARTNER_ENTITY, false);
    }

    struct FoodData
    {
        ItemType itemId;
        int16_t energy;
        int16_t tiredness;
        int16_t happiness;
        int16_t discipline;
        int16_t weight;
        int16_t trainFlag;
        int16_t trainValue;
        int16_t trainDuration;
        int16_t sicknessChance;
        int16_t lifetime;
        int16_t healedHP;
        int16_t healedMP;
        int16_t addedHP;
        int16_t addedMP;
        int16_t addedOffense;
        int16_t addedDefense;
        int16_t addedSpeed;
        int16_t addedBrain;
    };

    constexpr dtl::array<FoodData, 35> FOOD_DATA = {{
        {
            .itemId         = ItemType::STEAK,
            .energy         = 32,
            .sicknessChance = 20,
            .healedHP       = 1000,
        },
        {
            .itemId   = ItemType::RAIN_PLANT,
            .healedMP = 1000,
        },
        {
            .itemId         = ItemType::CHAIN_MELON,
            .energy         = 50,
            .tiredness      = -50,
            .happiness      = 50,
            .weight         = 3,
            .sicknessChance = 3,
            .lifetime       = 20,
        },
        {
            .itemId         = ItemType::HAPPYMUSHROOM,
            .energy         = 15,
            .tiredness      = -30,
            .happiness      = 30,
            .weight         = 1,
            .sicknessChance = 30,
        },
        {
            .itemId         = ItemType::MOLDY_MEAT,
            .energy         = 30,
            .weight         = 2,
            .sicknessChance = 100,
        },
        {
            .itemId         = ItemType::DIGISEABASS,
            .energy         = 35,
            .weight         = 4,
            .sicknessChance = 20,
            .lifetime       = 3,
            .healedHP       = 9999,
            .healedMP       = 9999,
        },
        {
            .itemId = ItemType::DIGICATFISH,
            .energy = 49,
            .weight = 5,
        },
        {
            .itemId       = ItemType::BLACK_TROUT,
            .energy       = 27,
            .weight       = -2,
            .addedHP      = 10,
            .addedMP      = 10,
            .addedOffense = 1,
            .addedDefense = 1,
            .addedSpeed   = 1,
            .addedBrain   = 1,
        },
        {
            .itemId = ItemType::DIGITROUT,
            .energy = 22,
            .weight = 2,
        },
        {
            .itemId = ItemType::DIGISNAPPER,
            .energy = 12,
            .weight = 1,
        },
        {
            .itemId = ItemType::DIGIANCHOVY,
            .energy = 8,
            .weight = 1,
        },
        {
            .itemId  = ItemType::CALM_BERRY,
            .energy  = 20,
            .weight  = 2,
            .addedMP = 200,
        },
        {
            .itemId  = ItemType::MUSCLE_YAM,
            .energy  = 20,
            .weight  = 2,
            .addedHP = 200,
        },
        {
            .itemId     = ItemType::SAGE_FRUIT,
            .energy     = 20,
            .weight     = 2,
            .addedBrain = 20,
        },
        {
            .itemId     = ItemType::SPEED_LEAF,
            .energy     = 20,
            .weight     = 2,
            .addedSpeed = 20,
        },
        {
            .itemId       = ItemType::POWER_ICE,
            .energy       = 20,
            .weight       = 2,
            .addedDefense = 20,
        },
        {
            .itemId       = ItemType::POWER_FRUIT,
            .energy       = 20,
            .weight       = 2,
            .addedOffense = 20,
        },
        {
            .itemId   = ItemType::ORANGE_BANANA,
            .energy   = 24,
            .weight   = 2,
            .healedHP = 1000,
            .healedMP = 1000,
        },
        {
            .itemId = ItemType::PRICKLYPEAR,
            .energy = 33,
            .weight = -5,
        },
        {
            .itemId   = ItemType::SUPER_VEGGY,
            .energy   = 16,
            .weight   = 2,
            .healedMP = 9999,
        },
        {
            .itemId   = ItemType::SWEET_NUT,
            .energy   = 20,
            .weight   = 2,
            .healedHP = 9999,
        },
        {
            .itemId = ItemType::BIG_BERRY,
            .energy = 100,
            .weight = 10,
        },
        {
            .itemId = ItemType::GOLD_ACORN,
            .energy = 40,
            .weight = 4,
        },
        {
            .itemId     = ItemType::RED_BERRY,
            .energy     = 25,
            .tiredness  = -20,
            .happiness  = 20,
            .discipline = 20,
            .weight     = 2,
        },
        {
            .itemId    = ItemType::BLUE_APPLE,
            .energy    = 30,
            .happiness = 50,
            .weight    = 3,
        },
        {
            .itemId        = ItemType::DIGIPINE,
            .energy        = 22,
            .weight        = 2,
            .trainFlag     = 0x3F,
            .trainValue    = 15,
            .trainDuration = 6,
        },
        {
            .itemId       = ItemType::DELUXE_MUSHROOM,
            .energy       = 38,
            .weight       = 4,
            .addedHP      = 100,
            .addedMP      = 100,
            .addedOffense = 10,
            .addedDefense = 10,
            .addedSpeed   = 10,
            .addedBrain   = 10,
        },
        {
            .itemId     = ItemType::ICE_MUSHROOM,
            .energy     = 19,
            .discipline = 50,
            .weight     = 2,
        },
        {
            .itemId = ItemType::DIGIMUSHROOM,
            .energy = 12,
            .weight = 1,
        },
        {
            .itemId    = ItemType::SPINY_GREEN,
            .energy    = 9,
            .tiredness = -50,
            .weight    = 1,
        },
        {
            .itemId        = ItemType::HAWK_RADISH,
            .energy        = 15,
            .weight        = 3,
            .trainFlag     = 0x16,
            .trainValue    = 12,
            .trainDuration = 6,
        },
        {
            .itemId        = ItemType::SUPERCARROT,
            .energy        = 10,
            .weight        = -2,
            .trainFlag     = 0x29,
            .trainValue    = 12,
            .trainDuration = 6,
        },
        {
            .itemId    = ItemType::SIRLOIN,
            .energy    = 35,
            .tiredness = -5,
            .happiness = 3,
            .weight    = 3,
        },
        {
            .itemId = ItemType::GIANT_MEAT,
            .energy = 24,
            .weight = 2,
        },
        {
            .itemId = ItemType::MEAT,
            .energy = 12,
            .weight = 1,
        },
    }};

    constexpr FoodData getFoodData(ItemType type)
    {
        for (auto& ptr : FOOD_DATA)
            if (ptr.itemId == type) return ptr;

        return {};
    }

    // TODO function for every item
    void handleFood(ItemType itemId)
    {
        FoodData data = getFoodData(itemId);

        if (getRaiseData(PARTNER_ENTITY.type)->favoriteFood == itemId) {
            data.energy = data.energy * 14 / 10;
            data.happiness += 2;
        }

        addEnergy(data.energy);
        addTiredness(data.tiredness);
        addHappiness(data.happiness);
        addDiscipline(data.discipline);
        addWeight(data.weight);
        decreasePoopLevel();
        setTrainingBoost(data.trainFlag, data.trainValue, data.trainDuration);
        handleItemSickness(data.sicknessChance);
        addLifetime(data.lifetime);

        addWithLimit(&PARTNER_ENTITY.stats.hp, data.addedHP, HP_MAX);
        addWithLimit(&PARTNER_ENTITY.stats.mp, data.addedMP, MP_MAX);
        addWithLimit(&PARTNER_ENTITY.stats.currentHP, data.healedHP, PARTNER_ENTITY.stats.hp);
        addWithLimit(&PARTNER_ENTITY.stats.currentMP, data.healedMP, PARTNER_ENTITY.stats.mp);
        addWithLimit(&PARTNER_ENTITY.stats.off, data.addedOffense, OFF_MAX);
        addWithLimit(&PARTNER_ENTITY.stats.def, data.addedDefense, DEF_MAX);
        addWithLimit(&PARTNER_ENTITY.stats.speed, data.addedSpeed, SPEED_MAX);
        addWithLimit(&PARTNER_ENTITY.stats.brain, data.addedBrain, BRAIN_MAX);
    }

    void handleEvoItem(ItemType item)
    {
        auto target = getEvoItemTarget(item);

        if (target == DigimonType::INVALID) return;

        // vanilla checks for the level diff here as well, but that's redundant with willRefuseItem

        EVOLUTION_TARGET = static_cast<int16_t>(target);
        HAS_USED_EVOITEM = true;
        closeInventoryBoxes();
        Tamer_setState(6);
        Partner_setState(13);
    }

    void handleVarious(ItemType item)
    {
        if (PARTNER_ENTITY.stats.currentHP == 0) return;

        BTL_healStatusEffect(true);
    }

    void handleDoubleFloppy(ItemType item)
    {
        if (PARTNER_ENTITY.stats.currentHP == 0) return;

        addWithLimit(&PARTNER_ENTITY.stats.currentHP, 1500, PARTNER_ENTITY.stats.hp);
        addWithLimit(&PARTNER_ENTITY.stats.currentMP, 1500, PARTNER_ENTITY.stats.mp);
        addHealingParticleEffect(&PARTNER_ENTITY, false);
        if (GAME_STATE == 1) {
            addEntityText(&PARTNER_ENTITY, 0, 11, 1500, 1);
            addEntityText(&PARTNER_ENTITY, 0, 11, 1500, 2);
        }
    }

    void handleOmnipotent(ItemType item)
    {
        if (PARTNER_ENTITY.stats.currentHP == 0) return;

        BTL_healStatusEffect(false);
        handleDoubleFloppy(item);
    }

    void handleProtection(ItemType item)
    {
        COMBAT_DATA_PTR->fighter[0].flags.isProtected = true;
    }

    void handleRestoreItem(int32_t healAmount, bool removeStatus)
    {
        if (PARTNER_ENTITY.stats.currentHP == 0) startAnimation(&PARTNER_ENTITY, 0x2C);

        addWithLimit(&PARTNER_ENTITY.stats.currentHP, healAmount, PARTNER_ENTITY.stats.hp);
        addHealingParticleEffect(&PARTNER_ENTITY, true);

        if (GAME_STATE == 1) {
            BTL_removeDeathCountdown();
            addEntityText(&PARTNER_ENTITY, 0, 11, healAmount, 1);
            if (removeStatus) BTL_healStatusEffect(false);
        }
    }

    void handleRestore(ItemType item)
    {
        handleRestoreItem(PARTNER_ENTITY.stats.hp / 2, false);
    }

    void handleSuperRestore(ItemType item)
    {
        handleRestoreItem(9999, true);
    }

    void handleHPHealingItem(int32_t amount, bool particleEffect)
    {
        if (PARTNER_ENTITY.stats.currentHP == 0) return;

        addWithLimit(&PARTNER_ENTITY.stats.currentHP, amount, PARTNER_ENTITY.stats.hp);
        addHealingParticleEffect(&PARTNER_ENTITY, particleEffect);

        if (GAME_STATE == 1) addEntityText(&PARTNER_ENTITY, 0, 11, amount, 1);
    }

    void handleMPHealingItem(int32_t amount, bool particleEffect)
    {
        if (PARTNER_ENTITY.stats.currentHP == 0) return;

        addWithLimit(&PARTNER_ENTITY.stats.currentMP, amount, PARTNER_ENTITY.stats.mp);
        addHealingParticleEffect(&PARTNER_ENTITY, particleEffect);

        if (GAME_STATE == 1) addEntityText(&PARTNER_ENTITY, 0, 11, amount, 2);
    }

    void handleSmallHP(ItemType item)
    {
        handleHPHealingItem(500, false);
    }

    void handleMediumHP(ItemType item)
    {
        handleHPHealingItem(1500, false);
    }

    void handleLargeHP(ItemType item)
    {
        handleHPHealingItem(5000, true);
    }

    void handleSuperHP(ItemType item)
    {
        handleHPHealingItem(9999, true);
    }

    void handleSmallMP(ItemType item)
    {
        handleMPHealingItem(500, false);
    }

    void handleMediumMP(ItemType item)
    {
        handleMPHealingItem(1500, false);
    }

    void handleLargeMP(ItemType item)
    {
        handleMPHealingItem(5000, true);
    }

    void handleNothing(ItemType item) {}

    void buffStats(DigimonEntity* entity,
                   int32_t entityId,
                   int32_t amount,
                   int16_t* valuePtr,
                   uint8_t color,
                   uint8_t icon)
    {
        addWithLimit(valuePtr, amount, 999);
        addEntityText(entity, entityId, color, amount, icon);
    }

    void handleBuffDisk(ItemType item)
    {
        if (PARTNER_ENTITY.stats.currentHP == 0) return;

        const auto offLimit   = min((INITIAL_COMBAT_STATS[0].offense * 13) / 10, 999);
        const auto defLimit   = min((INITIAL_COMBAT_STATS[0].defense * 13) / 10, 999);
        const auto speedLimit = min((INITIAL_COMBAT_STATS[0].speed * 13) / 10, 999);

        switch (item) {
            case ItemType::OFFENSE_DISK:
            {
                auto gain = min(20, offLimit - PARTNER_ENTITY.stats.off);
                buffStats(&PARTNER_ENTITY, 0, gain, &PARTNER_ENTITY.stats.off, 11, 3);
                break;
            }
            case ItemType::DEFENSE_DISK:
            {
                auto gain = min(20, defLimit - PARTNER_ENTITY.stats.def);
                buffStats(&PARTNER_ENTITY, 0, gain, &PARTNER_ENTITY.stats.def, 11, 4);
                break;
            }
            case ItemType::SPEED_DISK:
            {
                auto gain = min(20, speedLimit - PARTNER_ENTITY.stats.speed);
                buffStats(&PARTNER_ENTITY, 0, gain, &PARTNER_ENTITY.stats.speed, 11, 5);
                break;
            }
            case ItemType::OMNI_DISK:
            {
                buffStats(&PARTNER_ENTITY, 0, 20, &PARTNER_ENTITY.stats.off, 11, 3);
                buffStats(&PARTNER_ENTITY, 0, 20, &PARTNER_ENTITY.stats.def, 11, 4);
                buffStats(&PARTNER_ENTITY, 0, 20, &PARTNER_ENTITY.stats.speed, 11, 5);
                break;
            }
            case ItemType::SUPER_OFFENSE_DISK:
            {
                auto gain = min(50, offLimit - PARTNER_ENTITY.stats.off);
                buffStats(&PARTNER_ENTITY, 0, gain, &PARTNER_ENTITY.stats.off, 11, 3);
                break;
            }
            case ItemType::SUPER_DEFENSE_DISK:
            {
                auto gain = min(50, defLimit - PARTNER_ENTITY.stats.def);
                buffStats(&PARTNER_ENTITY, 0, gain, &PARTNER_ENTITY.stats.def, 11, 4);
                break;
            }
            case ItemType::SUPER_SPEED_DISK:
            {
                auto gain = min(50, speedLimit - PARTNER_ENTITY.stats.speed);
                buffStats(&PARTNER_ENTITY, 0, gain, &PARTNER_ENTITY.stats.speed, 11, 5);
                break;
            }
            default: return;
        }

        BTL_addBuffDiskEffect(&PARTNER_ENTITY);
    }

    constexpr dtl::array<ItemFunction, 128> ITEM_FUNCTIONS{
        handleSmallHP,    handleMediumHP,  handleLargeHP,        handleSuperHP,  handleSmallMP,
        handleMediumMP,   handleLargeMP,   handleDoubleFloppy,   handleVarious,  handleOmnipotent,
        handleProtection, handleRestore,   handleSuperRestore,   handleBandage,  handleMedicine,
        handleBuffDisk,   handleBuffDisk,  handleBuffDisk,       handleBuffDisk, handleBuffDisk,
        handleBuffDisk,   handleBuffDisk,  handleAutopilot,      handleOffChip,  handleDefChip,
        handleBrainChip,  handleSpeedChip, handleHPChip,         handleMPChip,   handleDVChipA,
        handleDVChipD,    handleDVChipE,   handlePortaPottyItem, handleNothing,  handleNothing,
        handleNothing,    handleNothing,   handleNothing,        handleFood,     handleFood,
        handleFood,       handleFood,      handleFood,           handleFood,     handleFood,
        handleFood,       handleFood,      handleFood,           handleFood,     handleFood,
        handleFood,       handleFood,      handleFood,           handleFood,     handleFood,
        handleFood,       handleFood,      handleFood,           handleFood,     handleFood,
        handleFood,       handleFood,      handleFood,           handleFood,     handleFood,
        handleFood,       handleFood,      handleFood,           handleFood,     handleFood,
        handleFood,       handleEvoItem,   handleEvoItem,        handleEvoItem,  handleEvoItem,
        handleEvoItem,    handleEvoItem,   handleEvoItem,        handleEvoItem,  handleEvoItem,
        handleEvoItem,    handleEvoItem,   handleEvoItem,        handleEvoItem,  handleEvoItem,
        handleEvoItem,    handleEvoItem,   handleEvoItem,        handleEvoItem,  handleEvoItem,
        handleEvoItem,    handleEvoItem,   handleEvoItem,        handleEvoItem,  handleEvoItem,
        handleEvoItem,    handleEvoItem,   handleEvoItem,        handleEvoItem,  handleEvoItem,
        handleEvoItem,    handleEvoItem,   handleEvoItem,        handleEvoItem,  handleEvoItem,
        handleEvoItem,    handleEvoItem,   handleEvoItem,        handleEvoItem,  handleEvoItem,
        handleEvoItem,    handleEvoItem,   handleEvoItem,        handleEvoItem,  handleEvoItem,
        handleNothing,    handleNothing,   handleNothing,        handleNothing,  handleNothing,
        handleNothing,    handleFood,      handleFood,           handleNothing,  handleNothing,
        handleEvoItem,    handleEvoItem,   handleEvoItem,
    };

} // namespace

DigimonType getEvoItemTarget(ItemType item)
{
    switch (item) {
        case ItemType::GREY_CLAWS: return DigimonType::GREYMON;
        case ItemType::FIREBALL: return DigimonType::MERAMON;
        case ItemType::FLAMEWING: return DigimonType::BIRDRAMON;
        case ItemType::IRON_HOOF: return DigimonType::CENTARUMON;
        case ItemType::MONO_STONE: return DigimonType::MONOCHROMON;
        case ItemType::STEEL_DRILL: return DigimonType::DRIMOGEMON;
        case ItemType::WHITE_FANG: return DigimonType::TYRANNOMON;
        case ItemType::BLACK_WING: return DigimonType::DEVIMON;
        case ItemType::SPIKE_CLUB: return DigimonType::OGREMON;
        case ItemType::FLAMEINGMANE: return DigimonType::LEOMON;
        case ItemType::WHITE_WING: return DigimonType::ANGEMON;
        case ItemType::TORN_TATTER: return DigimonType::BAKEMON;
        case ItemType::ELECTRO_RING: return DigimonType::INVALID;
        case ItemType::RAINBOWHORN: return DigimonType::AIRDRAMON;
        case ItemType::ROOSTER: return DigimonType::KOKATORIMON;
        case ItemType::UNIHORN: return DigimonType::UNIMON;
        case ItemType::HORN_HELMET: return DigimonType::KABUTERIMON;
        case ItemType::SCISSOR_JAW: return DigimonType::KUWAGAMON;
        case ItemType::FERTILIZER: return DigimonType::VEGIEMON;
        case ItemType::KOGA_LAWS: return DigimonType::NINJAMON;
        case ItemType::WATERBOTTLE: return DigimonType::SEADRAMON;
        case ItemType::NORTH_STAR: return DigimonType::WHAMON;
        case ItemType::RED_SHELL: return DigimonType::SHELLMON;
        case ItemType::HARD_SCALE: return DigimonType::COELAMON;
        case ItemType::BLUECRYSTAL: return DigimonType::GARURUMON;
        case ItemType::ICE_CRYSTAL: return DigimonType::FRIGIMON;
        case ItemType::HAIR_GROWER: return DigimonType::MOJYAMON;
        case ItemType::SUNGLASSES: return DigimonType::NANIMON;
        case ItemType::METAL_PART: return DigimonType::METALGREYMON;
        case ItemType::FATAL_BONE: return DigimonType::SKULLGREYMON;
        case ItemType::CYBER_PART: return DigimonType::ANDROMON;
        case ItemType::MEGA_HAND: return DigimonType::MEGADRAMON;
        case ItemType::SILVER_BALL: return DigimonType::MAMEMON;
        case ItemType::METAL_ARMOR: return DigimonType::METALMAMEMON;
        case ItemType::CHAINSAW: return DigimonType::GIROMON;
        case ItemType::SMALL_SPEAR: return DigimonType::PIXIMON;
        case ItemType::X_BANDAGE: return DigimonType::MONZAEMON;
        case ItemType::RAY_GUN: return DigimonType::VADEMON;
        case ItemType::GOLD_BANANA: return DigimonType::ETEMON;
        case ItemType::MYSTY_EGG: return DigimonType::DIGITAMAMON;
        case ItemType::RED_RUBY: return DigimonType::PHOENIXMON;
        case ItemType::BETTLEPEARL: return DigimonType::HERCULESKABUTERIMON;
        case ItemType::CORAL_CHARM: return DigimonType::MEGASEADRAMON;
        case ItemType::MOON_MIRROR: return DigimonType::WEREGARURUMON;
        case ItemType::GIGA_HAND: return DigimonType::GIGADRAMON;
        case ItemType::NOBLE_MANE: return DigimonType::PANJYAMON;
        case ItemType::METAL_BANANA: return DigimonType::METALETEMON;

        default: return DigimonType::INVALID;
    }
}

void callItemFunction(ItemType type)
{
    auto index = static_cast<int32_t>(type);
    if (index < 0 || index >= ITEM_FUNCTIONS.size()) return;
    if (auto func = ITEM_FUNCTIONS[index]; func) func(type);
}
