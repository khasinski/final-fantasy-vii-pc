//! PSYQ=3.3 CC1=2.6.3
#include "pink.h"

extern s16 g_MagicDone;
s16 g_MagicFlashLevel;
s16 g_MagicTargets;

// The beam from the caster to the targets, under a pink flash of the whole screen.
void MagicUpdateAttack(void) {
    MagicBeamEffect* effect = CURRENT_EFFECT;
    MagicBeamEffect* child;
    SVECTOR distance;
    s16 angle;
    s16 i;

    g_BattlePrim = BattleAddScreenFlash(g_MagicFlashLevel, 0, g_MagicFlashLevel);
    if (g_BattlePaused) {
        return;
    }
    if (effect->frame < FLASH_FADE_FRAMES) {
        g_MagicFlashLevel += 4;
    }
    if (effect->frame >= FLASH_OUT_FRAME) {
        g_MagicFlashLevel -= 4;
    }
    if (effect->frame == 0) {
        angle = ratan2(effect->velocity.vx - effect->pos.vx, effect->velocity.vz - effect->pos.vz);
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSparks)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        child->velocity.vx = (effect->velocity.vx - effect->pos.vx) / FLIGHT_FRAMES;
        child->velocity.vy = 0;
        child->velocity.vz = (effect->velocity.vz - effect->pos.vz) / FLIGHT_FRAMES;
        child->angle = angle;
        child->growth = 0;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBeam)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        child->velocity.vz = 0x400;
        child->velocity.vy = angle - 0x400;
        distance.vx = effect->velocity.vx - effect->pos.vx;
        distance.vz = effect->velocity.vz - effect->pos.vz;
        // The beam goes on behind the targets, for a quarter of the way.
        child->length = (s16)SquareRoot0(distance.vx * distance.vx + distance.vz * distance.vz) * 0x1500 / 2800;
        child->growth = 0;
    }
    if (effect->frame == DISCS_FRAME) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_MagicTargets >> i) & 1) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDisc)];
                BattleGetPartPosition(i, FIRST_BONE(i), &child->pos);
            }
        }
        BattlePlaySoundAtActor(0x19B, -1, AKAO_PAN_CENTER);
    }
    if (effect->frame == HIT_FRAME) {
        HIT_TARGETS();
    }
    if (++effect->frame == ATTACK_FRAMES) {
        g_MagicDone = 1;
        effect->startFrame = EFFECT_DONE;
    }
}

#include "drop_pool.c"

void MagicStart(s32 targets, s32 caster) {
    MagicBeamEffect* effect;
    s16 i;

    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    g_MagicTargets = targets;
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateAttack)];
    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_MOUTH], &effect->pos);
    BattleEntityGetCenter(targets, &effect->velocity);
    for (i = 0; i < SPARK_COUNT; i++) {
        g_MagicSparks[i].active = 0;
    }
    MagicInitDrops();
    BattlePlaySoundAtActor(0x11F, caster, AKAO_PAN_CENTER);
}
