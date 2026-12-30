//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "props.h"
#include "tmd.h"

SnowPropInit g_SnowThrown = SNOW_PROP(SNOW_MODEL_WALKER_EYES_OPEN, SNOW_MODEL_LEGS_JUMP, 0, SNOW_DRAW_G3, 0, 0, 0,
                                      SNOW_HITS(0, 0, 0, 0), SnowPropFlyApart);

void SnowSpawnThrown(s16 section, s32 angle, VECTOR* pos, VECTOR* velocity) {
    SnowProp* prop;

    g_SnowThrown.rot.vy = angle;
    g_SnowThrown.pos.vx = pos->vx;
    g_SnowThrown.pos.vy = pos->vy;
    g_SnowThrown.pos.vz = pos->vz;
    prop = SnowSpawnProp(section, &g_SnowThrown);
    prop->velocity.vx = velocity->vx;
    prop->velocity.vy = velocity->vy - 0x1000;
    prop->velocity.vz = velocity->vz;
}
