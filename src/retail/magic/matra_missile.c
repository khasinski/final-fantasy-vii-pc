//! PSYQ=3.3 CC1=2.6.3
#include "matra.h"
#include "draw_model.h"

void MagicDrawMissile(MagicTubeWork* work);

void MagicDrawBlast(void) {
    MagicMatraEffect* effect = CURRENT_EFFECT;

    g_MagicBlast.frameIndex = effect->frame;
    BattleSetBillboardMatrix(&effect->pos, effect->size, -(effect->size >> 3));
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBlast, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 11) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// One missile: it leaves the caster to a random side in an arc, aims at a random point about its target and homes in
// with a swing, and drags a tube behind it.
void MagicUpdateMissile(void) {
    MagicMatraEffect* effect = CURRENT_EFFECT;
    MagicTubeWork* work = TUBE_WORK;
    MagicMissile* missile = &g_MagicMissiles[effect->pos.vx];
    MagicMatraEffect* child;
    s16 frame = effect->frame;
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
    s32 read;  // or the present swing
    s32 n;
    s32 color;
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
        state = g_MagicOriginSize / 10;
        missile->swing = g_MagicOriginSize + (g_MagicOriginSize >> 1);
        missile->speed = state;
        // fall through
    case MISSILE_SPREAD:
        step.vx = FIXED_MUL(missile->speed, missile->side.vx);
        step.vy = FIXED_MUL(missile->speed, missile->side.vy);
        step.vz = FIXED_MUL(missile->speed, missile->side.vz);
        missile->pos.vx += step.vx;
        missile->pos.vy += step.vy;
        missile->pos.vz += step.vz;
        read = FIXED_MUL(rsin((frame + 1) * 170), missile->swing);
        head.vx = missile->pos.vx + FIXED_MUL(read, -missile->direction.vx);
        head.vy = missile->pos.vy + FIXED_MUL(read, -missile->direction.vy);
        head.vz = missile->pos.vz + FIXED_MUL(read, -missile->direction.vz);
        moved = 1;
        if (frame == 11) {
            missile->state = MISSILE_AIM;
        }
        break;
    case MISSILE_AIM:
        missile->state = MISSILE_HOME;
        missile->speed = 603;
        missile->acceleration = rand() % 14 + 16;
        missile->swingGrowth = rand() % 12 + 12;
        missile->missed = 0;
        missile->aim.vx = missile->goal.vx - missile->pos.vx;
        missile->aim.vy = missile->goal.vy - missile->pos.vy;
        missile->aim.vz = missile->goal.vz - missile->pos.vz;
        missile->distance = VectorNormal(&missile->aim, &missile->aim);
        write = MagicGetRotationAxis(&missile->direction, &missile->aim, &axis);
        MagicRotateAboutAxis(write, &matrix, &axis);
        ApplyMatrixLV(&matrix, &missile->side, &missile->side);
        missile->swing = write * 2 + (write >> 1);
        missile->side.pad = 0x1000 / (rand() % 8 + 10);
        missile->direction.pad = missile->side.pad;
        missile->aim.pad = rand() % 8 + 6;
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
        axis.vx = missile->goal.vx - missile->pos.vx;
        axis.vy = missile->goal.vy - missile->pos.vy;
        axis.vz = missile->goal.vz - missile->pos.vz;
        write = VectorNormal(&axis, &axis);
        if (write < missile->reach || missile->distance < write) {
            missile->state = MISSILE_HIT;
            missile->hit = head;
        }
        missile->distance = write;
        break;
    case MISSILE_HIT:
        missile->state = MISSILE_FADE;
        missile->speed = frame;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBlast)];
        if (effect->pos.vy) {
            // Original bug: takes the pan before the position is set
            BattleAkaoCommand(AKAO_PLAY_SLOT1, BattlePositionToStereoPan(&child->pos), SFX_BLAST);
        }
        child->pos = missile->hit;
        child->size = (missile->goal.pad << 12) / 300;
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
        missile->state = MISSILE_FREE;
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

    color = 0xC0C0C;
    i = missile->read;
    work->to = missile->trail[i];
    work->from = work->to;
    work->base.word = work->color.word = color;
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
        if (i == moved && missile->state < MISSILE_HIT) {
            MagicDrawMissile(work);
        }
        write++;
        i++;
    }
    if (frame >= 55) {
        effect->startFrame = EFFECT_DONE;
        missile->state = MISSILE_FREE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// Adds the four sides between the last two rings of corners.
void MagicAddTube(MagicTubeWork* work, s32 step, s32 steps, s32 reverse) {
    POLY_G4* poly;
    s32 near;
    s32 far;
    s32 otz;
    s32 i;

    if (reverse) {
        near = work->lastColor.word;
        far = work->color.word;
    } else {
        gte_SetFarColor(0x60, 0x60, 0x60);
        i = (0x1000 / steps) * step;
        gte_ldrgb(&work->base.rgb);
        gte_lddp(i);
        gte_dpcs();
        gte_strgb(&work->color.rgb);
        near = work->color.word;
        far = work->lastColor.word;
    }
    poly = g_MagicPrimBuffer;
    otz = (work->lastOtz + work->otz) >> 3;
    for (i = 0; i < 4; i++) {
        PRIM_WORD(poly->x0) = work->screen[i];
        PRIM_WORD(poly->x1) = work->screen[(i + 1) & 3];
        PRIM_WORD(poly->x2) = work->lastScreen[i];
        PRIM_WORD(poly->x3) = work->lastScreen[(i + 1) & 3];
        PRIM_WORD(poly->r0) = near;
        PRIM_WORD(poly->r1) = near;
        PRIM_WORD(poly->r2) = far;
        PRIM_WORD(poly->r3) = far;
        setlen(poly, 8);
        poly->code = PRIM_POLY_G4 | PRIM_TRANS;
        addPrim(&g_CurrentDb->ot[otz], poly);
        poly++;
    }
    g_MagicPrimBuffer = poly;
}

#define TUBE_SET_MATRIX(matrix)                                                                                        \
    gte_SetRotMatrix(matrix);                                                                                          \
    gte_SetTransMatrix(matrix)
#include "matra_tube.h"

// The missile itself, ahead of its trail.
void MagicDrawMissile(MagicTubeWork* work) {
    VECTOR scale;
    s32 length = SquareRoot0(work->length) >> 2;

    work->matrix.t[0] += FIXED_MUL(length, work->direction.vx);
    work->matrix.t[1] += FIXED_MUL(length, work->direction.vy);
    work->matrix.t[2] += FIXED_MUL(length, work->direction.vz);
    scale.vx = scale.vy = scale.vz = g_MagicMissileSize;
    ScaleMatrix(&work->matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &work->matrix, &work->view);
    gte_SetRotMatrix(&work->view);
    gte_SetTransMatrix(&work->view);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicMissileModel, MODEL_DEPTH_CUE, 0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
}
