//! PSYQ=3.3 CC1=2.6.3

#include "effect_data.h"
#include "braver.h"
#include "effect_prims.h"

// Braver: the blade flashes, leaves a trail on its way down, and hits one target.
#define FLASH_FRAME 10
#define TRAIL_FRAME 17
#define HIT_FRAME 26
#define TRAIL_LENGTH 16
#define TRAIL_LIFETIME 20

typedef struct {
    s16 startFrame;
    s16 frame; // the sprites count in 1/256 frames
    s16 target;
    s16 caster;
    SVECTOR pos;
    s16 depthBias;
    s16 pad12[7];
} HOST_SLOT MagicBraverEffect;

extern MagicBraverEffect g_BattleEffectSlots[];
MagicBladeEdge g_MagicTrail[TRAIL_LENGTH];

// A flash on the raised blade.
void MagicDrawFlash(void) {
    s32 flag;
    MagicBraverEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame >> 8;

    g_MagicFlash.frameIndex = frame;
    if ((u16)frame >= g_MagicFlashFrames) {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    SetRotMatrix(&g_BattleWeaponModels[effect->caster].bones[0].m);
    SetTransMatrix(&g_BattleWeaponModels[effect->caster].bones[0].m);
    RotTrans(&g_MagicFlashOffset, (VECTOR*)g_MagicFlashMatrix.t, &flag);
    SetRotMatrix(&g_MagicFlashMatrix);
    SetTransMatrix(&g_MagicFlashMatrix);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicFlash, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame += 0x100;
    }
}

// The trail of the blade: a quad between this frame's edge and the last one's.
void MagicDrawTrail(void) {
    MATRIX matrix;
    VECTOR tip;
    s32 flag;
    s32 p;
    MagicBraverEffect* effect = CURRENT_EFFECT;
    POLY_FT4* prim;
    s32 cur;
    s32 prev;
    s32 otz;

    BattleComputeRelativeMatrix(&g_BattleWorldView.m, &g_BattleWeaponModels[effect->caster].bones[0].m, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    g_MagicTrail[g_MagicTrailIndex].hilt.vx = matrix.t[0];
    g_MagicTrail[g_MagicTrailIndex].hilt.vy = matrix.t[1];
    g_MagicTrail[g_MagicTrailIndex].hilt.vz = matrix.t[2];
    RotTrans(&g_MagicTipOffset, &tip, &flag);
    g_MagicTrail[g_MagicTrailIndex].tip.vx = tip.vx;
    g_MagicTrail[g_MagicTrailIndex].tip.vy = tip.vy;
    g_MagicTrail[g_MagicTrailIndex].tip.vz = tip.vz;
    if (effect->frame < TRAIL_LIFETIME) {
        if (effect->frame > 0) {
            cur = g_MagicTrailIndex & (TRAIL_LENGTH - 1);
            prev = (g_MagicTrailIndex - 1) & (TRAIL_LENGTH - 1);
            prim = g_MagicPrimBuffer;
            SetRotMatrix(&g_BattleWorldView.m);
            SetTransMatrix(&g_BattleWorldView.m);
            otz = RotAverage4(&g_MagicTrail[cur].hilt, &g_MagicTrail[cur].tip, &g_MagicTrail[prev].hilt,
                              &g_MagicTrail[prev].tip, (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2,
                              (s32*)&prim->x3, &p, (s32*)&flag);
            if (!(flag & GTE_CLIP_FLAGS)) {
                setlen(prim, 9);
                PRIM_HALF(prim->u0) = 0x5080; // (128, 80)
                PRIM_HALF(prim->u1) = 0x50C0;
                PRIM_HALF(prim->u2) = 0x0080;
                PRIM_HALF(prim->u3) = 0x00C0;
                prim->clut = PALETTE(2);
                PRIM_WORD(prim->r0) = FT4_GREY_TRANS;
                prim->tpage = PAGE(1, 832, 0);
                AddPrim(&g_CurrentDb->ot[otz >> 2], prim);
                g_MagicPrimBuffer = prim + 1;
            }
        }
    } else {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        g_MagicTrailIndex = (g_MagicTrailIndex + 1) & (TRAIL_LENGTH - 1);
        effect->frame++;
    }
}

// On the body of the target.
void MagicDrawHit(void) {
    MagicBraverEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame >> 8;

    if (frame < g_MagicHitFrames) {
        g_MagicHit.frameIndex = frame;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    BattleSetBillboardMatrix(&effect->pos, 0x1000, effect->depthBias);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicHit, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame += 0x100;
    }
}

// The attack of one caster on one target.
void MagicUpdatePair(void) {
    MagicBraverEffect* effect = CURRENT_EFFECT;
    MagicBraverEffect* child;

    if (!g_BattlePaused) {
        if (effect->frame == FLASH_FRAME) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlash)];
            child->caster = effect->caster;
        }
        if (effect->frame == TRAIL_FRAME) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawTrail)];
            child->caster = effect->caster;
        }
        if (effect->frame == HIT_FRAME) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawHit)];
            BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->pos);
            child->depthBias = -g_BattleModels[effect->target].collisionRadius;
            BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&child->pos), SFX_SWORD_CRIT);
            BattleQueueTargetImpact(effect->target);
            BattleScreenFlashIn(1);
        }
        if (effect->frame == HIT_FRAME + 1) {
            BattleScreenFlashOut(1);
        }
        if (effect->frame == HIT_FRAME + 1) {
            effect->startFrame = EFFECT_DONE;
        }
        effect->frame++;
    }
}
