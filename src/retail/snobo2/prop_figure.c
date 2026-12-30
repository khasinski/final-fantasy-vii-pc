//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "sections.h"
#include "../snobo/tmd.h"

SnowPropInit g_SnowFigureInit = SNOW_PROP(0, 0, 1, SNOW_DRAW_G3, 0x98, 0x200, 0x1C0,
                                          SNOW_HITS(0, 0, SNOW_STATE_CRASH_BACK, SNOW_STATE_CRASH), SnowPropFigureIdle);

void SnowSpawnFigure(s16 section, SnowKindSpot* spot) {
    if (!g_SnowTimeTrial) {
        g_SnowFigureInit.param[0] = spot->kind;
        g_SnowFigureInit.model = spot->kind + SNOW_MODEL_FIGURE;
        SnowPlaceInit(&g_SnowFigureInit, section, &spot->spot);
        SnowSpawnPropAs(section, &g_SnowFigureInit, SNOW_PROP_ACTIVE);
    }
}

#include "../snobo/prop_figure.c"
