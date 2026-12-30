//! PSYQ=3.3 CC1=2.6.3
#include "tifa.h"

// Gives the page of primitives of this picture; ends as the last effect.
void MagicSelectPage(void) {
    g_MagicPrimBuffer =
        (g_DbIndex == 0) ? (g_MagicPrimBase + PRIM_PAGES) : (g_MagicPrimBase + PRIM_PAGES + PRIM_PAGE_SIZE);
    if (g_BattleEffectCount < 2) {
        *g_MagicPageTask = EFFECT_DONE;
    }
}
