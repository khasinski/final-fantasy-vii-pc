//! PSYQ=3.3 CC1=2.7.2
#include "beam.h"
#include "draw_model.h"
#include "attack_target.h"
#include "geometry.h"

// Light gathers at the caster, then a beam reaches the target and bursts there.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    // Of the glow, vx: size, vy: how fast it shrinks. Of a burst, vx: size; of the beam, vx: thickness.
    SVECTOR velocity;
    s16 size; // of a spark; of a burst: the frames to wait
    s16 pad16[5];
} HOST_SLOT MagicBeamEffect;

#define BEAM_LENGTH 1525        // of the model, which is 1542 long: the beam ends a little behind the target
#define LEVEL_STEP (0x1000 / 6) // the beam and the glow fade in or out in six frames

#define BURST_LAST_FRAME 15
#define BEAM_LAST_FRAME 10
#define BEAM_GROW_FRAMES 3
#define BEAM_FADE_FRAME 4
#define GLOW_LAST_FRAME 16
#define GLOW_FADE_IN 6
#define GLOW_FADE_FRAME 10

// Of the attack
#define GLOW_FRAME 1
#define BEAM_FRAME 6
#define BURST_FRAME 16
#define HIT_FRAME 26
#define ATTACK_LAST_FRAME 40

extern MagicBeamEffect g_BattleEffectSlots[];

// A cloud that swells and darkens at the target, after a delay of its own.
void MagicDrawBurst(void) {
    MagicBeamEffect* effect = CURRENT_EFFECT;

    if (effect->size > 0) {
        if (!g_BattlePaused) {
            effect->size--;
        }
        return;
    }
    if (g_MagicYellow) {
        g_MagicBurst.color.r = 0x80;
        g_MagicBurst.color.g = 0x70;
        g_MagicBurst.color.b = 0x20;
    } else {
        g_MagicBurst.color.r = 0x80;
        g_MagicBurst.color.g = 0x80;
        g_MagicBurst.color.b = 0x80;
    }
    g_MagicBurst.frameIndex = effect->frame;
    BattleSetBillboardMatrix(&effect->pos, effect->velocity.vx, -(effect->velocity.vx >> 3));
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBurst, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= BURST_LAST_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// The model is flat, so it is rolled about its length to face the camera.
void MagicDrawBeam(void) {
    MagicBeamEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    SVECTOR nearest;
    MATRIX roll;
    MATRIX aim;
    VECTOR scale;
    VECTOR level;
    VECTOR direction;
    VECTOR toCamera;
    VECTOR axis;
    s32* model;
    s32 squared;
    s32 value;

    level.vx = g_MagicTargetPos.vx - g_MagicCasterPos.vx;
    level.vy = 0;
    level.vz = g_MagicTargetPos.vz - g_MagicCasterPos.vz;
    VectorNormal(&level, &level);
    MagicRotateAboutAxis(MagicGetRotationAxis(&g_MagicForward, &level, &direction), &aim, &direction);
    direction.vx = g_MagicTargetPos.vx - g_MagicCasterPos.vx;
    direction.vy = g_MagicTargetPos.vy - g_MagicCasterPos.vy;
    direction.vz = g_MagicTargetPos.vz - g_MagicCasterPos.vz;
    squared = VectorNormal(&direction, &direction);
    MagicRotateAboutAxis(MagicGetRotationAxis(&level, &direction, &toCamera), &roll, &toCamera);
    MulMatrix2(&roll, &aim);
    axis.vx = g_MagicTargetPos.vx - g_MagicCasterPos.vx;
    axis.vy = g_MagicTargetPos.vy - g_MagicCasterPos.vy;
    axis.vz = g_MagicTargetPos.vz - g_MagicCasterPos.vz;
    toCamera.vx = g_BattleCameraPos.vx - g_MagicCasterPos.vx;
    toCamera.vy = g_BattleCameraPos.vy - g_MagicCasterPos.vy;
    toCamera.vz = g_BattleCameraPos.vz - g_MagicCasterPos.vz;
    // Bug of the original: axis is not a unit vector (direction is), so this is not the nearest point of the beam.
    value = (axis.vx * toCamera.vx + axis.vy * toCamera.vy + axis.vz * toCamera.vz) >> 12;
    nearest = g_MagicCasterPos;
    nearest.vx += (value * direction.vx) >> 12;
    nearest.vy += (value * direction.vy) >> 12;
    nearest.vz += (value * direction.vz) >> 12;
    toCamera.vx = g_BattleCameraPos.vx - nearest.vx;
    toCamera.vy = g_BattleCameraPos.vy - nearest.vy;
    toCamera.vz = g_BattleCameraPos.vz - nearest.vz;
    VectorNormal(&toCamera, &toCamera);
    value = MagicGetRotationAxis(&g_MagicUp, &toCamera, &axis);
    OuterProduct12(&direction, &toCamera, &axis);
    if (axis.vy > 0) {
        value = -value;
    }
    rotation.vx = value;
    rotation.vy = 0;
    rotation.vz = 0;
    RotMatrix(&rotation, &roll);
    roll.t[0] = g_MagicCasterPos.vx;
    roll.t[1] = g_MagicCasterPos.vy;
    roll.t[2] = g_MagicCasterPos.vz;
    MulMatrix2(&aim, &roll);
    value = (SquareRoot0(squared) << 12) / BEAM_LENGTH;
    if (effect->frame < BEAM_GROW_FRAMES) {
        value = value / BEAM_GROW_FRAMES * effect->frame;
    }
    scale.vx = value;
    scale.vy = scale.vz = effect->velocity.vx;
    ScaleMatrix(&roll, &scale);
    CompMatrix(&g_BattleWorldView.m, &roll, &roll);
    SetRotMatrix(&roll);
    SetTransMatrix(&roll);
    model = g_MagicBeamBlue;
    if (g_MagicYellow) {
        model = g_MagicBeamYellow;
    }
    SET_MODEL_DESC(SCRATCH_MODEL, model, MODEL_DEPTH_CUE | MODEL_SEMI_TRANS, 0, 0, 0);
    if (effect->frame >= BEAM_FADE_FRAME) {
        SCRATCH_MODEL->color = (effect->frame - BEAM_FADE_FRAME) * LEVEL_STEP;
    }
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= BEAM_LAST_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// The light at the caster before and while the beam shines. It shrinks at first.
void MagicDrawGlow(void) {
    MagicBeamEffect* effect = CURRENT_EFFECT;
    MATRIX world; // unused, like the two below: left over, MagicDrawOrb in heat_orb.c has them for its model
    MATRIX view;
    SVECTOR rotation;
    ModelRenderDesc* desc = SCRATCH_MODEL;
    s32* model;

    BattleSetBillboardMatrix(&g_MagicCasterPos, effect->velocity.vx, -(effect->velocity.vx >> 3));
    model = g_MagicGlowBlue;
    if (g_MagicYellow) {
        model = g_MagicGlowYellow;
    }
    SET_MODEL_DESC(desc, model, MODEL_DEPTH_CUE | MODEL_SEMI_TRANS, 0, 0, 0);
    if (effect->frame < GLOW_FADE_IN) {
        SCRATCH_MODEL->color = 0x1000 - effect->frame * LEVEL_STEP;
    } else if (effect->frame >= GLOW_FADE_FRAME) {
        SCRATCH_MODEL->color = (effect->frame - GLOW_FADE_FRAME) * LEVEL_STEP;
    }
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(desc, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= GLOW_LAST_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->frame < GLOW_FADE_IN) {
            effect->velocity.vx -= effect->velocity.vy;
            effect->velocity.vy -= effect->velocity.vy / 9;
        }
        effect->frame++;
    }
}

// Notes in every frame where the caster is, for the beam and the glow, which follow it.
void MagicUpdateAttack(void) {
    MagicBeamEffect* effect;
    MagicBeamEffect* child;
    MagicBeamEffect* spark;
    s32 angle;    // also the random factor of a size
    s32 distance; // also a speed
    s32 size;
    s32 i;

    BattleGetPartPosition(g_MagicCaster, FIRST_BONE(g_MagicCaster), &g_MagicCasterPos);
    g_MagicCasterPos.pad = g_BattleModels[g_MagicCaster].collisionRadius + 0x100;
    g_MagicDirection.vx = g_MagicTargetPos.vx - g_MagicCasterPos.vx;
    g_MagicDirection.vy = g_MagicTargetPos.vy - g_MagicCasterPos.vy;
    g_MagicDirection.vz = g_MagicTargetPos.vz - g_MagicCasterPos.vz;
    VectorNormal(&g_MagicDirection, &g_MagicDirection);
    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->frame == GLOW_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawGlow)];
        child->velocity.vx = 0x6000;
        child->velocity.vy = 0x1333;
    }
    if (effect->frame == BEAM_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBeam)];
        child->velocity.vx = 0x666;
    }
    if (effect->frame == BURST_FRAME) {
        size = 0x2440;
        for (i = 0; i < 3; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBurst)];
            child->pos = g_MagicTargetPos;
            child->pos.vx += 400 - rand() % 800;
            child->pos.vy += 400 - rand() % 800;
            child->pos.vz += 400 - rand() % 800;
            angle = rand() % 2560 + 0xC00;
            child->velocity.vx = (size * angle) >> 12;
            child->size = rand() % 6;
        }
    }
    if (effect->frame >= BURST_FRAME + 2 && effect->frame < BURST_FRAME + 6) {
        size = 0x666;
        for (i = 0; i < 10; i++) {
            spark = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSpark)];
            angle = rand() % 0x1000;
            distance = (g_MagicTargetPos.pad >> 1) + rand() % 100;
            spark->pos.vx = g_MagicTargetPos.vx + ((rcos(angle) * distance) >> 12);
            spark->pos.vy = g_MagicTargetPos.vy + (30 + rand() % 180);
            spark->pos.vz = g_MagicTargetPos.vz + ((rsin(angle) * distance) >> 12);
            distance = rand() % 180 + 50;
            spark->velocity.vx = (rcos(angle) * distance) >> 12;
            spark->velocity.vy = -(rand() % 60 + 20);
            spark->velocity.vz = (rsin(angle) * distance) >> 12;
            angle = rand() % 2560 + 0x800;
            spark->size = (size * angle) >> 12;
        }
    }
    if (effect->frame == BEAM_FRAME + 1) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&g_MagicCasterPos), 0x241);
    }
    if (effect->frame == BURST_FRAME) {
        BattleAkaoCommand(AKAO_PLAY_TWO_SOUNDS, BattlePositionToStereoPan(&g_MagicTargetPos), 0x1D2, 0x1D2);
    }
    if (effect->frame == HIT_FRAME) {
        BattleQueueTargetImpact(g_MagicFirstTarget);
    }
    if (effect->frame >= ATTACK_LAST_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicBeginAnimation(void) {
    MagicBeamEffect* effect = CURRENT_EFFECT;
    MagicBeamEffect* child;

    effect->startFrame = EFFECT_DONE;
    child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateAttack)];
    child->size = 0;
    BattleGetPartPosition(g_MagicFirstTarget, FIRST_BONE(g_MagicFirstTarget), &g_MagicTargetPos);
    g_MagicTargetPos.pad = g_BattleModels[g_MagicFirstTarget].collisionRadius + 0x100;
}

void MagicStart(s32 targets, s32 caster) {
    s32 count;
    s32 i;

    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicBeginAnimation);
    g_MagicTargets = targets;
    COUNT_TARGETS(i, count, (targets >> i) & 1, g_MagicFirstTarget);
    g_MagicCaster = caster;
}
