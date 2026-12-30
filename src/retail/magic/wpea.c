//! PSYQ=3.3 CC1=2.6.3
#include "weapon_throw.h"

// Flies straight at the target, sticks in it and fades.
void MagicDrawStab(void) {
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
    SET_THROW_MODEL(matrix, offset, 380);
    DRAW_THROW_MODEL(effect, 22, 512);
    if (!g_BattlePaused) {
        if (effect->frame < 6) {
            MOVE_THROW(effect);
        }
        effect->frame++;
    }
}

// Spins level through the air; from the target on it flies ever faster upwards.
void MagicDrawSpinningThrow(void) {
    MagicThrowEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    MATRIX facing;
    VECTOR offset;
    VECTOR axis;

    rotation.vx = 0;
    rotation.vy = effect->angle;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    PLACE_THROW(matrix, effect, facing, axis);
    SET_THROW_MODEL(matrix, offset, 0);
    DRAW_THROW_MODEL(effect, 6, 170);
    if (!g_BattlePaused) {
        MOVE_THROW(effect);
        if (effect->frame >= 5) {
            effect->pos.vy += effect->pos.pad;
            effect->pos.pad += effect->pos.pad >> 1;
        }
        effect->angle += effect->spin;
        effect->frame++;
    }
}

void MagicUpdateStab(void) {
    MagicThrowEffect* effect = CURRENT_EFFECT;
    MagicThrowEffect* weapon;
    VECTOR direction; // unused: the throw keeps its direction in g_MagicThrowDirection
    s32 speed;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        LAUNCH_THROW(weapon, speed, MagicDrawStab, 6);
        SET_THROW_VELOCITY(weapon, speed);
    }
    UPDATE_THROW_HIT(effect, 6, SFX_ROD_HIT);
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
        LAUNCH_THROW(weapon, speed, MagicDrawSpinningThrow, 5);
        weapon->pos.pad = -12;
        SET_THROW_VELOCITY(weapon, speed);
        weapon->angle = 0;
        weapon->spin = 800;
    }
    UPDATE_THROW_HIT(effect, 5, SFX_ROD_HIT);
}

void MagicBeginAnimation(void) {
    BEGIN_THROW(THROW_VARIANT(0, MagicUpdateStab) THROW_VARIANT(1, MagicUpdateSpinningThrow));
}
