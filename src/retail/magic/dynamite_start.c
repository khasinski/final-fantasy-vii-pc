//! PSYQ=3.3 CC1=2.6.3
#include "dynamite.h"
#include "targets.h"
#include "hit_draw.h"

#define HOLD_FRAME 17
#define LIGHT_SOUND_FRAME 42
#define THROW_FRAME 70
#define BLAST_FRAME (THROW_FRAME + THROW_FRAMES)
#define HIT_FRAME 110
#define ATTACK_FRAMES 120
#define BLAST_FRAMES 30
#define DEBRIS_COUNT 20

extern ModelRenderDesc g_MagicBlast;
s16 g_MagicTargets;

// The explosion: it swells, turns and fades.
void MagicDrawBlast(void) {
    MATRIX matrix;
    MATRIX view;
    SVECTOR rotation;
    SVECTOR tail; // unused like the next two, left over from the flame and smoke of missile_draw.c
    SVECTOR puff;
    SVECTOR step;
    VECTOR scale;
    MagicBombEffect* effect = CURRENT_EFFECT;

    rotation.vy = effect->frame * 32;
    rotation.vx = rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    scale.vx = scale.vy = scale.vz = effect->frame * 200 + 0x400;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicBlast.color = effect->frame * 120;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBlast, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == BLAST_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicUpdateBomb(void) {
    MagicBombEffect* effect = CURRENT_EFFECT;
    MagicBombEffect* child;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == HOLD_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawHeldStick)];
        child->caster = effect->caster;
    }
    if (effect->frame == LIGHT_SOUND_FRAME) {
        BattlePlaySoundAtActor(0x116, effect->caster, AKAO_PAN_CENTER);
    }
    if (effect->frame == THROW_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawStick)];
        BattleGetPartPosition(effect->caster, g_BattleModels[effect->caster].boneIndices[PART_ATTACK], &child->pos);
        child->heading = ratan2(effect->velocity.vx - child->pos.vx, effect->velocity.vz - child->pos.vz);
        child->velocity.vx = (effect->velocity.vx - child->pos.vx) / THROW_FRAMES;
        child->velocity.vy = -200;
        child->velocity.vz = (effect->velocity.vz - child->pos.vz) / THROW_FRAMES;
    }
    if (effect->frame == HIT_FRAME) {
        HIT_TARGETS();
    }
    if (effect->frame == BLAST_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBlast)];
        child->pos.vx = effect->velocity.vx;
        child->pos.vy = 0;
        child->pos.vz = effect->velocity.vz;
        for (i = 0; i < DEBRIS_COUNT; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDebris)];
            child->pos.vx = effect->velocity.vx;
            child->pos.vz = effect->velocity.vz;
            child->pos.vy = 0;
            MagicRandomOffset(-300, 50, &child->velocity);
            child->picture = rand() % 3;
        }
        BattlePlaySoundAtActor(SFX_BLAST, -1, AKAO_PAN_CENTER);
    }
    if (++effect->frame == ATTACK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicStart(s32 targets, s32 caster) {
    MagicBombEffect* effect;

    BattleEffectRegister(MagicFlipPage);
    g_MagicTargets = targets;
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateBomb)];
    BattleEntityGetCenter(targets, &effect->velocity);
    effect->caster = caster;
}
