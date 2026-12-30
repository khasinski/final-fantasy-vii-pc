#ifndef BATTLE_WINDOW_LAYOUT_H
#define BATTLE_WINDOW_LAYOUT_H

#include "battle_text.h"

#if defined(RETAIL_JP) || defined(RETAIL_JP_INT)
#define BATTLE_WINDOW_JP
#else
#define BATTLE_WINDOW_LOCALIZED
#endif
#ifndef RETAIL_JP
#define BATTLE_LONG_STATUS_NAMES
#endif

#if defined(RETAIL_PAL_DE) || defined(RETAIL_PAL_ES) || defined(RETAIL_PAL_ES_REV1)
#define COIN_LABEL_X 16
#else
#define COIN_LABEL_X 32
#endif

#ifdef RETAIL_PAL_DE
#define COIN_VALUE_X 92
#define COIN_BACKGROUND_WIDTH 178
#else
#define COIN_VALUE_X 82
#define COIN_BACKGROUND_WIDTH 158
#endif

// The columns of the window with the condition of the party
#ifdef BATTLE_WINDOW_LOCALIZED
#define TARGET_STATUS_X 123
#define TARGET_CONDITION_X 102
#define TARGET_CONDITION_TITLE_X 98
#endif

#endif
