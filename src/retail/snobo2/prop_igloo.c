//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "sections.h"
#include "../snobo/tmd.h"

SnowPropInit g_SnowIglooInit = SNOW_PROP(SNOW_MODEL_IGLOO, 0, 0, SNOW_DRAW_G3, 0x100, 0x80, 0x60,
                                         SNOW_HITS(0, 0, SNOW_EFFECT_STOP, SNOW_STATE_CRASH), SnowPropIgloo);

void SnowSpawnIgloo(s16 section, SnowKindSpot* spot) {
    g_SnowIglooInit.param[0] = spot->kind;
    if (!g_SnowTimeTrial) {
        SnowPlaceInit(&g_SnowIglooInit, section, &spot->spot);
        SnowSpawnPropAs(section, &g_SnowIglooInit, SNOW_PROP_ACTIVE);
    }
}

#include "../snobo/prop_igloo.c"
