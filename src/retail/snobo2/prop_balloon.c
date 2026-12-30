//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "sections.h"
#include "../snobo/tmd.h"

void SnowPropBalloonCollect(SnowProp* prop);

SnowPropInit g_SnowBalloonInit =
    SNOW_PROP(SNOW_MODEL_BALLOON, 0, 0, SNOW_DRAW_FT3, 0x88, 0xC0, 0, SNOW_HITS_TOUCH_ONLY, SnowPropBalloonCollect);

// A time trial has only the balloons that speed the rider up.
void SnowSpawnBalloon(s16 section, SnowKindSpot* spot) {
    if (spot->kind == SNOW_BALLOON_SPEED_UP || !g_SnowTimeTrial) {
        g_SnowBalloonInit.param[0] = spot->kind;
        g_SnowBalloonInit.drawFlags = (u16)getClut(0, spot->kind + SNOW_BALLOON_CLUT_Y) | SNOW_SEMI_TRANS;
        SnowPlaceInit(&g_SnowBalloonInit, section, &spot->spot);
        g_SnowBalloonInit.pos.vy -= SNOW_UNITS(192);
        SnowSpawnPropAs(section, &g_SnowBalloonInit, SNOW_PROP_ACTIVE);
    }
}

#include "../snobo/prop_balloon.c"
