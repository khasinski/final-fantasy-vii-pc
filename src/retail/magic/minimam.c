//! PSYQ=3.3 CC1=2.6.3
#include "smoke.h"

#define PUFF_COUNT 444
#define PUFFS_PER_FRAME 3

#define SMOKE_START_FRAME 2
#define HIT_FRAME 28 // the smoke ends
#define ATTACK_FRAMES 35

SVECTOR g_MagicPuffs[PUFF_COUNT]; // pad: the scale. Used in turn

#define PUFF_LAST_FRAME 7
#include "puff_page.c"

void MagicUpdateSmoke(void) {
    MagicSmokeEffect* effect;
    MagicSmokeEffect* puffs;
    s32 scale;
    s32 puff;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->frame >= SMOKE_START_FRAME && effect->frame < HIT_FRAME) {
        puff = g_MagicNextPuff;
        puffs = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPuffs)];
        puffs->u.firstPuff = puff;
        for (i = 0; i < PUFFS_PER_FRAME; i++) {
            scale = rand() % 0x1000 + 0x800;
            g_MagicPuffs[puff].vx = effect->pos.vx + rand() % effect->width - effect->radius;
            g_MagicPuffs[puff].vy = effect->pos.vy - rand() % effect->height + effect->rise;
            g_MagicPuffs[puff].vz = effect->pos.vz + rand() % effect->width - effect->radius;
            g_MagicPuffs[puff].pad = (effect->scale * scale) >> 12;
            if (++puff >= PUFF_COUNT) {
                puff = 0;
            }
        }
        g_MagicNextPuff = puff;
    }
    if (effect->frame == HIT_FRAME) {
        BattleQueueTargetImpact(effect->u.target);
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), SFX_MINI);
    }
    if (effect->frame >= ATTACK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicSpawnSmoke(s32 target, s32 caster) {
    MagicSmokeEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSmoke)];
    s32 radius;
    s32 half;

    BattleGetPartPosition(target, FIRST_BONE(target), &effect->pos);
    radius = g_BattleModels[target].collisionRadius + 224;
    if (radius > MAX_UNIT_RADIUS_SMALL) {
        radius = MAX_UNIT_RADIUS_SMALL;
    }
    effect->radius = radius;
    effect->width = radius * 2;
    half = -(effect->pos.vy >> 1);
    effect->rise = half;
    effect->height = half * 4;
    effect->scale = (radius << 12) / 540;
    effect->u.target = target;
}

void MagicStart(s32 targets, s32 caster) {
    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 1, MagicSpawnSmoke);
    g_MagicNextPuff = 0;
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targets), 0x134);
}
