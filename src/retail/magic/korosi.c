//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"
#include "geometry.h"

#define PUFF_COUNT 3
#define FIRST_PUFF 2
#define SECOND_PUFF 6
#define THIRD_PUFF 9
#define SKULL_START 12
#define HIT_FRAME 35
#define ATTACK_LAST_FRAME 40
#define SKULL_FADE_IN 6
#define SKULL_FADE_OUT 17
#define SKULL_LAST_FRAME 25
#define SKULL_LEVEL 0x60
#define PUFF_LAST_FRAME 11

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 size;
    s16 width; // this and the next two are set, but nothing reads them
    s16 height;
    s16 depth;
    s16 puff; // of the attack: the next one
    s16 pad16[5];
} HOST_SLOT MagicPuffEffect;

extern MagicPuffEffect g_BattleEffectSlots[];
extern VECTOR g_MagicPuffDirections[PUFF_COUNT];
extern SpriteRenderDesc g_MagicSkull;
extern SpriteRenderDesc g_MagicPuff;
s32 g_MagicTarget;
MATRIX g_MagicFacing;
s32 g_MagicFacingPending;

void MagicDrawSkull(void) {
    MagicPuffEffect* effect = CURRENT_EFFECT;
    MATRIX* view;
    DR_MODE* mode; // not set if the target is behind the camera, a bug of the original
    s32 level;

    if (effect->frame < SKULL_FADE_IN) {
        level = effect->frame * 16;
    } else if (effect->frame >= SKULL_FADE_OUT) {
        level = SKULL_LEVEL - (effect->frame - SKULL_FADE_OUT) * 12;
    } else {
        level = SKULL_LEVEL;
    }
    g_MagicSkull.color.r = g_MagicSkull.color.g = g_MagicSkull.color.b = level;
    view = BattleSetBillboardMatrix(&effect->pos, effect->size, -(effect->size >> 2));
    if (view->t[2] > 0) {
        mode = g_MagicPrimBuffer;
        SetDrawMode(mode, 0, 1, BLEND_ADD, 0);
        addPrim(&g_CurrentDb->ot[view->t[2] >> 4], mode);
        mode++;
    }
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSkull, g_CurrentDb->ot, 12, mode);
    if (effect->frame >= SKULL_LAST_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicDrawPuff(void) {
    MagicPuffEffect* effect = CURRENT_EFFECT;

    g_MagicPuff.frameIndex = effect->frame;
    BattleSetBillboardMatrix(&effect->pos, effect->size, -(effect->size >> 2));
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicPuff, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= PUFF_LAST_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// Three puffs of dark red smoke around the target, on an upright plane that faces the camera, then the skull.
void MagicUpdatePuffs(void) {
    MagicPuffEffect* effect;
    MagicPuffEffect* child;
    VECTOR direction;
    VECTOR toCamera;
    VECTOR axis;
    SVECTOR offset;
    s32 distance;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->frame == FIRST_PUFF || effect->frame == SECOND_PUFF || effect->frame == THIRD_PUFF) {
        if (g_MagicFacingPending) {
            direction.vx = g_BattleCameraPos.vx - effect->pos.vx;
            direction.vy = 0;
            direction.vz = g_BattleCameraPos.vz - effect->pos.vz;
            VectorNormal(&direction, &toCamera);
            MagicRotateAboutAxis(MagicGetRotationAxis(&g_MagicForward, &toCamera, &axis), &g_MagicFacing, &axis);
            g_MagicFacingPending = 0;
        }
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPuff)];
        child->pos = effect->pos;
        distance = rand() % (effect->size >> 1) + (effect->size >> 1);
        offset.vx = (distance * g_MagicPuffDirections[effect->puff].vx) >> 12;
        offset.vy = (distance * g_MagicPuffDirections[effect->puff].vy) >> 12;
        offset.vz = 0;
        ApplyMatrixSV(&g_MagicFacing, &offset, &offset);
        child->pos.vx += offset.vx;
        child->pos.vy += offset.vy;
        child->pos.vz += offset.vz;
        distance = rand() % 2048 + 0xA00;
        child->size = ((effect->size << 12) / 350 * distance) >> 12;
        effect->puff++;
    }
    if (effect->frame == FIRST_PUFF) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0x1A5);
    }
    if (effect->frame == SKULL_START) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSkull)];
        child->pos = effect->pos;
        child->size = (effect->size << 12) / 800;
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0x1A4);
    }
    if (effect->frame == HIT_FRAME) {
        BattleQueueTargetImpact(g_MagicTarget);
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0x1A8);
    }
    if (effect->frame >= ATTACK_LAST_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicBeginAnimation(void) {
    MagicPuffEffect* effect;
    s32 radius;
    s32 i;

    effect = CURRENT_EFFECT;
    effect->startFrame = EFFECT_DONE;
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdatePuffs)];
    BattleGetPartPosition(g_MagicTarget, FIRST_BONE(g_MagicTarget), &effect->pos);
    radius = g_BattleModels[g_MagicTarget].collisionRadius + 224;
    if (radius > MAX_UNIT_RADIUS_SMALL) {
        radius = MAX_UNIT_RADIUS_SMALL;
    }
    effect->size = radius;
    effect->width = radius * 2;
    effect->puff = 0;
    effect->height = -(effect->pos.vy >> 1);
    effect->depth = effect->height * 2;
    for (i = 0; i < PUFF_COUNT; i++) {
        VectorNormal(&g_MagicPuffDirections[i], &g_MagicPuffDirections[i]);
    }
}

// Only the first target is struck.
void MagicStart(s32 targets, s32 caster) {
    s32 count;
    s32 i;

    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    COUNT_TARGETS(i, count, (targets >> i) & 1, g_MagicTarget);
    BattleEffectRegister(MagicBeginAnimation);
    g_MagicFacingPending = 1;
}
