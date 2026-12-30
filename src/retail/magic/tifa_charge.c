//! PSYQ=3.3 CC1=2.6.3
#include "tifa_attack.h"

#define ORB_START 12
#define ORB_GROWN 18
#define ORB_SHRINK 68
#define ORB_FADE 84
#define ORB_END 88

// The ball of light around the charging fist: it swells, pulses and shrinks.
void MagicTifaChargeOrb(void) {
    TifaChargeOrbEffect* effect = &CURRENT_EFFECT->orb;
    s32 p;
    u32 base0;
    u32 out0;
    u32 base1;
    u32 out1;

    if (effect->frame < ORB_START) {
        if (!g_BattlePaused) {
            effect->frame++;
        }
        return;
    }

    if (effect->frame < ORB_FADE) {
        p = 0;
    } else {
        p = (effect->frame - ORB_FADE) << 10;
    }

    base0 = 0x00108888;
    base1 = 0x00000404;
    SetFarColor(0, 0, 0);
    DpqColor((CVECTOR*)&base0, p, (CVECTOR*)&out0);
    DpqColor((CVECTOR*)&base1, p, (CVECTOR*)&out1);

    BattleSetBillboardMatrix(&g_MagicTifaChargePos, effect->scale, -(effect->scale >> 4));
    MagicDrawDiscFan(TIFA_CTX, CIRCLE_POINTS, out0, out1);

    if (effect->frame >= ORB_END) {
        effect->startFrame = EFFECT_DONE;
    }

    if (!g_BattlePaused) {
        if (effect->frame < ORB_GROWN) {
            effect->scale += effect->step;
        } else if (effect->frame < ORB_SHRINK) {
            effect->scale += (rsin(effect->angle) * 240) >> 12;
            effect->angle += 380;
        } else {
            effect->scale -= effect->scale >> 3;
            if (effect->scale < 0) {
                effect->scale = 0;
            }
        }
        effect->frame++;
    }
}

// A streak that flies into the charging fist and shrinks on the way.
void MagicDrawChargeLine(void) {
    VECTOR dir;
    SVECTOR tail;
    TifaChargeLineEffect* effect = &CURRENT_EFFECT->line;
    s32 dist;
    LINE_G2* prim;
    s32 depthCue;
    s32 flag;
    s32 depth;
    s32 color;

    dir.vx = g_MagicTifaChargePos.vx - effect->pos.vx;
    dir.vy = g_MagicTifaChargePos.vy - effect->pos.vy;
    dir.vz = g_MagicTifaChargePos.vz - effect->pos.vz;
    dist = SquareRoot0(VectorNormal(&dir, &dir));
    tail.vx = effect->pos.vx + ((-effect->len * dir.vx) >> 12);
    tail.vy = effect->pos.vy + ((-effect->len * dir.vy) >> 12);
    tail.vz = effect->pos.vz + ((-effect->len * dir.vz) >> 12);
    color = ((effect->green + 0x38) << 8) | 0x200020;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    prim = g_MagicPrimBuffer;
    depth = RotTransPers(&effect->pos, (s32*)&prim->x0, &depthCue, &flag);
    RotTransPers(&tail, (s32*)&prim->x1, &depthCue, &flag);
    PRIM_WORD(prim->r1) = color;
    PRIM_WORD(prim->r0) = color;
    setLineG2(prim);
    setSemiTrans(prim, 1);
    addPrim(&g_CurrentDb->ot[depth >> 2], prim);
    prim++;
    g_MagicPrimBuffer = prim;

    effect->prevDist = effect->lastDist;
    effect->lastDist = dist;
    if (dist < 60 || effect->prevDist < effect->lastDist || effect->len < 0) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->pos.vx += (effect->speed * dir.vx) >> 12;
        effect->pos.vy += (effect->speed * dir.vy) >> 12;
        effect->pos.vz += (effect->speed * dir.vz) >> 12;
        effect->len -= effect->lenStep;
        effect->lenStep += effect->lenStep >> 3;
        effect->green++;
        effect->frame++;
    }
}
