//! PSYQ=3.3 CC1=2.6.3
#include "weapon_throw.h"

// Straight at the target, where it sticks and fades.
void MagicDrawThrow(void) {
    MagicThrowEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    MATRIX facing;
    VECTOR direction;
    VECTOR axis;

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    PLACE_THROW(matrix, effect, facing, axis);
    SET_THROW_MODEL(matrix, direction, 380);
    DRAW_THROW_MODEL(effect, 22, 512);
    if (!g_BattlePaused) {
        if (effect->frame < 4) {
            MOVE_THROW(effect);
        }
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
        LAUNCH_THROW(weapon, speed, MagicDrawThrow, 4);
        SET_THROW_VELOCITY(weapon, speed);
    }
    UPDATE_THROW_HIT(effect, 4, SFX_SWORD_HIT);
}

void MagicBeginAnimation(void) { BEGIN_THROW(THROW_VARIANT(0, MagicUpdateThrow)); }
