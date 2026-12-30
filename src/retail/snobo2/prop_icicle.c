//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "sections.h"
#include "../snobo/tmd.h"

SnowPropInit g_SnowIcicleInit = SNOW_PROP(0, 0, 0, SNOW_DRAW_G3_SEMI_TRANS, 0, 0, 0,
                                          SNOW_HITS(0, 0, SNOW_STATE_CRASH_BACK, SNOW_STATE_CRASH_BACK), NULL);

void SnowSpawnIcicle(s16 section, SnowIcicleSpot* spot) {
    if (!g_SnowTimeTrial) {
        g_SnowIcicleInit.update = spot->fixed ? NULL : SnowPropIcicleWait;
        SnowPlaceInit(&g_SnowIcicleInit, section, &spot->spot);
        g_SnowIcicleInit.param[0] = spot->large;
        g_SnowIcicleInit.model = spot->large ? SNOW_MODEL_ICE_ORB : SNOW_MODEL_ICICLE;
        g_SnowIcicleInit.pos.pad = g_SnowIcicleInit.pos.vy;
        g_SnowIcicleInit.pos.vy -= SNOW_UNITS(spot->height);
        SnowSpawnPropAs(section, &g_SnowIcicleInit, SNOW_PROP_ACTIVE);
    }
}

#include "../snobo/prop_wait.c"
#include "../snobo/prop_icicle.c"
