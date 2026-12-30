//! PSYQ=3.3 CC1=2.6.3
#include "weapon_throw.h"

SVECTOR g_MagicThrowLastPos;

// Thrown point first in an arc; it bounces up from the target.
void MagicDrawThrow(void) {
    MagicThrowEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    MATRIX facing;
    VECTOR direction;
    VECTOR axis;
    s32 scale;
    s32 height;

    if (effect->frame < 12) {
        scale = MagicGetRotationAxis(&g_MagicCasterFront, &g_MagicThrowDirection, &axis) / 190 + 1;
        height = (-(rsin(effect->pos.pad) * 400) >> 12) * scale;
    } else {
        // A bug: in frame 12 this is still the angle, and the weapon is drawn far below the target.
        height = effect->pos.pad;
    }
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
    if (!g_BattlePaused) {
        g_MagicThrowLastPos.vx = matrix.t[0];
        g_MagicThrowLastPos.vy = matrix.t[1];
        g_MagicThrowLastPos.vz = matrix.t[2];
    }
    SET_THROW_MODEL(matrix, direction, 80);
    DRAW_THROW_MODEL(effect, 24, 682);
    if (!g_BattlePaused) {
        MOVE_THROW(effect);
        effect->pos.pad += effect->velocity.pad;
        if (effect->frame == 12) {
            effect->pos.pad = 0;
            effect->velocity.pad = -(rand() % 30 + 60);
        }
        effect->frame++;
    }
}

// Thrown in an arc, turning over and over; it bounces off the target in another one.
void MagicDrawSpinningThrow(void) {
    MagicThrowEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    MATRIX facing; // unused: only a weapon that does not spin points along its flight
    VECTOR direction;
    VECTOR axis;
    s32 scale;
    s32 height;

    scale = MagicGetRotationAxis(&g_MagicCasterFront, &g_MagicThrowDirection, &axis) / 190 + 1;
    height = (-(rsin(effect->pos.pad) * 600) >> 12) * scale;
    rotation.vx = effect->angle;
    rotation.vy = 0;
    rotation.vz = effect->angleZ;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy + height;
    matrix.t[2] = effect->pos.vz;
    SET_THROW_MODEL(matrix, direction, 80);
    DRAW_THROW_MODEL(effect, 24, 682);
    if (!g_BattlePaused) {
        MOVE_THROW(effect);
        effect->pos.pad += effect->velocity.pad;
        if (effect->frame == 18) {
            effect->pos.pad = 0;
        }
        effect->angle += effect->spin;
        effect->angleZ += effect->spinZ;
        effect->frame++;
    }
}

void MagicUpdateThrow(void) {
    MagicThrowEffect* effect = CURRENT_EFFECT;
    MagicThrowEffect* weapon;
    VECTOR direction; // unused: the throw keeps its direction in g_MagicThrowDirection
    s32 speed;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        LAUNCH_THROW(weapon, speed, MagicDrawThrow, 12);
        SET_THROW_VELOCITY(weapon, speed);
        weapon->pos.pad = weapon->velocity.pad = 0xAA;
        g_MagicThrowLastPos.vx = weapon->pos.vx - weapon->velocity.vx;
        g_MagicThrowLastPos.vy = weapon->pos.vy - weapon->velocity.vy;
        g_MagicThrowLastPos.vz = weapon->pos.vz - weapon->velocity.vz;
    }
    UPDATE_THROW_HIT(effect, 13, SFX_CANNON_HIT);
}

void MagicUpdateSpinningThrow(void) {
    MagicThrowEffect* effect = CURRENT_EFFECT;
    MagicThrowEffect* weapon;
    VECTOR direction; // unused: the throw keeps its direction in g_MagicThrowDirection
    s32 speed;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        LAUNCH_THROW(weapon, speed, MagicDrawSpinningThrow, 18);
        SET_THROW_VELOCITY(weapon, speed);
        weapon->pos.pad = weapon->velocity.pad = 0x71;
        weapon->angle = weapon->spin = rand() % 200 + 180;
        weapon->angleZ = weapon->spinZ = rand() % 150 + 160;
    }
    UPDATE_THROW_HIT(effect, 18, SFX_CANNON_HIT);
}

void MagicBeginAnimation(void) {
    BEGIN_THROW(THROW_VARIANT(0, MagicUpdateThrow) THROW_VARIANT(1, MagicUpdateSpinningThrow));
}
