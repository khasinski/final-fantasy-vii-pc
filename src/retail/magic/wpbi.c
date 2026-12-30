//! PSYQ=3.3 CC1=2.6.3
#include "weapon_throw.h"

#ifndef THROW_HIT
#define THROW_HIT 16  // the frame it reaches the target
#define THROW_ARC 500 // how high it goes
#define THROW_ARC_STEP 0x80
#define THROW_FADE 22
#define THROW_FADE_RATE 512
#define THROW_SOUND SFX_SHOTGUN_HIT
#endif

// Thrown in an arc, turning over and over; it bounces off the target in another one.
void MagicDrawThrow(void) {
    MagicThrowEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    MATRIX facing; // unused: only a weapon that does not spin points along its flight
    VECTOR direction;
    VECTOR axis;
    s32 scale;
    s32 height;

    scale = MagicGetRotationAxis(&g_MagicCasterFront, &g_MagicThrowDirection, &axis) / 190 + 1;
    height = (-(rsin(effect->pos.pad) * THROW_ARC) >> 12) * scale;
    rotation.vx = effect->angle;
    rotation.vy = 0;
    rotation.vz = effect->angleZ;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy + height;
    matrix.t[2] = effect->pos.vz;
    SET_THROW_MODEL(matrix, direction, 0);
    DRAW_THROW_MODEL(effect, THROW_FADE, THROW_FADE_RATE);
    if (!g_BattlePaused) {
        MOVE_THROW(effect);
        effect->pos.pad += effect->velocity.pad;
        if (effect->frame == THROW_HIT) {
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
        LAUNCH_THROW(weapon, speed, MagicDrawThrow, THROW_HIT);
        SET_THROW_VELOCITY(weapon, speed);
        weapon->pos.pad = weapon->velocity.pad = THROW_ARC_STEP;
        weapon->angle = weapon->spin = rand() % 200 + 180;
        weapon->angleZ = weapon->spinZ = rand() % 150 + 160;
    }
    UPDATE_THROW_HIT(effect, THROW_HIT + 1, THROW_SOUND);
}

void MagicBeginAnimation(void) { BEGIN_THROW(THROW_VARIANT(0, MagicUpdateThrow)); }
