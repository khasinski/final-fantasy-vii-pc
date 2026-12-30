#ifndef RETAIL_MAGIC_WEAPON_THROW_H
#define RETAIL_MAGIC_WEAPON_THROW_H

#include "effect.h"
#include "draw_model.h"
#include "attack_target.h"
#include "geometry.h"
#include "weapon.h"

// The weapons of the command Throw: of Cloud (wpcu), Barret (wpba), Aerith (wpea), Cid (wpsi), Yuffie (wpyu, with the
// coins of the command Coin), Cait Sith (wpke) and Vincent (wpbi). Those of Tifa and Red XIII cannot be thrown.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos; // pad: the angle along the arc; when it bounces off, the height (wpba) or the speed upwards (wpea)
    SVECTOR velocity; // pad: the change of pos.pad in one frame
    s16 angle;
    s16 spin;
    s16 angleZ;
    s16 spinZ;
    union {
        s16 trail;    // which one it draws, read only in wpsi
        s16 lifetime; // in frames, only in shuriken.c
    } u;
    s16 pad1E;
} HOST_SLOT MagicThrowEffect;

#define THROW_FRAMES 30

extern MagicThrowEffect g_BattleEffectSlots[];
SVECTOR g_MagicTargetPos;
SVECTOR g_MagicCasterPos; // pad: the caster's yaw
VECTOR g_MagicCasterFront;
VECTOR g_MagicThrowDirection;

// Puts the weapon at its place in the world and turns it towards its flight. "matrix" already has its own rotation.
#define PLACE_THROW(matrix, effect, facing, axis)                                                                      \
    matrix.t[0] = effect->pos.vx;                                                                                      \
    matrix.t[1] = effect->pos.vy;                                                                                      \
    matrix.t[2] = effect->pos.vz;                                                                                      \
    MagicRotateAboutAxis(MagicGetRotationAxis(&g_MagicForward, &g_MagicThrowDirection, &axis), &facing, &axis);        \
    MulMatrix2(&facing, &matrix)

// Moves the weapon "back" along its own axis, against the flight (the models point to -Z), and sets the matrices of
// the GTE.
#define SET_THROW_VIEW(matrix, offset, back)                                                                           \
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);                                                                \
    SetRotMatrix(&matrix);                                                                                             \
    offset.vx = 0;                                                                                                     \
    offset.vy = 0;                                                                                                     \
    offset.vz = back;                                                                                                  \
    ApplyMatrixLV(&matrix, &offset, &offset);                                                                          \
    matrix.t[0] += offset.vx;                                                                                          \
    matrix.t[1] += offset.vy;                                                                                          \
    matrix.t[2] += offset.vz;                                                                                          \
    SetTransMatrix(&matrix)

// Starts the description of the weapon.
#define INIT_THROW_MODEL(desc)                                                                                         \
    SET_MODEL_DESC(desc, g_MagicWeaponResource, MODEL_DEPTH_CUE, 0, 0, 0)

#define SET_THROW_MODEL(matrix, offset, back)                                                                          \
    SET_THROW_VIEW(matrix, offset, back);                                                                              \
    INIT_THROW_MODEL(SCRATCH_MODEL)

// Lets the weapon fade from the frame "start" on.
#define FADE_THROW_MODEL(effect, start, rate)                                                                          \
    if (effect->frame >= start) {                                                                                      \
        SCRATCH_MODEL->flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;                                                     \
        SCRATCH_MODEL->color = (effect->frame - start) * rate;                                                         \
    }

#define ADD_THROW_MODEL(desc)                                                                                          \
    SetFarColor(0, 0, 0);                                                                                              \
    g_MagicPrimBuffer = BattleModelAddPrims(desc, g_CurrentDb->ot, 12, g_MagicPrimBuffer)

// Draws the weapon, which fades from the frame "start" on, and ends it.
#define DRAW_THROW_MODEL(effect, start, rate)                                                                          \
    FADE_THROW_MODEL(effect, start, rate)                                                                              \
    ADD_THROW_MODEL(SCRATCH_MODEL);                                                                                    \
    if (effect->frame >= THROW_FRAMES) {                                                                               \
        effect->startFrame = EFFECT_DONE;                                                                              \
    }

#define MOVE_THROW(effect)                                                                                             \
    effect->pos.vx += effect->velocity.vx;                                                                             \
    effect->pos.vy += effect->velocity.vy;                                                                             \
    effect->pos.vz += effect->velocity.vz

#define SET_THROW_DIRECTION(goal)                                                                                      \
    g_MagicThrowDirection.vx = goal.vx - g_MagicCasterPos.vx;                                                          \
    g_MagicThrowDirection.vy = goal.vy - g_MagicCasterPos.vy;                                                          \
    g_MagicThrowDirection.vz = goal.vz - g_MagicCasterPos.vz

// Starts the weapon at the caster. With "speed", the length of its velocity, it needs "frames" to the goal.
#define LAUNCH_THROW_TO(goal, weapon, speed, draw, frames)                                                             \
    SET_THROW_DIRECTION(goal);                                                                                         \
    speed = SquareRoot0(VectorNormal(&g_MagicThrowDirection, &g_MagicThrowDirection)) / frames;                        \
    weapon = &g_BattleEffectSlots[BattleEffectRegister(draw)];                                                         \
    weapon->pos = g_MagicCasterPos

#define LAUNCH_THROW(weapon, speed, draw, frames)                                                                      \
    LAUNCH_THROW_TO(g_MagicTargetPos, weapon, speed, draw, frames)

#define SET_THROW_VELOCITY(weapon, speed)                                                                              \
    weapon->velocity.vx = (speed * g_MagicThrowDirection.vx) >> 12;                                                    \
    weapon->velocity.vy = (speed * g_MagicThrowDirection.vy) >> 12;                                                    \
    weapon->velocity.vz = (speed * g_MagicThrowDirection.vz) >> 12

// Hits the target at the frame "hit" and ends with the weapon.
#define UPDATE_THROW_HIT(effect, hit, sound)                                                                           \
    if (effect->frame == hit) {                                                                                        \
        BattleQueueTargetImpact(g_MagicFirstTarget);                                                                   \
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&g_MagicTargetPos), sound);                       \
    }                                                                                                                  \
    if (effect->frame >= THROW_FRAMES) {                                                                               \
        effect->startFrame = EFFECT_DONE;                                                                              \
    }                                                                                                                  \
    effect->frame++

// Finds the caster, the target and where the caster looks.
#define AIM_THROW(rotation, matrix)                                                                                    \
    BattleGetPartPosition(g_MagicFirstTarget, FIRST_BONE(g_MagicFirstTarget), &g_MagicTargetPos);                      \
    BattleGetPartPosition(g_MagicCaster, FIRST_BONE(g_MagicCaster), &g_MagicCasterPos);                                \
    g_MagicCasterPos.pad = g_BattleModels[g_MagicCaster].rootRot.vy;                                                   \
    rotation.vx = 0;                                                                                                   \
    rotation.vy = g_MagicCasterPos.pad;                                                                                \
    rotation.vz = 0;                                                                                                   \
    RotMatrix(&rotation, &matrix);                                                                                     \
    ApplyMatrixLV(&matrix, &g_MagicForward, &g_MagicCasterFront)

// The body of MagicBeginAnimation: starts the throw that belongs to g_MagicWeaponVariant. "variants" is a row of
// THROW_VARIANT without commas.
#define BEGIN_THROW(variants)                                                                                          \
    MagicThrowEffect* effect = CURRENT_EFFECT;                                                                         \
    SVECTOR rotation;                                                                                                  \
    MATRIX matrix;                                                                                                     \
                                                                                                                       \
    effect->startFrame = EFFECT_DONE;                                                                                  \
    AIM_THROW(rotation, matrix);                                                                                       \
    switch (g_MagicWeaponVariant) { variants }                                                                         \
    effect->u.trail = 0

#define THROW_VARIANT(variant, update)                                                                                 \
    case variant:                                                                                                      \
        effect = &g_BattleEffectSlots[BattleEffectRegister(update)];                                                   \
        break;

#endif
