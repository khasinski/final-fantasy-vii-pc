//! PSYQ=3.3 CC1=2.6.3
#include "dispatch.h"
#include "heist.h"
#include "draw_model.h"
#include "vertex_morph.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 heading; // the turn about the vertical axis
    s16 angle;   // around the target
    s16 start;   // the angle it started from
    s16 spin;    // of the hand
    s16 tilt;    // clock and hand tip over as they leave the circle
    s16 radius;
    s16 size; // the scale. Of the task that bends the clocks: how far the shape has changed to the next one
    s16 growth;
    s16 route; // to the camera, see MagicHeistRoute
    s16 pad1E;
} HOST_SLOT MagicHeistEffect;

#define CIRCLE_FRAMES 20
#define CLOCK_FRAMES 41
#define HAND_DISTANCE 60 // of the hand from the clock, reached at 3 a frame

// Where a clock leaves its circle, seen from the camera. From there it flies past the camera.
enum MagicHeistRoute {
    ROUTE_NONE, // it still circles
    ROUTE_RIGHT,
    ROUTE_FAR,
    ROUTE_LEFT,
    ROUTE_NEAR,
};

extern MagicHeistEffect g_BattleEffectSlots[];
s32 g_MagicTargets;
extern s32 g_MagicClockModel[];
#undef g_MagicVertices
#define g_MagicVertices ((SVECTOR*)(g_MagicClockModel + 1)) // the ones of g_MagicClockModel

extern s32 g_MagicClockModel[];
extern s32 g_MagicHandModel[];
SVECTOR g_MagicShapeChange[SHAPE_VERTICES];

// A clock whose hand spins in front of it. It circles the target, then flies past the camera.
void MagicDrawClock(void) {
    SVECTOR rotation;
    SVECTOR turn;
    SVECTOR offset;
    MATRIX matrix;
    MATRIX view;
    MATRIX hand;
    VECTOR scale;
    VECTOR direction;
    VECTOR camera;
    VECTOR axis;
    MagicHeistEffect* effect = CURRENT_EFFECT;
    s32 value;
    s32 steps;

    rotation.vx = effect->tilt;
    rotation.vy = effect->heading - 0x400 + effect->start;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    rotation.vz = effect->spin;
    RotMatrix(&rotation, &hand);
    turn.vx = 0;
    turn.vy = effect->angle + effect->start;
    turn.vz = 0;
    RotMatrix(&turn, &view);
    offset.vx = effect->radius;
    offset.vy = 0;
    offset.vz = 0;
    ApplyMatrix(&view, &offset, (VECTOR*)matrix.t);
    value = effect->frame * 3;
    offset.vx += value > HAND_DISTANCE ? HAND_DISTANCE : value;
    ApplyMatrix(&view, &offset, (VECTOR*)hand.t);
    matrix.t[0] += effect->pos.vx;
    matrix.t[1] += effect->pos.vy;
    matrix.t[2] += effect->pos.vz;
    hand.t[0] += effect->pos.vx;
    hand.t[1] += effect->pos.vy;
    hand.t[2] += effect->pos.vz;
    if (effect->route == ROUTE_NONE && effect->frame >= CIRCLE_FRAMES) {
        direction.vx = effect->pos.vx - matrix.t[0];
        direction.vy = 0;
        direction.vz = effect->pos.vz - matrix.t[2];
        camera.vx = g_BattleCameraTarget.vx - g_BattleCameraPos.vx;
        camera.vy = 0;
        camera.vz = g_BattleCameraTarget.vz - g_BattleCameraPos.vz;
        VectorNormal(&direction, &direction);
        VectorNormal(&camera, &camera);
        value = MagicGetRotationAxis(&camera, &direction, &axis);
        if (value <= 0x80) {
            effect->route = ROUTE_NEAR;
        }
        if (value >= 0x780 && value <= 0x880) {
            effect->route = ROUTE_FAR;
        }
        if (value >= 0x380 && value <= 0x480) {
            if (axis.vy > 0) {
                effect->route = ROUTE_LEFT;
            } else {
                effect->route = ROUTE_RIGHT;
            }
        }
    }
    if (effect->route != ROUTE_NONE) {
        switch (effect->route) {
        case ROUTE_FAR:
            steps = 16;
            turn.vx = 0x40;
            turn.vy = -0x50;
            turn.vz = 0;
            break;
        case ROUTE_LEFT:
            steps = 12;
            turn.vx = 0x20;
            turn.vy = 0x40;
            turn.vz = 0;
            break;
        case ROUTE_NEAR:
            steps = 10;
            turn.vx = -0x40;
            turn.vy = -0x60;
            turn.vz = 0;
            break;
        case ROUTE_RIGHT:
            steps = 21;
            turn.vx = -0x50;
            turn.vy = 0x60;
            turn.vz = 0;
            break;
        }
        RotMatrix(&turn, &view);
        offset.vx = g_BattleCameraPos.vx - g_BattleCameraTarget.vx;
        offset.vy = g_BattleCameraPos.vy - g_BattleCameraTarget.vy;
        offset.vz = g_BattleCameraPos.vz - g_BattleCameraTarget.vz;
        ApplyMatrixSV(&g_BattleWorldView.m, &offset, &offset);
        ApplyMatrixSV(&view, &offset, &offset);
        TransposeMatrix(&g_BattleWorldView.m, &view);
        ApplyMatrixSV(&view, &offset, &offset);
        offset.vx += g_BattleCameraTarget.vx;
        offset.vy += g_BattleCameraTarget.vy;
        offset.vz += g_BattleCameraTarget.vz;
        value = effect->frame - CIRCLE_FRAMES;
        matrix.t[0] += (offset.vx - matrix.t[0]) / steps * value;
        matrix.t[1] += (offset.vy - matrix.t[1]) / steps * value;
        matrix.t[2] += (offset.vz - matrix.t[2]) / steps * value;
        hand.t[0] += (offset.vx - hand.t[0]) / steps * value;
        hand.t[1] += (offset.vy - hand.t[1]) / steps * value;
        hand.t[2] += (offset.vz - hand.t[2]) / steps * value;
    }
    scale.vx = scale.vy = scale.vz = effect->size;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    ScaleMatrix(&view, &scale);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicClockModel, MODEL_DEPTH_CUE, 0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    CompMatrix(&g_BattleWorldView.m, &hand, &view);
    view.t[2] -= effect->frame * 2;
    ScaleMatrix(&view, &scale);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SCRATCH_MODEL->model = g_MagicHandModel;
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= CLOCK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->heading -= 0x100;
        effect->spin += 0x180;
        if (effect->route != ROUTE_NONE) {
            effect->heading += 0x180;
            effect->tilt += 0x40;
        }
        if (effect->route == ROUTE_NONE) {
            effect->angle -= 0x100;
        }
        if (effect->frame < CIRCLE_FRAMES) {
            effect->size += effect->growth;
        }
        if (effect->frame < CIRCLE_FRAMES || effect->route != ROUTE_NONE) {
            effect->frame++;
        }
    }
}

void MagicSetShape(SVECTOR* shape) {
    s32 i;

    for (i = 0; i < SHAPE_VERTICES; i++) {
        g_MagicVertices[i] = shape[i];
    }
}

void MagicSubShape(SVECTOR* from, SVECTOR* to, SVECTOR* change) { GetShapeChange(from, to, change, SHAPE_VERTICES); }

// Bends the clocks from a triangle to a diamond and on to an octagon, then hits the targets.
void MagicUpdateShape(void) {
    MagicHeistEffect* effect;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->frame < 7) {
        if (effect->frame == 1) {
            effect->size = 0;
            effect->growth = 0x1000 / 6;
            MagicSubShape(g_MagicTriangleShape, g_MagicDiamondShape, g_MagicShapeChange);
        }
        MagicSetShape(g_MagicTriangleShape);
    } else {
        if (effect->frame == 7) {
            effect->size = 0;
            effect->growth = 0x1000 / 5;
            MagicSubShape(g_MagicDiamondShape, g_MagicOctagonShape, g_MagicShapeChange);
        }
        MagicSetShape(g_MagicDiamondShape);
    }
    gteMIMefunc(g_MagicVertices, g_MagicShapeChange, SHAPE_VERTICES, effect->size);
    if (effect->frame == CIRCLE_FRAMES) {
        HIT_TARGETS();
        effect->startFrame = EFFECT_DONE;
    }
    effect->size += effect->growth;
    if (effect->size > 0x1000) {
        effect->size = 0x1000;
    }
    effect->frame++;
}

// Another clock like the first one, which starts at a different angle.
#define SPAWN_CLOCK(effect, first, startAngle)                                                                         \
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawClock)];                                               \
    effect->pos = first->pos;                                                                                          \
    effect->heading = effect->angle = effect->spin = effect->tilt = 0;                                                 \
    effect->start = startAngle;                                                                                        \
    effect->radius = first->radius;                                                                                    \
    effect->size = first->size;                                                                                        \
    effect->growth = first->growth;                                                                                    \
    effect->route = ROUTE_NONE

// Four clocks, a quarter turn apart.
void MagicBeginAnimation(void) {
    MagicHeistEffect* first;
    MagicHeistEffect* effect;
    MagicHeistEffect* slots;
    s32 target;
    s32 count;
    s32 i;

    COUNT_TARGETS(i, count, (1 << i) & g_MagicTargets, target);
    g_BattleEffectSlots[g_BattleEffectCursor].startFrame = EFFECT_DONE;
    BattleEffectRegister(MagicUpdateShape);
    slots = g_BattleEffectSlots;
    first = &slots[BattleEffectRegister(MagicDrawClock)];
    if (count == 1) {
        BattleGetPartPosition(target, FIRST_BONE(target), &first->pos);
        first->radius = g_BattleModels[target].collisionRadius + 0xE0;
        if (first->radius > MAX_UNIT_RADIUS) {
            first->radius = MAX_UNIT_RADIUS;
        }
    } else {
        BattleEntityGetCenter(g_MagicTargets, &first->pos);
        first->pos.vy = -0x380;
        first->radius = 0x540;
    }
    first->heading = first->angle = first->spin = first->tilt = 0;
    first->start = 0;
    first->size = 0x400;
    first->growth = 0x100;
    first->route = ROUTE_NONE;
    SPAWN_CLOCK(effect, first, 0x400);
    SPAWN_CLOCK(effect, first, 0x800);
    SPAWN_CLOCK(effect, first, 0xC00);
    MagicSetShape(g_MagicTriangleShape);
}

void MagicStart(s32 targets, s32 unusedCaster) {
    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicBeginAnimation);
    g_MagicTargets = targets;
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targets), SFX_HASTE);
}
