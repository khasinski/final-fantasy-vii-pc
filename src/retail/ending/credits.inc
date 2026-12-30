s16 g_EndingCreditsScript[] = {
#if defined(RETAIL_JP_INT)
#include "credits/jp_int.inc"
#elif defined(RETAIL_USA)
#include "credits/usa.inc"
#elif defined(RETAIL_PAL)
#include "credits/pal.inc"
#else // PAL_DE, PAL_FR, PAL_ES
#include "credits/pal_de.inc"
#endif
};
