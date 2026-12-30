#include "chocobo_retail.h"

// The name of the bird of the special rival.
#if defined(RETAIL_JP) || defined(RETAIL_JP_INT)
u8 g_ChocoboTeiohName[8] = {0x66, 0x68, 0x48, 0x68, 0x44, 0x40, 0x6C, 0xFF} /* "トウホウフハイ" */;
#else
u8 g_ChocoboTeiohName[8] = {0x34, 0x25, 0x29, 0x2F, 0x28, 0xFF, 0xFF, 0xFF} /* 8, "TEIOH" */;
#endif

// The prizes of each class: the prize, bonusOnly, unused, exclusive. Some stand here more than once
// and are drawn more often.
ChocoboPoolEntry g_ChocoboPrizeTableS[1 + CHOCOBO_S_PRIZES] = {
    {count: CHOCOBO_S_PRIZES},
    {{PRIZE_TURBO_ETHER, 1, 5, 0}},
    {{PRIZE_HERO_DRINK, 0, 5, 0}},
    {{PRIZE_ELIXIR, 0, 5, 1}},
    {{PRIZE_COUNTER, 0, 5, 1}},
    {{PRIZE_ENEMY_AWAY, 1, 5, 1}},
    {{PRIZE_SNEAK_ATTACK, 1, 5, 1}},
    {{PRIZE_SWIFT_BOLT, 1, 5, 0}},
    {{PRIZE_FIRE_VEIL, 1, 5, 0}},
    {{PRIZE_BOLT_PLUME, 0, 2, 0}},
    {{PRIZE_FIRE_VEIL, 1, 5, 0}},
    {{PRIZE_PHOENIX_DOWN, 0, 20, 0}},
    {{PRIZE_ICE_CRYSTAL, 0, 5, 0}},
    {{PRIZE_MEGALIXIR, 1, 5, 1}},
    {{PRIZE_TURBO_ETHER, 0, 5, 0}},
    {{PRIZE_SPRINT_SHOES, 1, 5, 1}},
    {{PRIZE_SWIFT_BOLT, 0, 5, 0}},
    {{PRIZE_CATS_BELL, 1, 5, 1}},
    {{PRIZE_ELIXIR, 0, 5, 1}},
    {{PRIZE_CHOCOBRACELET, 1, 5, 1}},
    {{PRIZE_ICE_CRYSTAL, 1, 5, 0}},
    {{PRIZE_PRECIOUS_WATCH, 1, 5, 1}},
    {{PRIZE_MAGIC_COUNTER, 1, 5, 1}},
};

ChocoboPoolEntry g_ChocoboPrizeTableA[1 + CHOCOBO_A_PRIZES] = {
    {count: CHOCOBO_A_PRIZES},
    {{PRIZE_ETHER, 0, 20, 0}},
    {{PRIZE_HERO_DRINK, 0, 10, 0}},
    {{PRIZE_SWIFT_BOLT, 1, 10, 0}},
    {{PRIZE_FIRE_VEIL, 1, 10, 0}},
    {{PRIZE_FIRE_FANG, 0, 10, 0}},
    {{PRIZE_ICE_CRYSTAL, 1, 10, 0}},
    {{PRIZE_COUNTER, 0, 10, 1}},
    {{PRIZE_ENEMY_AWAY, 1, 5, 1}},
    {{PRIZE_BOLT_PLUME, 0, 10, 0}},
    {{PRIZE_FIRE_FANG, 0, 10, 0}},
    {{PRIZE_ANTARCTIC_WIND, 0, 10, 0}},
    {{PRIZE_ELIXIR, 0, 10, 1}},
    {{PRIZE_HI_POTION, 0, 5, 0}},
    {{PRIZE_ETHER, 0, 20, 0}},
    {{PRIZE_SPRINT_SHOES, 1, 7, 1}},
    {{PRIZE_ELIXIR, 0, 5, 1}},
    {{PRIZE_PHOENIX_DOWN, 0, 20, 0}},
    {{PRIZE_FIRE_FANG, 0, 10, 0}},
    {{PRIZE_CATS_BELL, 1, 7, 1}},
    {{PRIZE_SNEAK_ATTACK, 1, 7, 1}},
};

ChocoboPoolEntry g_ChocoboPrizeTableB[1 + CHOCOBO_B_PRIZES] = {
    {count: CHOCOBO_B_PRIZES},
    {{PRIZE_ETHER, 0, 30, 0}},
    {{PRIZE_HERO_DRINK, 0, 10, 0}},
    {{PRIZE_PHOENIX_DOWN, 0, 20, 0}},
    {{PRIZE_TURBO_ETHER, 0, 5, 1}},
    {{PRIZE_ETHER, 0, 30, 0}},
    {{PRIZE_HI_POTION, 0, 5, 0}},
    {{PRIZE_HYPER, 0, 10, 0}},
    {{PRIZE_TRANQUILIZER, 0, 10, 0}},
    {{PRIZE_HI_POTION, 0, 5, 0}},
    {{PRIZE_BOLT_PLUME, 0, 10, 1}},
    {{PRIZE_FIRE_FANG, 0, 10, 0}},
    {{PRIZE_ANTARCTIC_WIND, 0, 10, 0}},
    {{PRIZE_ELIXIR, 0, 10, 1}},
    {{PRIZE_ENEMY_AWAY, 1, 5, 1}},
    {{PRIZE_HI_POTION, 0, 5, 0}},
};

ChocoboPoolEntry g_ChocoboPrizeTableC[1 + CHOCOBO_C_PRIZES] = {
    {count: CHOCOBO_C_PRIZES},
    {{PRIZE_HI_POTION, 0, 5, 1}},
    {{PRIZE_ETHER, 0, 20, 1}},
    {{PRIZE_HYPER, 0, 10, 0}},
    {{PRIZE_TRANQUILIZER, 0, 10, 0}},
#if CHOCOBO_C_PRIZES == 10
    {{PRIZE_PHOENIX_DOWN, 0, 20, 0}},
#else
    {{PRIZE_PHOENIX_DOWN, 0, 20, 1}},
#endif
    {{PRIZE_BOLT_PLUME, 0, 5, 1}},
    {{PRIZE_FIRE_FANG, 0, 5, 0}},
    {{PRIZE_ANTARCTIC_WIND, 0, 5, 0}},
#if CHOCOBO_C_PRIZES == 10
    {{PRIZE_POTION, 0, 5, 1}},
#endif
    {{PRIZE_PHOENIX_DOWN, 0, 20, 1}},
};
