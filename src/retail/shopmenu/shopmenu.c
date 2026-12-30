//! PSYQ=3.3 CC1=2.7.2
#include "../menu_layout.h"

#ifdef RETAIL_JP_INT
#include "../../PREVIEWS/overlays/shopmenu/shopmenu.c"
#elif defined(MENU_LOCALIZED)
#if defined(RETAIL_PAL_DE) || defined(RETAIL_PAL_ES)
#define SHOP_TITLE_SIZE 40
#else
#define SHOP_TITLE_SIZE 20
#endif
#if defined(RETAIL_PAL_DE) || defined(RETAIL_PAL_FR) || defined(RETAIL_PAL_ES)
#define SHOP_VERTICAL
#endif
#define SHOP_ITEM_NAME_X 44
#define SHOP_ITEM_COUNT_X 146
#define SHOP_ITEM_COLON_X 145
#define SHOP_ITEM_ICON_X 26
#define SHOP_SELL_STEP 40

#if defined(RETAIL_PAL_DE)
#define SHOP_LABEL_SIZE 32
#define SHOP_BALANCE_OFFSET 22
#define SHOP_OWNED_X 35
#define SHOP_OWNED_DIGITS 5
#define SHOP_EQUIPPED_X 103
#elif defined(RETAIL_PAL_FR)
#define SHOP_LABEL_SIZE 24
#define SHOP_BALANCE_OFFSET 38
#define SHOP_OWNED_X 45
#define SHOP_OWNED_DIGITS 10
#define SHOP_EQUIPPED_X 133
#elif defined(RETAIL_PAL_ES)
#define SHOP_LABEL_SIZE 30
#define SHOP_BALANCE_OFFSET 38
#define SHOP_OWNED_X 53
#define SHOP_OWNED_DIGITS 8
#define SHOP_EQUIPPED_X 113
#else
#define SHOP_LABEL_SIZE 20
#define SHOP_BALANCE_OFFSET 38
#define SHOP_OWNED_X 35
#define SHOP_OWNED_DIGITS 8
#define SHOP_EQUIPPED_X 113
#endif
#ifdef RETAIL_PAL_FR
#define SHOP_MESSAGE_COUNT 36
#else
#define SHOP_MESSAGE_COUNT 10
#endif
#if defined(RETAIL_PAL_ES)
#define SHOP_EQUIP_SIZE 20
#else
#define SHOP_EQUIP_SIZE 22
#endif
#include "../../PREVIEWS/overlays/shopmenu/shopmenu.c"
#endif
