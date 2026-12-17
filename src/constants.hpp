#pragma once

#include "extern/stddef.hpp"

/*
 * Global Constants and magic values goes here.
 */
constexpr auto HAPPINESS_MIN   = -100;
constexpr auto HAPPINESS_MAX   = 100;
constexpr auto HAPPINESS_MID   = HAPPINESS_MIN + ((HAPPINESS_MAX - HAPPINESS_MIN) / 2);
constexpr auto DISCIPLINE_MIN  = 0;
constexpr auto DISCIPLINE_MAX  = 100;
constexpr auto DISCIPLINE_MID  = DISCIPLINE_MIN + ((DISCIPLINE_MAX - DISCIPLINE_MIN) / 2);
constexpr auto TIREDNESS_MIN   = 0;
constexpr auto TIREDNESS_MAX   = 100;
constexpr auto ENERGY_MIN      = 0;
constexpr auto WEIGHT_MIN      = 1;
constexpr auto WEIGHT_MAX      = 99;
constexpr auto VIRUS_MIN       = 0;
constexpr auto VIRUS_MAX       = 16;
constexpr auto HP_MIN          = 1;
constexpr auto HP_MAX          = 9999;
constexpr auto MP_MIN          = 1;
constexpr auto MP_MAX          = 9999;
constexpr auto OFF_MIN         = 1;
constexpr auto OFF_MAX         = 999;
constexpr auto DEF_MIN         = 1;
constexpr auto DEF_MAX         = 999;
constexpr auto SPEED_MIN       = 1;
constexpr auto SPEED_MAX       = 999;
constexpr auto BRAIN_MIN       = 1;
constexpr auto BRAIN_MAX       = 999;
constexpr auto MIN_MONEY       = 0;
constexpr auto MAX_MONEY       = 999999;
constexpr auto MIN_MERIT       = 0;
constexpr auto MAX_MERIT       = 9999;
constexpr auto MIN_TAMER_LEVEL = 0;
constexpr auto MAX_TAMER_LEVEL = 10;

constexpr auto FINISHER_CHARGE_TIME = 80;

constexpr dtl::array<int32_t, 5> CARD_PRICES{5000, 1500, 500, 100, 50}; // TODO: duplicate with ItemMenu.cpp, unify

/*
 * User facing strings go here.
 */
constexpr uint8_t isSickStr[] = "is sick.";
