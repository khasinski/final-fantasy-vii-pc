//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"
#include "model_flat.h"

// A question mark drops on the target and throws up dust.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 size;
    s16 pad0E;
    s16 height;
    s16 speed; // what it falls in one frame
    s16 pad14[6];
} HOST_SLOT MagicMarkEffect;

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 size;
    s16 pad0E;
    s16 velocityX;
    s16 velocityZ;
    s16 pad14[6];
} HOST_SLOT MagicDustEffect;

#define FALL_HEIGHT 3500
#define FALL_FRAMES 6
#define IMPACT_FRAME 18
#define MARK_FRAMES 24
#define DUST_SPAWN_FRAMES 4
#define DUST_FRAMES 12

extern MagicMarkEffect g_BattleEffectSlots[];
extern s32 g_MagicMarkModel[];
SpriteRenderDesc g_MagicDust;
s32 g_MagicTarget;

void MagicDrawMark(void) {
    MagicMarkEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;

    rotation.vx = 0;
    rotation.vy = 0xABE;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy + effect->height;
    matrix.t[2] = effect->pos.vz;
    scale.vx = scale.vy = scale.vz = effect->size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    MODEL_FLAT_WORK->model = g_MagicMarkModel;
    MODEL_FLAT_WORK->otLen = 12;
    MODEL_FLAT_WORK->ot = g_CurrentDb->ot;
    MODEL_FLAT_WORK->prim = g_MagicPrimBuffer;
    g_MagicPrimBuffer = MagicAddFlatModel(MODEL_FLAT_WORK);
    if (effect->frame >= MARK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->frame == IMPACT_FRAME) {
            BattleQueueTargetImpact(g_MagicTarget);
        }
        if (effect->frame < FALL_FRAMES) {
            effect->height += effect->speed;
        }
        if (effect->frame == FALL_FRAMES) {
            BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0xA6);
        }
        effect->frame++;
    }
}

void MagicDrawDust(void) {
    MagicDustEffect* effect = (MagicDustEffect*)CURRENT_EFFECT;

    g_MagicDust.frameIndex = effect->frame;
    BattleSetBillboardMatrix(&effect->pos, effect->size, 0);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicDust, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= DUST_FRAMES - 1) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocityX;
        effect->pos.vz += effect->velocityZ;
        effect->frame++;
    }
}

void MagicUpdateDust(void) {
    MagicDustEffect* effect = (MagicDustEffect*)CURRENT_EFFECT;
    MagicDustEffect* child;
    VECTOR direction;
    s32 distance;
    s32 speed;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame >= FALL_FRAMES && effect->frame < FALL_FRAMES + DUST_SPAWN_FRAMES) {
        for (i = 0; i < 20; i++) {
            child = (MagicDustEffect*)&g_BattleEffectSlots[BattleEffectRegister(MagicDrawDust)];
            direction.vx = rand() % 1800 - 900;
            direction.vy = 0;
            direction.vz = rand() % 1800 - 900;
            VectorNormal(&direction, &direction);
            distance = rand() % 400 + 600;
            child->pos.vx = effect->pos.vx + ((distance * direction.vx) >> 12);
            child->pos.vy = 0;
            child->pos.vz = effect->pos.vz + ((distance * direction.vz) >> 12);
            child->size = effect->size;
            speed = rand() % 32 + 100;
            child->velocityX = (speed * direction.vx) >> 12;
            child->velocityZ = (speed * direction.vz) >> 12;
        }
    }
    if (effect->frame >= MARK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicBeginAnimation(void) {
    MagicMarkEffect* slots;
    MagicMarkEffect* effect;
    MagicDustEffect* child;

    g_BattleEffectSlots[g_BattleEffectCursor].startFrame = EFFECT_DONE;
    slots = g_BattleEffectSlots;
    effect = &slots[BattleEffectRegister(MagicDrawMark)];
    BattleGetPartPosition(g_MagicTarget, FIRST_BONE(g_MagicTarget), &effect->pos);
    effect->pos.vy = 0;
    effect->size = 0xDB6;
    effect->height = -FALL_HEIGHT;
    effect->speed = FALL_HEIGHT / FALL_FRAMES;
    child = (MagicDustEffect*)&slots[BattleEffectRegister(MagicUpdateDust)];
    child->pos = effect->pos;
    child->size = 0x1B6D;
}

void MagicStart(s32 targets, s32 caster) {
    s32 count;
    s32 i;

    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    COUNT_TARGETS(i, count, (targets >> i) & 1, g_MagicTarget);
    BattleEffectRegister(MagicBeginAnimation);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targets), 0x85);
}
