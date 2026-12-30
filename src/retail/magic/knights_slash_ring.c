//! PSYQ=3.3 CC1=2.6.3
#include "knights.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    KnightRingDesc* desc;
    s16 pad10[8];
} HOST_SLOT KnightRingEffect;

extern KnightRingEffect g_BattleEffectSlots[];
extern KnightRingDesc g_MagicRingDescA;

void MagicDrawSlashRing(void) {
    KnightRingEffect* effect = CURRENT_EFFECT;
    KnightRingDesc* desc = effect->desc;
    s32 t = (effect->frame << 12) / desc->duration;
    s32 e;
    s32 s;

    e = MagicEaseCamera(t, desc->rotYEase);
    g_MagicRingWork->rot.vz = 0;
    g_MagicRingWork->rot.vx = 0;
    g_MagicRingWork->rot.vy = (desc->rotYEnd * e) >> 12;
    RotMatrixYXZ(&g_MagicRingWork->rot, &g_MagicRingWork->mat);
    RotMatrixYXZ(&desc->baseRot, &g_MagicRingWork->baseMat);
    MulMatrix2(&g_MagicRingWork->baseMat, &g_MagicRingWork->mat);
    g_MagicRingWork->mat.t[0] = effect->pos.vx;
    g_MagicRingWork->mat.t[1] = effect->pos.vy;
    g_MagicRingWork->mat.t[2] = effect->pos.vz;

    e = MagicEaseCamera(t, desc->scaleEase);
    s = LERP(desc->scaleStart, desc->scaleEnd, e);
    g_MagicRingWork->scale.vx = g_MagicRingWork->scale.vy = g_MagicRingWork->scale.vz = s;
    ScaleMatrix(&g_MagicRingWork->mat, &g_MagicRingWork->scale);

    g_MagicRingRender.color = MagicEaseCamera(t, desc->colorEase);
    CompMatrix(&g_MagicView, &g_MagicRingWork->mat, &g_MagicRingWork->mat);
    SetRotMatrix(&g_MagicRingWork->mat);
    SetTransMatrix(&g_MagicRingWork->mat);
    g_MagicRingRender.model = desc->model;
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicRingRender, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        if (++effect->frame >= desc->duration) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicSpawnSlashRing(KnightRingDesc* desc, SVECTOR* pos) {
    KnightRingEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSlashRing)];

    effect->pos.vx = pos->vx;
    effect->pos.vy = pos->vy;
    effect->pos.vz = pos->vz;
    effect->desc = desc;
}

void MagicSpawnSlashRingA(s32 actor) { MagicSpawnSlashRing(&g_MagicRingDescA, &g_MagicTargetPos[actor]); }

void MagicTriggerSlashRingA(void) {
    KnightRingEffect* effect = CURRENT_EFFECT;

    TRIGGER_SLASH_RINGS(effect, MagicSpawnSlashRingA);
}
