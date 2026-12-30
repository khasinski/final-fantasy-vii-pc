//! PSYQ=3.3 CC1=2.6.3
#include "pink.h"

extern SpriteRenderDesc g_MagicSpark;

// Sparks circle the axis of the beam while they move along it.
void MagicDrawSparks(MagicBeamEffect* effect) {
    SVECTOR rotation;
    SVECTOR pos;
    MATRIX matrix;
    s32 flag;
    s16 i;
    s16 level;

    rotation.vx = rotation.vz = 0;
    rotation.vy = effect->angle;
    RotMatrixYXZ(&rotation, &matrix);
    matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
    for (i = 0; i < SPARK_COUNT; i++) {
        if (g_MagicSparks[i].active != 0) {
            pos.vx = rcos(g_MagicSparks[i].angle) * g_MagicSparks[i].radius * g_MagicSparks[i].frame / FLIGHT_FRAMES *
                         (effect->growth + 0x100) >>
                     20;
            pos.vy = rsin(g_MagicSparks[i].angle) * g_MagicSparks[i].radius * g_MagicSparks[i].frame / FLIGHT_FRAMES *
                         (effect->growth + 0x100) >>
                     20;
            pos.vz = 0;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&pos, &pos, &flag);
            pos.vx += effect->pos.vx + effect->velocity.vx * g_MagicSparks[i].frame;
            pos.vy += effect->pos.vy + effect->velocity.vy * g_MagicSparks[i].frame;
            pos.vz += effect->pos.vz + effect->velocity.vz * g_MagicSparks[i].frame;
            level = g_MagicSparks[i].frame >= SPARK_FRAMES - SPARK_FADE_FRAMES ? SPARK_FRAMES - g_MagicSparks[i].frame
                                                                               : SPARK_FADE_FRAMES;
            BattleSetBillboardMatrix(&pos, (s16)(g_MagicSparks[i].frame * 0x40 + 0x800), 0);
            g_MagicSpark.color.r = g_MagicSpark.color.g = g_MagicSpark.color.b = level << 4;
            g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSpark, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
        }
    }
}
