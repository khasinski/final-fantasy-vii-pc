#ifndef RETAIL_MAGIC_RAKUSEKI_H
#define RETAIL_MAGIC_RAKUSEKI_H

#include "effect.h"

// A boulder drops on the target, breaks in two and in two again.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    s16 kind; // of a pebble: its picture; of a half or a quarter: its model
    s16 angle;
    s16 spin;
    s16 target; // of MagicUpdateFall
    s16 pad1C[2];
} HOST_SLOT MagicRockEffect;

extern MagicRockEffect g_BattleEffectSlots[];
extern s32 g_RakusekiBoulderModel[];

MATRIX* MagicSetView(SVECTOR* pos, SVECTOR* rotation, s16 scale);
void MagicDrawPiece(void);
void MagicSpawnPebbles(MagicRockEffect* rock, s16 speed);

#define SET_MODEL_TRANSFORM(scale)                                                                                     \
    RotMatrixYXZ(&rotation, &matrix);                                                                                  \
    ScaleMatrix(&matrix, &scale);                                                                                      \
    matrix.t[0] = effect->pos.vx;                                                                                      \
    matrix.t[1] = effect->pos.vy;                                                                                      \
    matrix.t[2] = effect->pos.vz;                                                                                      \
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);                                                                \
    SetRotMatrix(&matrix);                                                                                             \
    SetTransMatrix(&matrix);

#endif
