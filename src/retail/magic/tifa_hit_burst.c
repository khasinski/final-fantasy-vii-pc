//! PSYQ=3.3 CC1=2.6.3
#include "tifa_attack.h"
#include "effect_prims.h"

// Discs that fly from a hit in all directions and become smaller.
void MagicDrawHitSparks(void) {
    TifaDrawCtx* ctx = TIFA_CTX;
    TifaSparkEffect* effect = &CURRENT_EFFECT->sparks;
    s32 i;
    s32 j;
    s32 size;
    s32 value;
    s32 depth;

    ctx->u.disc.center = 0x523020;
    ctx->u.disc.edge = 0x100402;
    for (i = 0; i < SPARK_COUNT; i++) {
        if (g_MagicSparks[i].active) {
            depth =
                BattleSetBillboardMatrix(&g_MagicSparks[i].pos, g_MagicSparks[i].size, -(g_MagicSparks[i].size >> 3))
                    ->t[2];
            value = g_MagicSparks[i].red + ctx->u.disc.center;
            if (depth > 0) {
                MagicDrawDiscFan(ctx, SPARK_POINTS, value, ctx->u.disc.edge);
            }
            if (!g_BattlePaused) {
                g_MagicSparks[i].pos.vx += g_MagicSparks[i].velocity.vx;
                g_MagicSparks[i].pos.vy += g_MagicSparks[i].velocity.vy;
                g_MagicSparks[i].pos.vz += g_MagicSparks[i].velocity.vz;
                g_MagicSparks[i].size -= (g_MagicSparks[i].frame << 1);
                if (g_MagicSparks[i].frame >= effect->sparkDuration) {
                    g_MagicSparks[i].active = 0;
                }
                g_MagicSparks[i].frame++;
            }
        }
    }
    if (!g_BattlePaused) {
        if (effect->frame >= effect->duration) {
            effect->startFrame = EFFECT_DONE;
        }
        if (effect->frame < effect->spawnFrames) {
            size = effect->size * 16;
            for (i = 0; i < effect->spawnCount; i++) {
                for (j = 0; j < SPARK_COUNT; j++) {
                    if (!g_MagicSparks[j].active) {
                        break;
                    }
                }
                if (j >= SPARK_COUNT) {
                    break;
                }
                g_MagicSparks[j].active = 1;
                g_MagicSparks[j].frame = 0;
                g_MagicSparks[j].pos = effect->pos;
                ctx->direction.vx = rand() % 4096 - 2048;
                ctx->direction.vy = rand() % 4096 - 2048;
                ctx->direction.vz = rand() % 4096 - 2048;
                VectorNormal(&ctx->direction, &ctx->direction);
                value = effect->speed + rand() % (effect->speed >> 1);
                g_MagicSparks[j].velocity.vx = (value * ctx->direction.vx) >> 12;
                g_MagicSparks[j].velocity.vy = (value * ctx->direction.vy) >> 12;
                g_MagicSparks[j].velocity.vz = (value * ctx->direction.vz) >> 12;
                g_MagicSparks[j].red = rand() % 48;
                value = rand() % 2048 + 2560;
                g_MagicSparks[j].size = (size * value) >> 12;
            }
        }
        effect->frame++;
    }
}

// A ray of light from g_MagicBurstPos, a triangle that widens outwards. It turns about the long side from there to the
// tip; with `follow` that side sways as well.
void MagicDrawHitRay(void) {
    SVECTOR tip;
    SVECTOR corner;
    VECTOR axis;
    MATRIX matrix;
    s32 p;
    s32 flag;
    TifaRayEffect* effect = &CURRENT_EFFECT->ray;
    POLY_G3* prim;
    s32 otz;
    s32 length; // also the width and the sway: the original has all three in one variable

    length = effect->length;
    tip.vx = g_MagicBurstPos.vx + ((length * effect->direction.vx) >> 12);
    tip.vy = g_MagicBurstPos.vy + ((length * effect->direction.vy) >> 12);
    tip.vz = g_MagicBurstPos.vz + ((length * effect->direction.vz) >> 12);
    length = effect->width;
    corner.vx = tip.vx + ((length * effect->side.vx) >> 12);
    corner.vy = tip.vy + ((length * effect->side.vy) >> 12);
    corner.vz = tip.vz + ((length * effect->side.vz) >> 12);
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    prim = g_MagicPrimBuffer;
    otz = RotAverage3(&g_MagicBurstPos, &tip, &corner, (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, &p, &flag);
    if (otz > 0) {
        PRIM_WORD(prim->r0) = 0xA08080;
        PRIM_WORD(prim->r2) = PRIM_WORD(prim->r1) = 0x40404;
        setlen(prim, 6);
        setcode(prim, PRIM_POLY_G3 | PRIM_TRANS);
        addPrim(&g_CurrentDb->ot[otz >> 2], prim);
        prim++;
    }
    g_MagicPrimBuffer = prim;
    if (effect->frame >= effect->duration) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->frame < effect->duration >> 1) {
            effect->width += effect->widthStep;
        } else {
            effect->width -= effect->widthStep;
        }
        effect->length += effect->lengthStep;
        axis.vx = effect->direction.vx;
        axis.vy = effect->direction.vy;
        axis.vz = effect->direction.vz;
        MagicRotateAboutAxis(rand() % 60 + 30, &matrix, &axis);
        ApplyMatrixSV(&matrix, &effect->side, &effect->side);
        if (effect->follow) {
            length = effect->direction.pad;
            tip.vx += (length * effect->side.vx) >> 12;
            tip.vy += (length * effect->side.vy) >> 12;
            tip.vz += (length * effect->side.vz) >> 12;
            tip.vx -= g_MagicBurstPos.vx;
            tip.vy -= g_MagicBurstPos.vy;
            tip.vz -= g_MagicBurstPos.vz;
            VectorNormalSS(&tip, &effect->direction);
        }
        effect->frame++;
    }
}
