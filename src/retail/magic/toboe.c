//! PSYQ=3.3 CC1=2.6.3
#include "toboe.h"

#define CIRCLE_FRAMES 8
#define END_FRAME 40

// Rings travel to the target; when they arrive, a pulse and circles burst from it.
void MagicUpdateWaves(void) {
    MagicWaveEffect* effect = CURRENT_EFFECT;
    MagicWaveEffect* child;
    MATRIX matrix;
    SVECTOR unused; // the original reserves this space
    SVECTOR rotation;
    SVECTOR offset;
    s32 flag;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame < 10) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRing)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        child->velocity.vx = (effect->velocity.vx - effect->pos.vx) / RING_FRAMES;
        child->velocity.vy = (effect->velocity.vy - effect->pos.vy) / RING_FRAMES;
        child->velocity.vz = (effect->velocity.vz - effect->pos.vz) / RING_FRAMES;
        child->scale = 0x800;
    }
    if (effect->frame == RING_FRAMES) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPulse)];
        child->pos.vx = effect->velocity.vx;
        child->pos.vy = effect->velocity.vy;
        child->pos.vz = effect->velocity.vz;
    }
    if (effect->frame >= RING_FRAMES && effect->frame < RING_FRAMES + CIRCLE_FRAMES) {
        for (i = 0; i < 2; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawCircle)];
            child->pos.vx = effect->velocity.vx;
            child->pos.vy = effect->velocity.vy;
            child->pos.vz = effect->velocity.vz;
            offset.vx = 0;
            offset.vy = 0;
            offset.vz = 160;
            rotation.vx = rand() % 4096;
            rotation.vy = rand() % 4096;
            rotation.vz = 0;
            RotMatrixYXZ(&rotation, &matrix);
            matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&offset, &child->velocity, &flag);
            child->scale = rand() % 4 * 0x400 + 0x1000;
        }
    }
    if (++effect->frame == END_FRAME) {
        BattleEventQueuePush(BATTLE_EVENT_TARGET_IMPACT)->target = effect->target;
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicSpawnWaves(s32 target, s32 caster) {
    SVECTOR direction; // unused: left over, MagicAttachTarget in mgbeam_attach.c turns its beam to the target by it
    MagicWaveEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateWaves)];

    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_MOUTH], &effect->pos);
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->velocity);
    effect->target = target;
}

void MagicStart(s32 targets, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 4, MagicSpawnWaves);
    BattlePlaySoundAtActor(0x60, caster, AKAO_PAN_CENTER);
}
