//! PSYQ=3.3 CC1=2.6.3
#include "kien.h"
#include "hit_draw.h"

#define FLIGHT_FRAMES 12 // to the target
#define BLADE_FRAMES 18
#define HIT_FRAME 16
#define SLASHES_START 11
#define BLADE_HIT_EFFECT 9
#define ATTACK_FRAMES 40

// How far the blade has faded. Original bug: all blades share it and nothing sets it back, so if there are several
// targets the later blades fade too early.
extern s16 g_MagicBladeLevel;
extern ModelRenderDesc g_MagicBlade;

// Rolls, grows and tilts on its way to the target, then flies on and fades. Declared to return a value, but never does;
// as a void function it does not match.
s32 MagicDrawBlade(void) {
    MATRIX matrix;
    SVECTOR rotation;
    VECTOR scale;
    MagicBladeEffect* effect = CURRENT_EFFECT;
    s32 step;

    step = effect->frame;
    if (step > FLIGHT_FRAMES) {
        step = FLIGHT_FRAMES;
    }
    rotation.vx = step * 0x400 / FLIGHT_FRAMES + 0x400;
    rotation.vy = effect->heading;
    rotation.vz = -effect->frame << 9;
    RotMatrixYXZ(&rotation, &matrix);
    step <<= 8;
    step += 0x800;
    scale.vx = scale.vy = scale.vz = step * g_BattleModels[effect->caster].collisionRadius / 600;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    g_MagicBlade.color = g_MagicBladeLevel * 600;
    g_MagicBlade.flags = g_MagicBladeLevel != 0 ? (MODEL_DEPTH_CUE | MODEL_SEMI_TRANS) : MODEL_DEPTH_CUE;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBlade, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (effect->frame > FLIGHT_FRAMES) {
            g_MagicBladeLevel++;
        }
        if (++effect->frame == BLADE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
    return 0;
}

// A burst at the caster, then the blade flies to the target and slashes flash over it.
void MagicUpdateBlade(void) {
    MagicBladeEffect* effect = CURRENT_EFFECT;
    MagicBladeEffect* child;
    MATRIX matrix;
    SVECTOR offset;
    SVECTOR velocity; // unused: left over, MagicUpdateHit in tail_beam.c turns the speed of its spikes in it
    s32 flag;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBurst)];
        child->velocity.vx = 0;
        child->velocity.vy = ratan2(effect->velocity.vx - effect->pos.vx, effect->velocity.vz - effect->pos.vz);
        offset.vx = offset.vy = 0;
        offset.vz = 200;
        RotMatrixYXZ(&child->velocity, &matrix);
        matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        RotTransSV(&offset, &offset, &flag);
        child->pos.vx = effect->pos.vx + offset.vx;
        child->pos.vy = effect->pos.vy + offset.vy;
        child->pos.vz = effect->pos.vz + offset.vz;
    }
    if (effect->frame == 2) {
        child = &g_BattleEffectSlots[BattleEffectRegister((void (*)(void))MagicDrawBlade)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        child->velocity.vx = (effect->velocity.vx - effect->pos.vx) / FLIGHT_FRAMES;
        child->velocity.vy = (effect->velocity.vy - effect->pos.vy) / FLIGHT_FRAMES;
        child->velocity.vz = (effect->velocity.vz - effect->pos.vz) / FLIGHT_FRAMES;
        child->heading = ratan2(effect->velocity.vx - effect->pos.vx, effect->velocity.vz - effect->pos.vz) + 0x400;
        child->caster = effect->caster;
    }
    if (effect->frame == HIT_FRAME) {
        BattleSpawnKeyframeEffectOnUnitScaled(effect->target, BLADE_HIT_EFFECT, 0x1000);
        BattleQueueTargetImpact(effect->target);
    }
    if (effect->frame >= SLASHES_START && effect->frame < HIT_FRAME) {
        for (i = 0; i < 2; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSequence)];
            BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->pos);
            child->animation = rand() % SLASH_KINDS;
        }
    }
    if (++effect->frame == ATTACK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicSpawnBlade(s32 target, s32 caster) {
    SVECTOR direction; // unused: left over, MagicAttachTarget in mgbeam_attach.c aims its beam along it
    MagicBladeEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateBlade)];

    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_MOUTH], &effect->pos);
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->velocity);
    effect->target = target;
    effect->caster = caster;
}

void MagicStart(s32 targets, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 4, MagicSpawnBlade);
    BattlePlaySoundAtActor(0x67, caster, AKAO_PAN_CENTER);
}
