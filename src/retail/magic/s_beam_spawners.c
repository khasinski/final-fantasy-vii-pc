//! PSYQ=3.3 CC1=2.6.3
#include "s_beam.h"

void MagicSpawnSubBeams(void) {
    SBeamEffect* effect = CURRENT_EFFECT;
    SBeamEffect* beam;
    SBeamEffect* flash;

    if (!g_BattlePaused) {
        if (effect->frame % 3 == 0) {
            beam = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSubBeam)];
            beam->pos.vx = g_MagicTargetCenter.vx + (rand() % 6000 - 3000);
            beam->pos.vy = 0;
            beam->pos.vz = g_MagicTargetCenter.vz + (rand() % 6000 - 3000);
            beam->depthBias = -300;
            beam->rot.vy = 0;
            beam->rot.vz = 0;
            beam->rot.vx = g_MagicBeamPitch;

            flash = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBeamFlash)];
            flash->pos = beam->pos;
            flash->scale = 0x800;
        }
        if (++effect->frame >= 33) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicSpawnTargetBeam(s32 index, s32 arg) {
    SBeamEffect* child = &g_BattleEffectSlots[BattleEffectRegister(MagicSpawnMainImpact)];

    if ((g_MagicTargetMask >> index) & 1) {
        BattleGetPartPosition(index, FIRST_BONE(index), &child->pos);
        child->pos.vy = 0;
        child->depthBias = g_BattleModels[index].collisionRadius; // set, never read
        child->target = index;
    } else {
        child->pos.vx = g_MagicTargetCenter.vx + (rand() % 6000 - 3000);
        child->pos.vy = 0;
        child->pos.vz = g_MagicTargetCenter.vz + (rand() % 6000 - 3000);
        child->depthBias = 1000;
        child->target = -1;
    }
}

// The whole attack: the sight first, then six beams, one for each place of an enemy, and smaller ones. The beam of a
// place that is no target hits somewhere around the centre of the targets.
void MagicUpdateSBeam(void) {
    SBeamEffect* effect = CURRENT_EFFECT;
    SBeamEffect* child;

    if (!g_BattlePaused) {
        if (effect->frame == 18) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicLockOnTargets)];
            child->startFrame = 0;
            BattleAkaoCommand(AKAO_PLAY_SOUND, AKAO_PAN_CENTER, 0x246);
        }
        if (effect->frame == 90) {
            MagicAnimationRegister(ENEMY_TEAM_MASK, 0, 5, MagicSpawnTargetBeam);
            BattleEffectRegister(MagicSpawnSubBeams);
            effect->startFrame = EFFECT_DONE;
        }
        effect->frame++;
    }
}
