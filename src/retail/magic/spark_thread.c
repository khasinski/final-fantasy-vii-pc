//! PSYQ=3.3 CC1=2.6.3

#include "spark.h"
#include "effect_prims.h"

// A thin triangle from the caster, bright at that end. The other end gets wide and thin again, while it wanders around
// the line to it.
void MagicDrawThread(void) {
    MagicSparkEffect* effect = CURRENT_EFFECT;
    SVECTOR end;
    VECTOR axis;
    MATRIX matrix;
    s32 p;
    s32 flag;
    POLY_G3* prim;
    s32 otz;
    s32 value;

    end = effect->pos;
    value = effect->size;
    end.vx += (value * effect->velocity.vx) >> 12;
    end.vy += (value * effect->velocity.vy) >> 12;
    end.vz += (value * effect->velocity.vz) >> 12;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    prim = g_MagicPrimBuffer;
    otz = RotAverage3(&g_MagicCasterPos, &end, &effect->pos, (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, &p,
                      &flag);
    if (otz > 0) {
        PRIM_WORD(prim->r0) = 0xA0A0A0;
        PRIM_WORD(prim->r1) = 0x040404;
        PRIM_WORD(prim->r2) = 0x040404;
        setlen(prim, 6);
        setcode(prim, PRIM_POLY_G3 | PRIM_TRANS);
        addPrim(&g_CurrentDb->ot[otz >> 2], prim);
        prim++;
    }
    g_MagicPrimBuffer = prim;
    if (effect->frame >= effect->step) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->frame < effect->step >> 1) {
            effect->size += effect->growth;
        } else {
            effect->size -= effect->growth;
        }
        axis.vx = effect->pos.vx - g_MagicCasterPos.vx;
        axis.vy = effect->pos.vy - g_MagicCasterPos.vy;
        axis.vz = effect->pos.vz - g_MagicCasterPos.vz;
        VectorNormal(&axis, &axis);
        value = effect->pos.pad;
        effect->pos.vx += (value * effect->velocity.vx) >> 12;
        effect->pos.vy += (value * effect->velocity.vy) >> 12;
        effect->pos.vz += (value * effect->velocity.vz) >> 12;
        MagicRotateAboutAxis(rand() % 50 + 24, &matrix, &axis);
        ApplyMatrixSV(&matrix, &effect->velocity, &effect->velocity);
        effect->frame++;
    }
}
