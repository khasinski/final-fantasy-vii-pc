//! PSYQ=3.6 CC1=2.7.2
//! JP: PSYQ=3.3 CC1=2.7.2
// The start of a battle. The first Japanese release has the code of the demo and a check of the inventory.
#ifdef RETAIL_JP
#define VALIDATE_INVENTORY_ON_BATTLE_START
#else
#define KERNEL_BATTLE_FONT_OFFSETS
#define RUBY_WEAPON_FORMATION
#endif
#include "../../PREVIEWS/overlays/batini/batini.c"
