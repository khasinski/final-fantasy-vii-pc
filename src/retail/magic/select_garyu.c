//! PSYQ=3.3 CC1=2.6.3

#include "garyu.h"

// Never called: MagicStart registers MagicSelectTornadoPage (garyu_start.c) instead.
void MagicSelectPage(void) {
#ifdef RETAIL_JP
    g_MagicPrimBuffer = !g_DbIndex ? g_MagicPages : g_MagicPages + PAGE_SIZE;
#else
    g_MagicPrimBuffer = g_DbIndex ? g_MagicPages + PAGE_SIZE : g_MagicPages;
#endif
    if (g_BattleEffectCount < 2) {
        *g_MagicPageTask = EFFECT_DONE;
    }
}
