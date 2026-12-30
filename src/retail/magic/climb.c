//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"
#include "climb.h"
#include "effect_prims.h"

#define TRAIL_LIFE 40 // in edges
#define SWING_FRAMES 15
#define EDGES_PER_FRAME 4
#define BLADE_LENGTH 1000     // every edge of the trail is made this long
#define SCREEN_FLASH_FRAME 36 // the whole screen turns white
#define FLASH_FRAME 37
#define TRAIL_FRAME 56
#define SWING_SOUND_FRAME 59
#define HIT_FRAME 79

extern CVECTOR g_MagicTrailColor;

// The strip between one edge and the one before, darker where it is older.
void MagicDrawTrail(void) {
    MagicClimbEffect* effect = CURRENT_EFFECT;
    s32 olderLevel = ((effect->frame + 1) << 12) / TRAIL_LIFE;
    s32 newerLevel = (effect->frame << 12) / TRAIL_LIFE;
    POLY_G4* prim;
    s32 otz;
    s32 p;
    s32 flag;
    s32 color;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    prim = g_MagicPrimBuffer;
    otz = RotAverage4(&effect->edges[-1].hilt, &effect->edges[-1].tip, &effect->edges->hilt, &effect->edges->tip,
                      (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &p, &flag);
    if (!(flag & GTE_CLIP_FLAGS)) {
        setlen(prim, 8);
        DpqColor(&g_MagicTrailColor, olderLevel, (CVECTOR*)&color);
        PRIM_WORD(prim->r0) = PRIM_WORD(prim->r1) = color | G4_CODE_TRANS;
        DpqColor(&g_MagicTrailColor, newerLevel, (CVECTOR*)&color);
        PRIM_WORD(prim->r2) = PRIM_WORD(prim->r3) = color;
        AddPrim(&g_CurrentDb->ot[otz >> 2], prim);
        g_MagicPrimBuffer = prim + 1;
    }
    if (!g_BattlePaused) {
        effect->frame += EDGES_PER_FRAME;
        if (effect->frame >= TRAIL_LIFE) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

extern MagicBladeEdge g_MagicBladeEnds;
MagicBladeEdge g_MagicTrail[60];

// Adds four edges a frame between the last place of the blade and the present one.
void MagicUpdateTrail(void) {
    MagicClimbEffect* effect = CURRENT_EFFECT;
    MagicClimbEffect* child;
    s32 t;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    BattleComputeRelativeMatrix(&g_BattleWorldView.m, &g_BattleWeaponModels[g_MagicCaster].bones[0].m,
                                &g_MagicTrailWork->matrix);
    SetRotMatrix(&g_MagicTrailWork->matrix);
    SetTransMatrix(&g_MagicTrailWork->matrix);
    RotTrans(&g_MagicBladeEnds.hilt, &g_MagicTrailWork->hilt, &g_MagicTrailWork->flag);
    RotTrans(&g_MagicBladeEnds.tip, &g_MagicTrailWork->tip, &g_MagicTrailWork->flag);
    if (effect->startFrame != 0) {
        g_MagicTrailWork->last.hilt = g_MagicTrail[effect->startFrame - 1].hilt;
        g_MagicTrailWork->last.tip = g_MagicTrail[effect->startFrame - 1].tip;
        for (i = 1; i <= EDGES_PER_FRAME; i++) {
            t = (i << 12) / EDGES_PER_FRAME;
            g_MagicTrailWork->edge.hilt.vx =
                (t * g_MagicTrailWork->hilt.vx + g_MagicTrailWork->last.hilt.vx * (FP12_ONE - t)) >> 12;
            g_MagicTrailWork->edge.hilt.vy =
                (t * g_MagicTrailWork->hilt.vy + g_MagicTrailWork->last.hilt.vy * (FP12_ONE - t)) >> 12;
            g_MagicTrailWork->edge.hilt.vz =
                (t * g_MagicTrailWork->hilt.vz + g_MagicTrailWork->last.hilt.vz * (FP12_ONE - t)) >> 12;
            g_MagicTrailWork->edge.tip.vx =
                (t * g_MagicTrailWork->tip.vx + g_MagicTrailWork->last.tip.vx * (FP12_ONE - t)) >> 12;
            g_MagicTrailWork->edge.tip.vy =
                (t * g_MagicTrailWork->tip.vy + g_MagicTrailWork->last.tip.vy * (FP12_ONE - t)) >> 12;
            g_MagicTrailWork->edge.tip.vz =
                (t * g_MagicTrailWork->tip.vz + g_MagicTrailWork->last.tip.vz * (FP12_ONE - t)) >> 12;
            MagicExtendLine(&g_MagicTrailWork->edge.hilt, &g_MagicTrailWork->edge.tip, BLADE_LENGTH,
                            &g_MagicTrailWork->extra);
            g_MagicTrail[effect->startFrame].hilt.vx = g_MagicTrailWork->edge.hilt.vx + g_MagicTrailWork->extra.vx;
            g_MagicTrail[effect->startFrame].hilt.vy = g_MagicTrailWork->edge.hilt.vy + g_MagicTrailWork->extra.vy;
            g_MagicTrail[effect->startFrame].hilt.vz = g_MagicTrailWork->edge.hilt.vz + g_MagicTrailWork->extra.vz;
            g_MagicTrail[effect->startFrame].tip.vx = g_MagicTrailWork->edge.tip.vx + g_MagicTrailWork->extra.vx * 2;
            g_MagicTrail[effect->startFrame].tip.vy = g_MagicTrailWork->edge.tip.vy + g_MagicTrailWork->extra.vy * 2;
            g_MagicTrail[effect->startFrame].tip.vz = g_MagicTrailWork->edge.tip.vz + g_MagicTrailWork->extra.vz * 2;
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawTrail)];
            child->startFrame = effect->frame * EDGES_PER_FRAME + i - 1;
            child->frame = EDGES_PER_FRAME - i;
            child->edges = &g_MagicTrail[effect->startFrame];
            effect->startFrame++;
        }
    } else {
        g_MagicTrail[effect->startFrame].hilt.vx = g_MagicTrailWork->hilt.vx;
        g_MagicTrail[effect->startFrame].hilt.vy = g_MagicTrailWork->hilt.vy;
        g_MagicTrail[effect->startFrame].hilt.vz = g_MagicTrailWork->hilt.vz;
        g_MagicTrail[effect->startFrame].tip.vx = g_MagicTrailWork->tip.vx;
        g_MagicTrail[effect->startFrame].tip.vy = g_MagicTrailWork->tip.vy;
        g_MagicTrail[effect->startFrame].tip.vz = g_MagicTrailWork->tip.vz;
        effect->startFrame++;
    }
    if (++effect->frame >= SWING_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

extern SpriteRenderDesc g_MagicFlash;

// A gleam on the blade before the swing.
void MagicDrawFlash(void) {
    MagicClimbEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x1800, effect->depthBias);
    g_MagicFlash.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicFlash, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame >= (u8)g_MagicFlashFrames.frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The blade gleams, leaves a trail while it swings, and all targets are hit after it.
void MagicUpdateAttack(void) {
    MagicClimbEffect* effect = CURRENT_EFFECT;
    MagicClimbEffect* child;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == SCREEN_FLASH_FRAME) {
        BattleScreenFlashIn(1);
    }
    if (effect->frame == FLASH_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlash)];
        BattleComputeRelativeMatrix(&g_BattleWorldView.m, &g_BattleWeaponModels[g_MagicCaster].bones[0].m,
                                    &g_MagicFlashWork->matrix);
        g_MagicFlashWork->vector.vx = 0;
        g_MagicFlashWork->vector.vy = 0;
        g_MagicFlashWork->vector.vz = -500;
        ApplyMatrixSV(&g_MagicFlashWork->matrix, &g_MagicFlashWork->vector, &g_MagicFlashWork->vector);
        child->pos.vx = g_MagicFlashWork->vector.vx + g_MagicFlashWork->matrix.t[0];
        child->pos.vy = g_MagicFlashWork->vector.vy + g_MagicFlashWork->matrix.t[1];
        child->pos.vz = g_MagicFlashWork->vector.vz + g_MagicFlashWork->matrix.t[2];
        child->depthBias = -1000;
        BattleScreenFlashOut(5);
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&child->pos), SFX_SWORD_HIT);
    }
    if (effect->frame == TRAIL_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateTrail)];
        child->startFrame = 0;
    }
    if (effect->frame == SWING_SOUND_FRAME) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(MODEL_POS(g_MagicCaster)), SFX_SWORD_CRIT);
    }
    if (effect->frame == HIT_FRAME) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_MagicTargets >> i) & 1) {
                BattleQueueTargetImpact(i);
            }
        }
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}
