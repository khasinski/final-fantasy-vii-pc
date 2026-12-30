//! PSYQ=3.6 CC1=2.6.3
#include "snova.h"

extern EffectSlot g_BattleEffectSlots[];
extern s32 g_BattleStage[];

void MagicMoveSuperNovaFaces(void) {
    s16 i;
    for (i = 0; i < g_SuperNovaFaceCount; i++) {
        if (g_SuperNovaFaceAge[i] > 0) {
            g_SuperNovaFaceOffset[i].vz += g_SuperNovaFaceVelocity[i].vz;
            g_SuperNovaFaceAge[i]++;
        }
    }
}

typedef struct {
    MATRIX pad;
    MATRIX* parent;
    MATRIX transform;
} RingWork;

void MagicSetSuperNovaBone(BattleModelSub* bone) {
    RingWork* work = (RingWork*)PSX_SCRATCHPAD(0x000);
    s32 flag;

    work->parent = bone->parentMatrix;
    work->transform = *work->parent;
    MulMatrix2(&work->transform, &bone->m);
    SetRotMatrix(&work->transform);
    SetTransMatrix(&work->transform);
    RotTrans(&bone->trans, (VECTOR*)bone->m.t, &flag);
    SetRotMatrix(&bone->m);
    SetTransMatrix(&bone->m);
}

void MagicDrawSuperNovaRing(s32 index, OT_TYPE* ot, s32 shift, s32 flags, BattleModelSub* bone) {
    MATRIX view; // Unused. The original reserves a matrix here even with the bone transform in scratchpad.
    ModelRenderDesc* desc = (ModelRenderDesc*)PSX_SCRATCHPAD(0x320);
    s32 semi;
    u8* stage = (u8*)g_BattleStage;
    s32 offset = g_BattleStage[index + 1];

    semi = (offset & 0x80000000) ? MODEL_SEMI_TRANS : 0;
    flags |= MODEL_DEPTH_CUE | MODEL_PRIM_PACKET_BITS;
    desc->model = (s32*)(stage + (offset & 0x7FFFFFFF));
    desc->flags = semi | flags;
    desc->tpage = 32;
    desc->clut = 0;
    desc->uvOffset = 0;
    desc->color = g_BattleStageTint.level;
    g_BattlePrim = MagicAddRingFaces(desc, ot, shift, g_BattlePrim, g_SuperNovaFaceOffset, g_SuperNovaFaceAge, bone);
}

#define RING(index, speed)                                                                                             \
    g_BattleStageBones[index].rot.vz += speed;                                                                         \
    g_BattleStageBones[index].trans.vy = -2500;                                                                        \
    RotMatrixYXZ(&g_BattleStageBones[index].rot, &g_BattleStageBones[index].m);                                        \
    MagicSetSuperNovaBone(&g_BattleStageBones[index]);                                                                 \
    MagicDrawSuperNovaRing(5 + index, g_CurrentDb->otStage, 0, 0, &g_BattleStageBones[index])

void MagicBreakSuperNovaRings(void) {
    EffectSlot* effect = CURRENT_EFFECT;
    MATRIX view; // Unused. The original reserves a matrix here even with the bone transform in scratchpad.

    // The stage keeps turning on pause. Only advancing the two-face wave is gated.
    RING(1, 8);
    RING(2, 6);
    RING(3, 4);
    if (!g_BattlePaused) {
        if (effect->frame < 40) {
            g_SuperNovaFaceVelocity[g_SuperNovaFaceOrder[effect->frame * 2]].vz = -(effect->frame + 1) * 30;
            g_SuperNovaFaceAge[g_SuperNovaFaceOrder[effect->frame * 2]] = 1;
            g_SuperNovaFaceVelocity[g_SuperNovaFaceOrder[effect->frame * 2 + 1]].vz = -(effect->frame + 1) * 30;
            g_SuperNovaFaceAge[g_SuperNovaFaceOrder[effect->frame * 2 + 1]] = 1;
        }
        MagicMoveSuperNovaFaces();
        if (++effect->frame == 60) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
