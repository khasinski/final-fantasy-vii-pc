//! PSYQ=3.3 CC1=2.6.3
#include "sldfang.h"

SpriteRenderDesc g_MagicDust;
extern SpriteRenderDesc g_MagicSparkSprite;

// Dust that lies flat and stretches forward, away from the attacker.
void MagicDrawDust(void) {
    SVECTOR angles;
    MATRIX matrix;
    MATRIX turn;
    VECTOR scale;
    s32 size;
    VECTOR offset; // unused, like `axis`: left over, MagicDrawVolley in shuriken.c turns its model with them
    VECTOR axis;
    MagicFangEffect* effect = CURRENT_EFFECT;

    g_MagicDust.frameIndex = effect->frame;
    angles.vx = 0x400;
    angles.vy = 0;
    angles.vz = 0;
    RotMatrix(&angles, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    angles.vx = 0;
    angles.vy = g_BattleModels[g_MagicCaster].rootRot.vy;
    angles.vz = 0;
    RotMatrix(&angles, &turn);
    MulMatrix2(&turn, &matrix);
    size = effect->size;
    scale.vx = scale.vz = size;
    scale.vy = size * 2;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicDust, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 7) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vx -= effect->velocity.vx >> 4;
        effect->velocity.vz -= effect->velocity.vz >> 4;
        effect->frame++;
    }
}

// Each task moves its own run of the ring of sparks. Original bug: the index stands still during a pause, so only the
// first spark of the run is drawn then.
void MagicDrawSparks(void) {
    MagicFangEffect* effect = CURRENT_EFFECT;
    s32 index;
    s32 i;
    // Not used: BattleSetBillboardMatrix does the work for which other effects keep these three.
    SVECTOR unusedRotation;
    MATRIX unusedMatrix;
    VECTOR unusedScale; // see above

    g_MagicSparkSprite.frameIndex = effect->frame / 4;
    index = effect->size;
    for (i = 0; i < effect->velocity.vx; i++) {
        BattleSetBillboardMatrix(&g_MagicSparks[index].pos, g_MagicSparks[index].size,
                                 -(g_MagicSparks[index].size >> 3));
        g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSparkSprite, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
        if (!g_BattlePaused) {
            g_MagicSparks[index].pos.vx += g_MagicSparks[index].velocity.vx;
            g_MagicSparks[index].pos.vy += g_MagicSparks[index].velocity.vy;
            g_MagicSparks[index].pos.vz += g_MagicSparks[index].velocity.vz;
            g_MagicSparks[index].velocity.vx -= g_MagicSparks[index].velocity.vx >> 4;
            g_MagicSparks[index].velocity.vy -= g_MagicSparks[index].velocity.vy >> 4;
            g_MagicSparks[index].velocity.vz -= g_MagicSparks[index].velocity.vz >> 4;
            index++;
            if (index >= SPARKS) {
                index = 0;
            }
        }
    }
    if (effect->frame >= 11) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// The same sparks as single dots, with the same bug; a hidden spark holds the index, too. No part of the effect starts
// it.
void MagicDrawDots(void) {
    s32 depthCue;
    s32 flag;
    MagicFangEffect* effect = CURRENT_EFFECT;
    TILE_1* prim;
    s32 index;
    s32 otz;
    s32 i;

    prim = g_MagicPrimBuffer;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    index = effect->size;
    for (i = 0; i < 18; i++) {
        if (!g_MagicSparks[index].hidden) {
            otz = RotTransPers(&g_MagicSparks[index].pos, (s32*)&prim->x0, &depthCue, &flag);
            if (flag & GTE_CLIP_FLAGS) {
                g_MagicSparks[index].hidden = 1;
            } else {
                PRIM_WORD(prim->r0) = 0x686868;
                setTile1(prim);
                setSemiTrans(prim, 1);
                addPrim(&g_CurrentDb->ot[otz >> 2], prim);
                prim++;
                if (!g_BattlePaused) {
                    g_MagicSparks[index].pos.vx += g_MagicSparks[index].velocity.vx;
                    g_MagicSparks[index].pos.vy += g_MagicSparks[index].velocity.vy;
                    g_MagicSparks[index].pos.vz += g_MagicSparks[index].velocity.vz;
                    index++;
                    if (index >= SPARKS) {
                        index = 0;
                    }
                }
            }
        }
    }
    g_MagicPrimBuffer = prim;
    if (effect->frame >= 5) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}
