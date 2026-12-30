//! PSYQ=3.3 CC1=2.6.3
#include "nanntoka.h"

// Moves the stars and draws each as a line back towards the point it came from, but not in its first frames.
void MagicAddStars(MagicSceneWork* work, s32 frame) {
    LINE_G2* line;
    s32 length;
    s32 half; // of the frame number; also the height of the trail
    u32 color;
    s32 i;

    work->matrix.m[0][0] = work->matrix.m[1][1] = work->matrix.m[2][2] = 0x1000;
    work->matrix.m[0][1] = work->matrix.m[0][2] = work->matrix.m[1][0] = work->matrix.m[1][2] = work->matrix.m[2][0] =
        work->matrix.m[2][1] = 0;
    work->matrix.t[0] = work->matrix.t[1] = work->matrix.t[2] = 0;
    work->vertices[3].vx = STAR_X;
    work->vertices[3].vy = STAR_Y;
    work->vertices[3].vz = STAR_Z;
    SetRotMatrix(&work->matrix);
    SetTransMatrix(&work->matrix);
    line = g_MagicPrimBuffer;
    for (i = 0; i < STAR_COUNT; i++) {
        if (g_MagicStars[i].frame == 0) {
            continue;
        }
        g_BattleTrianglesTested++; // counts the stars in flight here
        if (g_MagicStars[i].frame < STAR_HIDDEN_FRAMES) {
            if (!g_BattlePaused) {
                g_MagicStars[i].x += g_MagicStars[i].speedX;
                g_MagicStars[i].y += g_MagicStars[i].speedY;
                g_MagicStars[i].z += g_MagicStars[i].speedZ;
                g_MagicStars[i].frame++;
            }
            continue;
        }
        work->vertices[0] = *(SVECTOR*)&g_MagicStars[i]; // x, y, z and the frame at once
        work->distance.vx = work->vertices[3].vx - work->vertices[0].vx;
        work->distance.vy = work->vertices[3].vy - work->vertices[0].vy;
        work->distance.vz = work->vertices[3].vz - work->vertices[0].vz;
        gte_ldv0(&work->vertices[0]);
        gte_rtps();
        length = g_MagicStars[i].length;
        work->vertices[1].vx = work->vertices[0].vx + ((length * work->distance.vx) >> 12);
        half = (length * work->distance.vy) >> 12;
        work->vertices[1].vy = work->vertices[0].vy + half;
        work->vertices[1].vz = work->vertices[0].vz + ((length * work->distance.vz) >> 12);
        gte_stsxy(&line->x0);
        gte_stflg(&work->flag);
        if ((u16)(line->x0 + 40) > 400 || (u16)(line->y0 + 40) > 240 || (work->flag & GTE_CLIP_FLAGS)) {
            g_MagicStars[i].frame = 0;
            continue;
        }
        gte_ldv0(&work->vertices[1]);
        gte_rtps();
        color = PRIM_WORD(g_MagicStars[i].color);
        PRIM_WORD(line->r1) = 0x10304;
        PRIM_WORD(line->r0) = color;
        if (!g_BattlePaused) {
            g_MagicStars[i].x += g_MagicStars[i].speedX;
            g_MagicStars[i].y += g_MagicStars[i].speedY;
            g_MagicStars[i].z += g_MagicStars[i].speedZ;
            half = frame >> 1;
            length += (length >> 5) + half;
            g_MagicStars[i].speedZ = g_MagicStars[i].speedZ + (g_MagicStars[i].speedZ >> 2) - half;
        }
        g_MagicStars[i].length = length;
        gte_stsxy(&line->x1);
        setlen(line, 4);
        setcode(line, PRIM_LINE_G2 | PRIM_TRANS);
        addPrim(&g_CurrentDb->ot[4092], line);
        g_BattleTrianglesDrawn++; // and those that were drawn
        line++;
    }
    g_MagicPrimBuffer = line;
}

// Lets new stars start, more, longer and faster ones the later it is.
void MagicUpdateStars(void) {
    MagicSceneEffect* effect = &CURRENT_EFFECT->scene;
    MagicSceneWork* work = SCENE_WORK;
    s32 range;
    s32 spread;
    s32 count;
    s32 length;
    s32 speed;
    s32 star;
    s32 i;
    s32 j;

    MagicAddStars(SCENE_WORK, effect->frame);
    if (g_BattlePaused) {
        return;
    }
    if (effect->frame >= 30 && effect->frame < 216) {
        if (effect->frame < 100) {
            count = 7;
            length = effect->frame;
        } else if (effect->frame < 140) {
            count = 10;
            length = effect->frame * 4;
        } else if (effect->frame < 160) {
            count = 14;
            length = effect->frame * 8;
        } else {
            count = 18;
            length = effect->frame * 17;
        }
        for (i = 0; i < count; i++) {
            for (j = 0, star = -1; j < STAR_COUNT; j++) {
                if (g_MagicStars[j].frame == 0) {
                    star = j;
                    break;
                }
            }
            if (star < 0) {
                break;
            }
            g_MagicStars[star].x = STAR_X;
            g_MagicStars[star].y = STAR_Y;
            g_MagicStars[star].z = STAR_Z;
            g_MagicStars[star].frame = 1;
            range = 5460;
            work->distance.vx = rand() % range - 2730;
            work->distance.vy = rand() % range - 2730;
            work->distance.vz = -(rand() % 4096);
            VectorNormal(&work->distance, &work->distance);
            spread = rand() % 170 + 100;
            speed = effect->frame + (effect->frame >> 1);
            speed += spread;
            g_MagicStars[star].speedX = (speed * work->distance.vx) >> 12;
            g_MagicStars[star].speedY = (speed * work->distance.vy) >> 12;
            g_MagicStars[star].speedZ = (speed * work->distance.vz) >> 12;
            g_MagicStars[star].length = length;
            g_MagicStars[star].color.r = (work->distance.vx & 0x3F) + 72;
            g_MagicStars[star].color.g = (work->distance.vy & 0x3F) + 74;
            g_MagicStars[star].color.b = (work->distance.vz & 0x3F) + 68;
        }
    }
    if (effect->frame >= RETURN_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

// All entries are free.
void MagicClearStars(void) {
    s32 i;

    for (i = 0; i < STAR_ROOM; i++) {
        g_MagicStars[i].frame = 0;
    }
}
