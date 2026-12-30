//! PSYQ=3.3 CC1=2.6.3
#include "spark_beam.h"

#ifndef SPARK_BRIGHTNESS
#define SPARK_BRIGHTNESS 16
#define SPARK_LAST_FRAME 40 // the first without new grains
#endif

// The grains circle the axis of the cone while they move along it.
void MagicDrawSparks(MagicBeamEffect* effect) {
    SVECTOR rotation;
    SVECTOR pos;
    MATRIX matrix;
    s32 flag;
    s32 p;
    TILE_1* tile;
    s32 otz;
    s16 level;
    s16 i;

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
            SetRotMatrix(&g_BattleWorldView.m);
            SetTransMatrix(&g_BattleWorldView.m);
            tile = g_MagicPrimBuffer;
            SetTile1(tile);
            tile->code = PRIM_TILE_1 | PRIM_TRANS;
            otz = RotTransPers(&pos, (s32*)&tile->x0, &p, &flag);
            level = g_MagicSparks[i].frame >= SPARK_FRAMES - SPARK_FADE_FRAMES ? SPARK_FRAMES - g_MagicSparks[i].frame
                                                                               : SPARK_FADE_FRAMES;
            setRGB0(tile, level * SPARK_BRIGHTNESS, level * SPARK_BRIGHTNESS, 0);
            AddPrim(&g_CurrentDb->ot[otz >> 2], tile);
            g_MagicPrimBuffer = tile + 1;
        }
    }
}

// Eight new grains in each frame from the second to the one before SPARK_LAST_FRAME; ends when the last one is gone.
void MagicUpdateSparks(void) {
    MagicBeamEffect* effect = CURRENT_EFFECT;
    MagicSpark* spark;
    s16 count;
    s16 i;

    MagicDrawSparks(effect);
    if (g_BattlePaused) {
        return;
    }
    effect->growth += 8;
    if (effect->frame >= 1 && effect->frame < SPARK_LAST_FRAME) {
        for (i = 0; i < 8; i++) {
            spark = MagicAddSpark();
            if (spark != NULL) {
                spark->radius = rand() % 512;
                spark->angle = rand() & 0xFFF;
            }
        }
    }
    i = 0;
    count = 0;
    for (; i < SPARK_COUNT; i++) {
        if (g_MagicSparks[i].active) {
            g_MagicSparks[i].angle -= 128;
            count++;
            if (++g_MagicSparks[i].frame == SPARK_FRAMES) {
                g_MagicSparks[i].active = 0;
            }
        }
    }
    if (++effect->frame > SPARK_LAST_FRAME && count == 0) {
        effect->startFrame = EFFECT_DONE;
    }
}
