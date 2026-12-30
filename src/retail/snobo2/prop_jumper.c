//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "sections.h"
#include "../snobo/tmd.h"

void SnowPropHitCheck(SnowProp* prop);

SnowPropInit g_SnowLooseInit = SNOW_PROP(0, 0, 0, SNOW_DRAW_G3, 0x60, 0x100, 0xC0,
                                         SNOW_HITS(0, 0, SNOW_EFFECT_FALL, SNOW_EFFECT_FALL), SnowPropHitCheck);

void SnowSpawnLoose(s16 section, SnowKindSpot* spot) {
    if (!g_SnowTimeTrial) {
        SnowPlaceInit(&g_SnowLooseInit, section, &spot->spot);
        g_SnowLooseInit.pos.pad = g_SnowLooseInit.pos.vy;
        g_SnowLooseInit.model = spot->kind + SNOW_MODEL_FIGURE;
        SnowSpawnPropAs(section, &g_SnowLooseInit, SNOW_PROP_ACTIVE);
    }
}

#include "../snobo/prop_jumper.c"
