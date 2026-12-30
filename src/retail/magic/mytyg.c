//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"
#include "draw_model.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 angleX; // of the disc: the yaw it stands at
    s16 spinX;  // of a spark: how fast it rises
    s16 angleY; // of the disc: how far in front it stands
    s16 spinY;
    s16 angleZ;
    s16 spinZ;
    s16 size;   // of the controller: target collision radius
    s16 growth; // of the controller: target yaw (rootRot.vy)
    s16 target;
    s16 pad1E;
} HOST_SLOT MagicShellEffect;

#define DISC_FRAME 26
#define SPARKS_END_FRAME 45
#define HIT_FRAME 48
#define SHELL_FRAMES 55

extern MagicShellEffect g_BattleEffectSlots[];
extern s32 g_MagicDisc[];
extern s32 g_MagicStarburst[];
extern BattleSpriteDesc g_MagicSpark;

// The disc opens in front of the target.
void MagicDrawDisc(void) {
    MagicShellEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    SVECTOR front;
    MATRIX matrix;
    VECTOR scale;
    s32 frame;

    rotation.vx = 0;
    rotation.vy = effect->angleX;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    front.vx = 0;
    front.vy = 0;
    front.vz = -effect->angleY;
    ApplyMatrix(&matrix, &front, (VECTOR*)matrix.t);
    matrix.t[0] += effect->pos.vx;
    matrix.t[1] += effect->pos.vy;
    matrix.t[2] += effect->pos.vz;
    scale.vx = scale.vy = scale.vz = effect->size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicDisc, MODEL_SEMI_TRANS, 0x80, BLEND_ADD, 0);
    frame = effect->frame;
    if (frame >= 8) {
        SCRATCH_MODEL->color -= (frame - 8) * 16;
    }
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 16) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->size += effect->growth;
        effect->frame++;
    }
}

// Eight long spikes that shoot out of the target, spin and fade.
void MagicDrawStarburst(void) {
    MagicShellEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    s32 frame;

    rotation.vx = effect->angleX;
    rotation.vy = effect->angleY;
    rotation.vz = effect->angleZ;
    PLACE_MODEL(rotation, matrix, scale, effect->pos, effect->size);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicStarburst, MODEL_DEPTH_CUE | MODEL_SEMI_TRANS, 0, 0, 0);
    frame = effect->frame;
    if (frame >= 2) {
        SCRATCH_MODEL->color = (frame - 2) << 9;
    }
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 10) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->angleX += effect->spinX;
        effect->angleY += effect->spinY;
        effect->angleZ += effect->spinZ;
        effect->size += effect->growth;
        effect->frame++;
    }
}

void MagicDrawSpark(void) {
    MagicShellEffect* effect = CURRENT_EFFECT;

    g_MagicSpark.u = effect->frame * 32;
    BattleSetBillboardMatrix(&effect->pos, effect->size, -(effect->size >> 4));
    g_MagicPrimBuffer = BattleEffectSpriteAdd(&g_MagicSpark, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 7) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->pos.vy -= effect->spinX;
        effect->frame++;
    }
}

void MagicUpdateShell(void) {
    MagicShellEffect* effect = CURRENT_EFFECT;
    MagicShellEffect* child;
    s32 radius;
    s32 width;
    s32 scale;
    s32 value;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame > 0 && effect->frame < SPARKS_END_FRAME && (effect->frame & 1)) {
        radius = effect->size;
        width = radius * 2;
        scale = (radius << 12) / 350;
        for (i = 0; i < 3; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSpark)];
            child->pos = effect->pos;
            child->pos.vx += rand() % width - radius;
            child->pos.vy = -(rand() % radius);
            child->pos.vz += rand() % width - radius;
            value = rand();
            child->spinX = value % 90 + 50;
            child->size = ((s16)(value % 0x1000 + 0x800) * scale) >> 12;
        }
    }
    if (effect->frame > 1 && effect->frame < 19 && effect->frame % 6 == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawStarburst)];
        child->pos = effect->pos;
        child->angleX = 0;
        child->spinX = rand() % 48 + 100;
        child->angleY = child->spinX * effect->frame;
        child->spinY = rand() % 48 + 20;
        child->angleZ = 0;
        child->spinZ = -(rand() % 32 + 70);
        child->size = 0;
        child->growth = (effect->size << 12) / 2250;
    }
    if (effect->frame == DISC_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDisc)];
        child->pos = effect->pos;
        child->angleX = effect->growth;
        child->angleY = effect->size;
        child->size = 0;
        child->growth = (effect->size << 12) / 7000;
    }
    if (effect->frame == HIT_FRAME) {
        BattleQueueTargetImpact(effect->target);
    }
    if (effect->frame >= SHELL_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

// The task's size is the target's; its growth, the way it faces.
void MagicSpawnShell(s32 target, s32 caster) {
    MagicShellEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateShell)];
    s32 radius;

    BattleGetPartPosition(target, FIRST_BONE(target), &effect->pos);
    radius = g_BattleModels[target].collisionRadius + 224;
    if (radius > MAX_UNIT_RADIUS) {
        radius = MAX_UNIT_RADIUS;
    }
    effect->size = radius;
    effect->growth = MODEL_ROTATION(target)->vy;
    effect->target = target;
}

void MagicStart(s32 targets, s32 caster) {
    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 3, MagicSpawnShell);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targets), SFX_MYSTIFY);
}
