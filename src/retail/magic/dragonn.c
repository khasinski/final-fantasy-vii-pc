//! PSYQ=3.3 CC1=2.6.3
#include "dragonn.h"
#include "draw_model.h"

// A disc spins at the target while four rings close in on it. Then four others open up from there, and it is hit.
#define RING_FRAMES 12
#define DISC_FRAMES 52
#define DISC_GROW_FRAMES 12
#define DISC_SHRINK_FRAME 40
#define HIT_FRAME 55
#define ATTACK_FRAMES 60

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 angle;
    s16 spin;
    s16 size;   // of the disc: the full one; of the task that starts the rings: that of the closing ones
    s16 growth; // for each frame; of a closing ring: how fast it shrinks
    s16 scale;  // of the task that starts the rings: the size of those that open up
    s16 shrink; // for each frame; of the task that starts the rings: how fast the opening ones grow
    s16 ring;
    s16 pad1A[3];
} HOST_SLOT MagicDragonEffect;

extern MagicDragonEffect g_BattleEffectSlots[];
s32 g_MagicTarget;

extern s32 g_MagicDisc[];

// Grows, spins and shrinks again. Nothing here starts it.
void MagicDrawCircle(void) {
    MagicDragonEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = effect->angle;
    RotMatrix(&rotation, &matrix);
    scale.vx = scale.vy = scale.vz = effect->scale;
    ScaleMatrix(&matrix, &scale);
    BattleSetMatrixPosition(&effect->pos, -(effect->scale >> 2), &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicCircle, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= DISC_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->angle += effect->spin;
        if (effect->frame < DISC_GROW_FRAMES) {
            effect->scale += effect->growth;
        } else if (effect->frame >= DISC_SHRINK_FRAME) {
            effect->scale -= effect->shrink;
        } else {
            effect->scale = effect->size;
        }
        effect->frame++;
    }
}

// Moves like the circle.
void MagicDrawDisc(void) {
    MagicDragonEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = effect->angle;
    RotMatrix(&rotation, &matrix);
    scale.vx = scale.vy = scale.vz = effect->scale;
    ScaleMatrix(&matrix, &scale);
    BattleSetMatrixPosition(&effect->pos, -(effect->scale >> 2), &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicDisc, MODEL_SEMI_TRANS, 0x80, BLEND_ADD, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= DISC_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->angle += effect->spin;
        if (effect->frame < DISC_GROW_FRAMES) {
            effect->scale += effect->growth;
        } else if (effect->frame >= DISC_SHRINK_FRAME) {
            effect->scale -= effect->shrink;
        } else {
            effect->scale = effect->size;
        }
        effect->frame++;
    }
}

void MagicDrawClosingRing(void) {
    MagicDragonEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    s32 frame;

    rotation.vx = 0;
    rotation.vy = effect->angle;
    rotation.vz = 0;
    PLACE_MODEL(rotation, matrix, scale, effect->pos, effect->size);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicClosingRings[effect->ring], MODEL_DEPTH_CUE | MODEL_SEMI_TRANS, 0, 0, 0);
    frame = effect->frame;
    if (frame < 8) {
        SCRATCH_MODEL->color = 0x1000 - (frame << 9);
    }
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= RING_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->angle += effect->spin;
        effect->size -= effect->growth;
        if (effect->size < 0) {
            effect->size = 0;
        }
        effect->frame++;
    }
}

void MagicDrawOpeningRing(void) {
    MagicDragonEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    ModelRenderDesc* model;
    s32 frame;

    rotation.vx = 0;
    rotation.vy = effect->angle;
    rotation.vz = 0;
    PLACE_MODEL(rotation, matrix, scale, effect->pos, effect->size);
    model = SCRATCH_MODEL;
    SET_MODEL_DESC(model, g_MagicOpeningRings[effect->ring], MODEL_DEPTH_CUE | MODEL_SEMI_TRANS, 0, 0, 0);
    frame = effect->frame;
    if (frame >= 4) {
        SCRATCH_MODEL->color = (frame - 4) << 9;
        if (SCRATCH_MODEL->color > 0x1000) {
            SCRATCH_MODEL->color = 0x1000;
        }
    }
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(model, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= RING_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->angle += effect->spin;
        effect->size += effect->growth;
        effect->frame++;
    }
}

void MagicUpdateRings(void) {
    MagicDragonEffect* effect = CURRENT_EFFECT;
    MagicDragonEffect* ring;

    if (g_BattlePaused) {
        return;
    }
    if (effect->ring < RING_COUNT && effect->frame == g_MagicRingFrames[effect->ring]) {
        if (effect->ring < CLOSING_RINGS) {
            ring = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawClosingRing)];
            ring->pos = effect->pos;
            ring->angle = 0;
            ring->spin = effect->spin;
            ring->size = effect->size;
            ring->growth = effect->growth;
            ring->ring = effect->ring;
        } else {
            ring = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawOpeningRing)];
            ring->pos = effect->pos;
            ring->angle = 0x200;
            ring->spin = effect->spin;
            ring->size = effect->scale;
            ring->growth = effect->shrink;
            ring->ring = effect->ring - CLOSING_RINGS;
        }
        effect->ring++;
    }
    if (effect->frame == HIT_FRAME) {
        BattleQueueTargetImpact(g_MagicTarget);
    }
    if (effect->frame >= ATTACK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

// Starts the rings and the disc.
void MagicBeginAnimation(void) {
    MagicDragonEffect* rings;
    MagicDragonEffect* disc;

    rings = CURRENT_EFFECT;
    rings->startFrame = EFFECT_DONE;
    rings = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateRings)];
    BattleGetPartPosition(g_MagicTarget, FIRST_BONE(g_MagicTarget), &rings->pos);
    rings->size = 0x1000;
    rings->angle = 0;
    rings->scale = 0;
    rings->ring = 0;
    rings->spin = -0x120;
    rings->growth = 0x155;
    rings->shrink = rings->size / RING_FRAMES;
    disc = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDisc)];
    disc->pos = rings->pos;
    disc->size = 0x1333;
    disc->angle = 0;
    disc->scale = 0;
    disc->spin = 0x20;
    disc->growth = 0x199;
    disc->shrink = disc->size / (DISC_FRAMES - DISC_SHRINK_FRAME);
}

// Only the first target is struck.
void MagicStart(s32 targets, s32 caster) {
    s32 count;
    s32 i;

    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    COUNT_TARGETS(i, count, (targets >> i) & 1, g_MagicTarget);
    BattleEffectRegister(MagicBeginAnimation);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targets), 0x130);
}
