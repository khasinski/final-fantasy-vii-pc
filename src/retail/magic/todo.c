//! PSYQ=3.3 CC1=2.6.3
#include "smoke.h"

#define PUFF_COUNT 444
#define PUFFS_PER_FRAME 4

SVECTOR g_MagicPuffs[PUFF_COUNT]; // pad: the scale

#define PUFF_LAST_FRAME 11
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
    if (effect->frame >= 2 && effect->frame < 28) {
        puff = g_MagicNextPuff;
        puffs = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPuffs)];
        puffs->u.firstPuff = puff;
        for (i = 0; i < PUFFS_PER_FRAME; i++) {
            scale = rand() % 4096 + 2048;
            g_MagicPuffs[puff].vx = effect->pos.vx + rand() % effect->width - effect->radius;
            g_MagicPuffs[puff].vy = -(rand() % effect->rise);
            g_MagicPuffs[puff].vz = effect->pos.vz + rand() % effect->width - effect->radius;
            g_MagicPuffs[puff].pad = (effect->scale * scale) >> 12;
            if (++puff >= PUFF_COUNT) {
                puff = 0;
            }
        }
        g_MagicNextPuff = puff;
    }
    if (effect->frame == 12) {
        BattleQueueTargetImpact(effect->u.target);
    }
    if (effect->frame >= 40) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicSpawnSmoke(s32 target, s32 caster) {
    MagicSmokeEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSmoke)];
    s32 radius;

    BattleGetPartPosition(target, FIRST_BONE(target), &effect->pos);
    radius = g_BattleModels[target].collisionRadius + 224;
    if (radius > MAX_UNIT_RADIUS_SMALL) {
        radius = MAX_UNIT_RADIUS_SMALL;
    }
    effect->radius = radius;
    effect->width = radius * 2;
    effect->rise = -(effect->pos.vy << 1);
    effect->scale = (radius << 12) / 450;
    effect->u.target = target;
}

void MagicStart(s32 targets, s32 caster) {
    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 1, MagicSpawnSmoke);
    g_MagicNextPuff = 0;
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targets), 0x134);
}
