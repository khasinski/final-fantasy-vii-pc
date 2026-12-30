//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"
#include "hit_draw.h"
#include "boost.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of the attack: where the target is
    s16 pad14[4];
    s16 target;
    s16 caster;
} HOST_SLOT MagicAttackEffect;

extern MagicAttackEffect g_BattleEffectSlots[];
SpriteRenderDesc g_MagicDust;

void MagicDrawDust(void) {
    MagicAttackEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x2000, 0);
    g_MagicDust.frameIndex = effect->frame;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicDust, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (++effect->frame == g_MagicDustFrames.frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The blow throws up dust from the ground to all sides. The flash of the impact and the damage come ten frames later.
void MagicUpdateAttack(void) {
    MagicAttackEffect* effect = CURRENT_EFFECT;
    MagicAttackEffect* child;
    s32 angle;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 32) {
        BattlePlaySoundAtActor(0x30, effect->caster, 0);
    }
    if (effect->frame == 58) {
        for (i = 0; i < 16; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDust)];
            angle = i * 256;
            child->pos.vx = effect->velocity.vx;
            child->pos.vy = 0;
            child->pos.vz = effect->velocity.vz;
            child->velocity.vx = (rsin(angle) * 200) >> 12;
            child->velocity.vz = (rcos(angle) * 200) >> 12;
            child->velocity.vy = -rand() % 200;
        }
        BattleSpawnKeyframeEffectOnUnitScaled(effect->target, 33, 0x1000);
        BattlePlaySoundAtActor(SFX_SPEAR_CRIT, effect->caster, 0);
    }
    if (effect->frame == 68) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBattleImpact)];
        child->pos.vx = effect->velocity.vx;
        child->pos.vy = effect->velocity.vy;
        child->pos.vz = effect->velocity.vz;
        BattleQueueTargetImpact(effect->target);
        BattlePlaySoundAtActor(0x141, effect->caster, 0);
    }
    if (++effect->frame == 100) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicSpawnAttack(s32 target, s32 caster) {
    MagicAttackEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateAttack)];

    BattleGetPartPosition(target, FIRST_BONE(target), &effect->velocity);
    effect->target = target;
    effect->caster = caster;
}

void MagicStart(s32 targets, s32 caster) {
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 4, MagicSpawnAttack);
}
