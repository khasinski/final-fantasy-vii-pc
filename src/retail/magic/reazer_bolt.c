//! PSYQ=3.3 CC1=2.6.3
#include "reazer.h"

// One bolt of light: it leaves the caster in an arc, aims at a random point about the target and homes in with a swing,
// and drags a tube behind it.
void MagicUpdateBolt(void) {
    MagicMatraEffect* effect = CURRENT_EFFECT;
    MagicTubeWork* work = TUBE_WORK;
    MagicMissile* missile = &g_MagicMissiles[effect->pos.vx];
    s16 frame = effect->frame;
    MagicMatraEffect* child;
    SVECTOR step;
    SVECTOR unused; // the original reserves this space
    SVECTOR head;
    SVECTOR unused2; // the original reserves this space
    VECTOR axis;
    VECTOR unused3; // the original reserves this space
    MATRIX matrix;
    s16 state;
    s32 moved; // then the number of pieces of the tube
    s32 write; // or an angle, or a distance
    s32 read;  // or the present swing, or a lot
    s32 n;
    s32 i;

    if (g_BattlePaused) {
        state = MISSILE_PAUSED;
    } else {
        state = missile->state;
    }
    moved = 0;
    switch (state) {
    case MISSILE_LAUNCH:
        missile->state = MISSILE_SPREAD;
        missile->speed = g_MagicOriginSize / 8;
        missile->swing = g_MagicOriginSize + (g_MagicOriginSize >> 1);
        // fall through
    case MISSILE_SPREAD:
        step.vx = FIXED_MUL(missile->speed, missile->side.vx);
        step.vy = FIXED_MUL(missile->speed, missile->side.vy);
        step.vz = FIXED_MUL(missile->speed, missile->side.vz);
        missile->pos.vx += step.vx;
        missile->pos.vy += step.vy;
        missile->pos.vz += step.vz;
        read = FIXED_MUL(rsin((frame + 1) * 256), missile->swing);
        head.vx = missile->pos.vx + FIXED_MUL(read, -missile->direction.vx);
        head.vy = missile->pos.vy + FIXED_MUL(read, -missile->direction.vy);
        head.vz = missile->pos.vz + FIXED_MUL(read, -missile->direction.vz);
        moved = 1;
        if (frame == 7) {
            missile->state = MISSILE_AIM;
        }
        break;
    case MISSILE_AIM:
        missile->state = MISSILE_HOME;
        missile->speed = 507;
        missile->acceleration = rand() % 14 + 12;
        missile->swingGrowth = rand() % 8 + 8;
        missile->missed = 0;
        missile->aim.vx = missile->goal.vx - missile->pos.vx;
        missile->aim.vy = missile->goal.vy - missile->pos.vy;
        missile->aim.vz = missile->goal.vz - missile->pos.vz;
        missile->distance = VectorNormal(&missile->aim, &missile->aim);
        write = MagicGetRotationAxis(&missile->direction, &missile->aim, &axis);
        MagicRotateAboutAxis(write, &matrix, &axis);
        ApplyMatrixLV(&matrix, &missile->side, &missile->side);
        missile->swing = write * 2 + (write >> 1) + rand() % 64;
        missile->side.pad = 0x1000 / (rand() % 8 + 10);
        missile->direction.pad = missile->side.pad;
        missile->aim.pad = rand() % 8 + 4;
        // fall through
    case MISSILE_HOME:
        step.vx = FIXED_MUL(missile->speed, missile->aim.vx);
        step.vy = FIXED_MUL(missile->speed, missile->aim.vy);
        step.vz = FIXED_MUL(missile->speed, missile->aim.vz);
        missile->pos.vx += step.vx;
        missile->pos.vy += step.vy;
        missile->pos.vz += step.vz;
        read = FIXED_MUL(rsin(missile->direction.pad), missile->swing);
        head.vx = missile->pos.vx + FIXED_MUL(read, missile->side.vx);
        head.vy = missile->pos.vy + FIXED_MUL(read, missile->side.vy);
        head.vz = missile->pos.vz + FIXED_MUL(read, missile->side.vz);
        moved = 1;
        missile->speed += missile->acceleration;
        missile->swing += missile->swingGrowth;
        missile->direction.pad += missile->side.pad;
        missile->side.pad -= missile->aim.pad;
        if (missile->missed) {
            missile->missed++;
            if (missile->missed >= 12) {
                missile->state = MISSILE_HIT;
            }
            break;
        }
        axis.vx = missile->goal.vx - missile->pos.vx;
        axis.vy = missile->goal.vy - missile->pos.vy;
        axis.vz = missile->goal.vz - missile->pos.vz;
        write = VectorNormal(&axis, &axis);
        if (write < missile->reach || missile->distance < write) {
            g_MagicHitCount++;
            // Some bolts fly on past the goal for 11 frames, faster, and end without a blast: one in 16 and at most
            // four, or one in four without a limit when the caster is the target.
            if (g_MagicMissCount < 4) {
                if (g_MagicTarget == g_MagicCaster) {
                    read = rand() % 4;
                    g_MagicMissCount = 0;
                } else {
                    read = rand() % 16;
                }
                if (read == 2) {
                    missile->missed = 1;
                    g_MagicMissCount++;
                    missile->acceleration *= 2;
                    break;
                }
            }
            missile->state = MISSILE_HIT;
            missile->hit = head;
        }
        missile->distance = write;
        break;
    case MISSILE_HIT:
        missile->state = MISSILE_FADE;
        missile->speed = frame;
        if (missile->missed == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBlast)];
            child->pos = missile->hit;
            child->size = (missile->goal.pad << 12) / 300;
            if (g_MagicHitCount % 3 == 1) {
                BattleAkaoCommand(AKAO_PLAY_SLOT1, BattlePositionToStereoPan(&child->pos), SFX_BLAST);
            }
        }
        // fall through
    case MISSILE_FADE:
        read = missile->read;
        missile->trail[read++].pad = 0;
        if (read >= MISSILE_TRAIL) {
            read = 0;
        }
        if (read == missile->write) {
            missile->state = MISSILE_END;
        }
        missile->read = read;
        break;
    case MISSILE_END:
        effect->startFrame = EFFECT_DONE;
        break;
    }
    if (moved) {
        write = missile->write;
        read = missile->read;
        missile->trail[write] = head;
        missile->trail[write++].pad = 1;
        if (write >= MISSILE_TRAIL) {
            write = 0;
        }
        if (write == read) {
            missile->trail[write].pad = 0;
            read = write + 1;
            if (read >= MISSILE_TRAIL) {
                read = 0;
            }
        }
        missile->write = write;
        missile->read = read;
    }

    i = missile->read;
    work->to = missile->trail[i];
    work->from = work->to;
    work->base.word = work->color.word = 0x10;
    work->from.vx -= 100;
    work->from.vy -= 100;
    work->from.vz -= 100;
    MagicProjectTube(work, 12, 0);
    write = i;
    for (moved = 0;; moved++) {
        if (write >= MISSILE_TRAIL) {
            write = 0;
        }
        read = write + 1;
        if (read >= MISSILE_TRAIL) {
            read = 0;
        }
        if (missile->trail[read].pad == 0) {
            break;
        }
        write++;
    }
    write = i;
    i = 1;
    while (1) {
        if (write >= MISSILE_TRAIL) {
            write = 0;
        }
        read = write + 1;
        if (read >= MISSILE_TRAIL) {
            read = 0;
        }
        if (missile->trail[read].pad == 0) {
            break;
        }
        work->from = missile->trail[write];
        work->to = missile->trail[read];
        for (n = 0; n < 4; n++) {
            work->lastScreen[n] = work->screen[n];
        }
        work->lastOtz = work->otz;
        work->lastColor = work->color;
        MagicProjectTube(work, 48, 0);
        MagicAddTube(work, i, moved, 0);
        if (i == moved) {
            for (n = 0; n < 4; n++) {
                work->lastScreen[n] = work->screen[n];
            }
            work->lastOtz = work->otz;
            MagicProjectTube(work, 26, 1);
            MagicAddTube(work, i, moved, 1);
        }
        write++;
        i++;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}
