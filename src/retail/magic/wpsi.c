//! PSYQ=3.3 CC1=2.6.3
#include "wpsi.h"

// Thrown in an arc.
void MagicDrawArcThrow(void) {
    MagicThrowEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    MATRIX facing;
    VECTOR direction; // then the offset of the model
    VECTOR axis;
    s32 scale;
    s32 height;

    scale = MagicGetRotationAxis(&g_MagicCasterFront, &g_MagicThrowDirection, &axis) / 190 + 1;
    height = (-(rsin(effect->pos.pad) * 300) >> 12) * scale;
    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy + height;
    matrix.t[2] = effect->pos.vz;
    direction.vx = matrix.t[0] - g_MagicThrowLastPos.vx;
    direction.vy = matrix.t[1] - g_MagicThrowLastPos.vy;
    direction.vz = matrix.t[2] - g_MagicThrowLastPos.vz;
    VectorNormal(&direction, &direction);
    MagicRotateAboutAxis(MagicGetRotationAxis(&g_MagicForward, &direction, &axis), &facing, &axis);
    MulMatrix2(&facing, &matrix);
    if (!g_BattlePaused && effect->frame < 10) {
        g_MagicThrowLastPos.vx = matrix.t[0];
        g_MagicThrowLastPos.vy = matrix.t[1];
        g_MagicThrowLastPos.vz = matrix.t[2];
    }
    SET_THROW_MODEL(matrix, direction, 420);
    DRAW_THROW_MODEL(effect, 22, 512);
    if (!g_BattlePaused) {
        if (effect->frame < 10) {
            MOVE_THROW(effect);
            effect->pos.pad += effect->velocity.pad;
        }
        effect->frame++;
    }
}

// Thrown straight at the target, where it stays.
void MagicDrawThrow(void) {
    MagicThrowEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    MATRIX facing;
    VECTOR offset;
    VECTOR axis;

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    PLACE_THROW(matrix, effect, facing, axis);
    SET_THROW_MODEL(matrix, offset, 420);
    DRAW_THROW_MODEL(effect, 22, 512);
    if (!g_BattlePaused) {
        if (effect->frame < 5) {
            MOVE_THROW(effect);
        }
        effect->frame++;
    }
}

// Thrown through the target, with the trails behind it.
void MagicDrawPiercingThrow(void) {
    MagicThrowEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    MATRIX facing;
    VECTOR offset;
    VECTOR axis;

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    PLACE_THROW(matrix, effect, facing, axis);
    SET_THROW_MODEL(matrix, offset, 420);
    DRAW_THROW_MODEL(effect, 12, 227);
    if (!g_BattlePaused) {
        MOVE_THROW(effect);
        g_MagicThrowLastPos = g_MagicThrowPos;
        g_MagicThrowPos = effect->pos;
        effect->frame++;
    }
}

void MagicUpdateArcThrow(void) {
    MagicThrowEffect* effect = CURRENT_EFFECT;
    MagicThrowEffect* weapon;
    s32 speed;
    VECTOR direction; // unused: the throw keeps its direction in g_MagicThrowDirection

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        LAUNCH_THROW(weapon, speed, MagicDrawArcThrow, 10);
        SET_THROW_VELOCITY(weapon, speed);
        weapon->pos.pad = weapon->velocity.pad = 0xCC;
        g_MagicThrowLastPos.vx = weapon->pos.vx - weapon->velocity.vx;
        g_MagicThrowLastPos.vy = weapon->pos.vy - weapon->velocity.vy;
        g_MagicThrowLastPos.vz = weapon->pos.vz - weapon->velocity.vz;
    }
    UPDATE_THROW_HIT(effect, 11, SFX_SPEAR_HIT);
}

void MagicUpdateThrow(void) {
    MagicThrowEffect* effect = CURRENT_EFFECT;
    MagicThrowEffect* weapon;
    s32 speed;
    VECTOR direction; // unused: the throw keeps its direction in g_MagicThrowDirection

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        LAUNCH_THROW(weapon, speed, MagicDrawThrow, 5);
        SET_THROW_VELOCITY(weapon, speed);
    }
    UPDATE_THROW_HIT(effect, 5, SFX_SPEAR_HIT);
}

#define SET_TRAIL_STYLE(n, start)                                                                                      \
    g_MagicTrailStyles[n].farColor.r = 0x80;                                                                           \
    g_MagicTrailStyles[n].farColor.g = 0x80;                                                                           \
    g_MagicTrailStyles[n].farColor.b = 0x80;                                                                           \
    g_MagicTrailStyles[n].color.r = 4;                                                                                 \
    g_MagicTrailStyles[n].color.g = 4;                                                                                 \
    g_MagicTrailStyles[n].color.b = 4;                                                                                 \
    g_MagicTrailStyles[n].angle = start;                                                                               \
    g_MagicTrailStyles[n].spin = -300;                                                                                 \
    g_MagicTrailStyles[n].twist = 0x60;                                                                                \
    g_MagicTrailStyles[n].height = 0;                                                                                  \
    g_MagicTrailStyles[n].heightStep = -0x20;                                                                          \
    g_MagicTrailStyles[n].width = 8;                                                                                   \
    g_MagicTrailStyles[n].widthStep = 8;                                                                               \
    g_MagicTrailStyles[n].reach = -400

void MagicUpdatePiercingThrow(void) {
    MagicThrowEffect* effect = CURRENT_EFFECT;
    MagicThrowEffect* child;
    s32 value;        // the speed, then the number of a trail
    VECTOR direction; // unused: the throw keeps its direction in g_MagicThrowDirection

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        SET_THROW_DIRECTION(g_MagicTargetPos);
        value = SquareRoot0(VectorNormal(&g_MagicThrowDirection, &g_MagicThrowDirection)) * 3 / 7;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPiercingThrow)];
        child->pos = g_MagicCasterPos;
        SET_THROW_VELOCITY(child, value);
        g_MagicThrowPos = child->pos;
        g_MagicThrowLastPos.vx = child->pos.vx - child->velocity.vx;
        g_MagicThrowLastPos.vy = child->pos.vy - child->velocity.vy;
        g_MagicThrowLastPos.vz = child->pos.vz - child->velocity.vz;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawTrail)];
        value = 0;
        child->u.trail = value;
        SET_TRAIL_STYLE(0, 0);
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawTrail)];
        value = 1;
        child->u.trail = value;
        SET_TRAIL_STYLE(1, 0x800);
    }
    UPDATE_THROW_HIT(effect, 6, SFX_SPEAR_HIT);
}

void MagicBeginAnimation(void) {
    // clang-format off
    BEGIN_THROW(
        THROW_VARIANT(0, MagicUpdateArcThrow)
        THROW_VARIANT(1, MagicUpdateThrow)
        THROW_VARIANT(2, MagicUpdatePiercingThrow)
    );
    // clang-format on
    MagicClearTrails();
}
