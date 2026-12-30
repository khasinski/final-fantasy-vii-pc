//! PSYQ=3.3 CC1=2.6.3
#include "weapon_throw.h"

// Yuffie's weapons: thrown straight through the target, thrown and caught again, thrown to hit the target
// as a shower of copies. The last variant are the coins of the command Coin, spread over all the targets.

enum { COINS_THROW, COINS_SHUFFLE, COINS_DONE };

s32 g_MagicTargetCount;
MagicShotTarget g_MagicCoinTargets[NUM_ENEMY];
s32 g_MagicCoinOrder[NUM_ENEMY];
s32 g_MagicCoinIndex;
s32 g_MagicCoinState;
s32 g_MagicCoinHits; // for each target

void MagicDrawThrow(void) {
    MagicThrowEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    MATRIX facing;
    VECTOR offset;
    VECTOR axis;

    rotation.vx = 0;
    rotation.vy = effect->angle;
    rotation.vz = -0x400;
    RotMatrixYXZ(&rotation, &matrix);
    PLACE_THROW(matrix, effect, facing, axis);
    SET_THROW_MODEL(matrix, offset, 0);
    DRAW_THROW_MODEL(effect, 22, 512);
    if (!g_BattlePaused) {
        MOVE_THROW(effect);
        effect->angle += effect->spin;
        effect->frame++;
    }
}

// Comes back half way through.
void MagicDrawReturn(void) {
    MagicThrowEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    MATRIX facing;
    VECTOR offset;
    VECTOR axis;

    rotation.vx = 0;
    rotation.vy = effect->angle;
    rotation.vz = -0x400;
    RotMatrixYXZ(&rotation, &matrix);
    PLACE_THROW(matrix, effect, facing, axis);
    SET_THROW_MODEL(matrix, offset, 0);
    ADD_THROW_MODEL(SCRATCH_MODEL);
    if (effect->frame >= 24) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->frame < 12) {
            MOVE_THROW(effect);
            effect->angle += effect->spin;
        } else if (effect->frame < 24) {
            effect->pos.vx -= effect->velocity.vx;
            effect->pos.vy -= effect->velocity.vy;
            effect->pos.vz -= effect->velocity.vz;
            effect->angle += effect->spin;
        }
        if (effect->frame == 6) {
            BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&g_MagicTargetPos), SFX_SHURIKEN_HIT);
        }
        effect->frame++;
    }
}

void MagicDrawLaunch(void) {
    MagicThrowEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    MATRIX facing;
    VECTOR offset;
    VECTOR axis;

    rotation.vx = effect->angle;
    rotation.vy = 0;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    PLACE_THROW(matrix, effect, facing, axis);
    SET_THROW_MODEL(matrix, offset, 0);
    FADE_THROW_MODEL(effect, 2, 512);
    ADD_THROW_MODEL(SCRATCH_MODEL);
    if (effect->frame >= 4) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        MOVE_THROW(effect);
        effect->angle += effect->spin;
        effect->frame++;
    }
}

// One of the shower: flies into the target and sticks there until all of them fade together.
void MagicDrawShower(void) {
    MagicThrowEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    MATRIX facing;
    VECTOR offset;
    VECTOR axis;
    ModelRenderDesc* blade;

    rotation.vx = effect->angle;
    rotation.vy = 0;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    PLACE_THROW(matrix, effect, facing, axis);
    SET_THROW_VIEW(matrix, offset, 0);
    blade = SCRATCH_MODEL;
    INIT_THROW_MODEL(blade);
    if (effect->frame < 4) {
        blade->flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
        blade->color = 0x1000 - effect->frame * 1024;
    } else if (effect->frame >= effect->u.lifetime - 4) {
        blade->flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
        blade->color = (effect->frame - (effect->u.lifetime - 4)) * 1024;
    }
    ADD_THROW_MODEL(blade);
    if (effect->frame >= effect->u.lifetime) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->frame < 4) {
            MOVE_THROW(effect);
            effect->angle += effect->spin;
        }
        if (effect->frame == 4) {
            BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&g_MagicTargetPos), SFX_SHURIKEN_HIT);
        }
        effect->frame++;
    }
}

void MagicDrawCoin(void) {
    MagicThrowEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    MATRIX facing;
    VECTOR scale;
    VECTOR offset;
    VECTOR axis;

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0x400;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    offset.vx = effect->velocity.vx;
    offset.vy = effect->velocity.vy;
    offset.vz = effect->velocity.vz;
    VectorNormal(&offset, &offset);
    MagicRotateAboutAxis(MagicGetRotationAxis(&g_MagicForward, &offset, &axis), &facing, &axis);
    MulMatrix2(&facing, &matrix);
    scale.vx = scale.vy = scale.vz = 0xCCC;
    ScaleMatrix(&matrix, &scale);
    SET_THROW_MODEL(matrix, offset, 0);
    FADE_THROW_MODEL(effect, 6, 1024);
    ADD_THROW_MODEL(SCRATCH_MODEL);
    if (effect->frame >= 10) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->frame < 4) {
            MOVE_THROW(effect);
        }
        effect->frame++;
    }
}

void MagicUpdateThrow(void) {
    MagicThrowEffect* effect = CURRENT_EFFECT;
    MagicThrowEffect* child;
    VECTOR direction; // unused: the throw keeps its direction in g_MagicThrowDirection
    s32 speed;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        LAUNCH_THROW(child, speed, MagicDrawThrow, 6);
        SET_THROW_VELOCITY(child, speed);
        child->angle = 0;
        child->spin = 700;
    }
    UPDATE_THROW_HIT(effect, 7, SFX_SHURIKEN_HIT);
}

void MagicUpdateReturn(void) {
    MagicThrowEffect* effect = CURRENT_EFFECT;
    MagicThrowEffect* child;
    VECTOR direction; // unused: the throw keeps its direction in g_MagicThrowDirection
    s32 speed;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        LAUNCH_THROW(child, speed, MagicDrawReturn, 4);
        SET_THROW_VELOCITY(child, speed);
        child->angle = 0;
        child->spin = 700;
    }
    UPDATE_THROW_HIT(effect, 20, SFX_SHURIKEN_HIT);
}

void MagicUpdateShower(void) {
    MagicThrowEffect* effect = CURRENT_EFFECT;
    MagicThrowEffect* child;
    VECTOR direction; // unused: the throw keeps its direction in g_MagicThrowDirection
    s32 speed;
    s32 radius; // of the target, then a component of the velocity

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        SET_THROW_DIRECTION(g_MagicTargetPos);
        VectorNormal(&g_MagicThrowDirection, &g_MagicThrowDirection);
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawLaunch)];
        child->pos = g_MagicCasterPos;
        SET_THROW_VELOCITY(child, 300);
        child->angle = 0;
        child->spin = 700;
    }
    if (effect->frame >= 7 && effect->frame < 14) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawShower)];
        child->pos = g_MagicTargetPos;
        radius = g_BattleModels[g_MagicFirstTarget].collisionRadius;
        child->pos.vx += rand() % (radius * 2) - radius;
        child->pos.vy += rand() % (radius * 2) - radius;
        child->pos.vz += rand() % (radius * 2) - radius;
        speed = rand() % 150 + 300;
        radius = (speed * g_MagicThrowDirection.vx) >> 12;
        child->velocity.vx = radius;
        child->pos.vx -= radius * 4;
        radius = (speed * g_MagicThrowDirection.vy) >> 12;
        child->velocity.vy = radius;
        child->pos.vy -= radius * 4;
        radius = (speed * g_MagicThrowDirection.vz) >> 12;
        child->velocity.vz = radius;
        child->pos.vz -= radius * 4;
        child->angle = rand() % 200 + 300;
        child->spin = rand() % 300 + 400;
        child->u.lifetime = 29 - effect->frame;
    }
    UPDATE_THROW_HIT(effect, 26, SFX_SHURIKEN_CRIT);
}

// Two coins a frame, each round of them over the targets in a new random order.
void MagicUpdateCoins(void) {
    MagicThrowEffect* effect = CURRENT_EFFECT;
    MagicThrowEffect* child;
    SVECTOR pos;
    s32 radius;
    s32 value; // radius of a target, or the place to swap with
    s32 speed; // also the number of targets done
    s32 count; // of the targets, or one of them
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        for (count = 0, i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((1 << i) & g_MagicTargetMask) {
                g_MagicCoinTargets[count].target = i;
                BattleGetPartPosition(i, FIRST_BONE(i), &g_MagicCoinTargets[count].pos);
                value = g_BattleModels[i].collisionRadius;
                if (value > 1200) {
                    value = 1200;
                }
                g_MagicCoinTargets[count].pos.pad = value;
                g_MagicCoinTargets[count].shots = 0;
                count++;
            }
        }
        g_MagicTargetCount = count;
        g_MagicCoinState = COINS_SHUFFLE;
        g_MagicCoinHits = 24 / count;
        BattleAkaoCommand(AKAO_PLAY_SOUND, AKAO_PAN_CENTER, 0x2A0);
    }
    if (g_MagicCoinState == COINS_SHUFFLE) {
        switch (g_MagicTargetCount) {
        case 1:
            g_MagicCoinOrder[0] = 0;
            break;
        case 0:
            break;
        case 2:
            i = rand() % 2;
            g_MagicCoinOrder[0] = i;
            g_MagicCoinOrder[1] = (i + 1) & 1;
            break;
        default:
            for (i = 0; i < g_MagicTargetCount; i++) {
                g_MagicCoinOrder[i] = i;
            }
            for (i = 0; i < g_MagicTargetCount; i++) {
                count = g_MagicTargetCount - i;
                if (count < 2) {
                    break;
                }
                value = rand() % count + i;
                count = g_MagicCoinOrder[i];
                g_MagicCoinOrder[i] = g_MagicCoinOrder[value];
                g_MagicCoinOrder[value] = count;
            }
            break;
        }
        g_MagicCoinState = COINS_THROW;
        g_MagicCoinIndex = 0;
    }
    i = 0;
    if (g_MagicCoinState == COINS_THROW) {
        count = g_MagicCoinOrder[g_MagicCoinIndex];
        radius = g_MagicCoinTargets[count].pos.pad;
        for (; i < 2; i++) {
            g_MagicCoinTargets[count].shots++;
            if (g_MagicCoinTargets[count].shots > g_MagicCoinHits) {
                break;
            }
            pos = g_MagicCoinTargets[count].pos;
            pos.vx += rand() % (radius * 2) - radius;
            pos.vy += rand() % (radius * 2) - radius;
            pos.vz += rand() % (radius * 2) - radius;
            LAUNCH_THROW_TO(pos, child, speed, MagicDrawCoin, 4);
            SET_THROW_VELOCITY(child, speed);
            child->u.lifetime = THROW_FRAMES - effect->frame; // not read: MagicDrawCoin ends at frame 10
        }
        if (++g_MagicCoinIndex >= g_MagicTargetCount) {
            for (speed = 0, i = 0; i < g_MagicTargetCount; i++) {
                if (g_MagicCoinTargets[i].shots >= g_MagicCoinHits) {
                    speed++;
                }
            }
            if (speed >= g_MagicTargetCount) {
                g_MagicCoinState = COINS_DONE;
            } else {
                g_MagicCoinState = COINS_SHUFFLE;
            }
        }
    }
    if (effect->frame == 25) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((1 << i) & g_MagicTargetMask) {
                BattleQueueTargetImpact(i);
            }
        }
    }
    if (effect->frame >= THROW_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicBeginAnimation(void) {
    // clang-format off
    BEGIN_THROW(
        THROW_VARIANT(0, MagicUpdateThrow)
        THROW_VARIANT(1, MagicUpdateReturn)
        THROW_VARIANT(2, MagicUpdateShower)
        THROW_VARIANT(3, MagicUpdateCoins)
    );
    // clang-format on
}
