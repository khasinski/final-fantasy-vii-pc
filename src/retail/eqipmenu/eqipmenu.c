//! PSYQ=3.3 CC1=2.7.2
#include "../menu_layout.h"

#ifdef MENU_LOCALIZED
#if defined(RETAIL_PAL_ES)
#define EQUIP_LABEL_SIZE 26
#define ARRANGE_WIDTH 100
#define EQUIP_OWN_POLYS
#elif defined(RETAIL_PAL_DE)
#define EQUIP_LABEL_SIZE 22
#define ARRANGE_WIDTH 108
#define EQUIP_OWN_POLYS
#elif defined(RETAIL_PAL_FR)
#define EQUIP_LABEL_SIZE 20
#define ARRANGE_WIDTH 84
#define EQUIP_OWN_POLYS
#else
#define EQUIP_LABEL_SIZE 12
#define ARRANGE_WIDTH 76
#endif
#define EQUIP_SLOT_LABEL g_EquipText[EQUIP_TEXT_SLOT_LABEL]
#define EQUIP_GROWTH_LABEL g_EquipText[EQUIP_TEXT_GROWTH_LABEL]
#define EQUIP_ACCESSORY_X 182
// The localized kernel uses two command text entries to label the cast counts.
#define COMMAND_TEXT_ALL 14
#define COMMAND_TEXT_QUADRA 15
#define SPELL_NAME_SHIFT (-3)
#define SPELL_ALL_SHIFT 5
#if defined(RETAIL_PAL_ES)
#define MATERIA_ACTION_X 158
#else
#define MATERIA_ACTION_X 162
#endif
#elif defined(RETAIL_JP_INT)
#define ARRANGE_WIDTH 64
#endif

#ifndef RETAIL_JP // the first release has the menu of the demo
#define MENU_EXCHANGE
#endif
#include "../../PREVIEWS/overlays/eqipmenu/eqipmenu.c"
