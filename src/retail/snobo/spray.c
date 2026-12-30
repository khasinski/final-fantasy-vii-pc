//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "snow.h"
#include "prims.h"
#include <libgpu.h>
#include <inline_o.h>

#define SNOW_SPRAY_COUNT 8

// Snow thrown up by the board. It would drift away from the rider while it grows and fades, but nothing draws or moves
// it: see SnowDrawSpray.
typedef struct {
    /* 0x00 */ s32 active;
    /* 0x04 */ s16 x;
    /* 0x06 */ s16 y;
    /* 0x08 */ s16 z;
    /* 0x0A */ s16 bottom; // the lower edge on the screen, below the projected point
    /* 0x0C */ s16 vx;
    /* 0x0E */ s16 vy;
    /* 0x10 */ s16 vz;
    /* 0x12 */ s16 pad12;
    /* 0x14 */ s16 level;
    /* 0x16 */ s16 fade;
    /* 0x18 */ s16 width;
    /* 0x1A */ s16 widthStep;
    /* 0x1C */ s16 height;
    /* 0x1E */ s16 heightStep;
} SnowSpray;

// POLY_FT4 with its fields joined into words.
typedef struct {
    /* 0x00 */ OT_TYPE tag;
    /* 0x04 */ u32 colorCode;
    /* 0x08 */ u32 xy0;
    /* 0x0C */ u32 uvClut;
    /* 0x10 */ u32 xy1;
    /* 0x14 */ u32 uvPage;
    /* 0x18 */ u32 xy2;
    /* 0x1C */ u32 uv2;
    /* 0x20 */ u32 xy3;
    /* 0x24 */ u32 uv3;
} SnowSprayQuad;

#define SNOW_UV(u, v) ((u16)(((v) << 8) | (u)))

SnowSpray g_SnowSprays[SNOW_SPRAY_COUNT];
s16 g_SnowNextSpray;
u16 g_SnowWakeFrame = 0;

void SnowClearSpray(void) {
    SnowSpray* slot;
    s32 i;

    g_SnowNextSpray = 0;
    slot = g_SnowSprays;
    for (i = LEN(g_SnowSprays) - 1; i != -1; --i) {
        slot->active = 0;
        slot++;
    }
}

void SnowSpawnSpray(SnowRider* rider) {
    s32 idx;
    s32 attempts;
    SnowSpray* slot;
    s32 scale;
    s32 vy;

    if (rider->speed < 128) {
        return;
    }

    idx = g_SnowNextSpray;
    attempts = SNOW_SPRAY_COUNT;
    while (g_SnowSprays[idx].active && --attempts) {
        idx = (idx + 1) & (SNOW_SPRAY_COUNT - 1);
    }

    slot = &g_SnowSprays[idx];
    slot->active = 1;
    g_SnowNextSpray = (idx + 1) & (SNOW_SPRAY_COUNT - 1);

    scale = (SNOW_RIDER_GRAVITY(rider) >> 12) + 128;
    if (scale > 240) {
        scale = 240;
    }
    slot->level = scale;
    slot->fade = 16;
    slot->width = 16;
    slot->widthStep = (rider->speed >> 8) + (SNOW_RIDER_GRAVITY(rider) >> 16);
    slot->height = 16;
    slot->heightStep = (rider->speed >> 7) + (SNOW_RIDER_GRAVITY(rider) >> 16);

    slot->vx = -(rider->velocity.vx >> 14);
    vy = -(rider->speed >> 7);
    slot->vy = (vy * 3) / 2;
    slot->vz = -(rider->velocity.vz >> 14);
    slot->x = 0;
    slot->y = 0;
    slot->z = 0;
    slot->bottom = 8;
}

#if !defined(SNOW_SECOND_COURSE) || defined(RETAIL_JP)
// Draws the clouds of snow around the rider and moves them on, unless the game is paused. No code of
// the module calls it.
void SnowDrawSpray(SnowRider* rider, MATRIX* camera, SnowWork* work, s32 moving) {
    SnowSpray* slot;
    SnowSprayQuad* quad;
    s32 i;

    work->matrix = *camera;
    work->matrix2.m[0][0] = 0x1000;
    work->matrix2.m[0][1] = 0;
    work->matrix2.m[0][2] = 0;
    work->matrix2.m[1][0] = 0;
    work->matrix2.m[1][1] = 0x1000;
    work->matrix2.m[1][2] = 0;
    work->matrix2.m[2][0] = 0;
    work->matrix2.m[2][1] = 0;
    work->matrix2.m[2][2] = 0x1000;
    work->matrix2.t[0] = (rider->position.vx >> 12) - g_SnowViewOrigin.x;
    work->matrix2.t[1] = (rider->position.vy >> 12) - g_SnowViewOrigin.y;
    work->matrix2.t[2] = (rider->position.vz >> 12) - g_SnowViewOrigin.z;
    CompMatrix(&work->matrix, &work->matrix2, &work->matrix2);
    SetRotMatrix(&work->matrix2);
    SetTransMatrix(&work->matrix2);
    slot = g_SnowSprays;
    quad = (SnowSprayQuad*)g_SnowPrim;
    for (i = LEN(g_SnowSprays) - 1; i != -1; slot++, --i) {
        s16 left;
        s16 right;
        s16 top;
        s16 bottom;
        s32 y;

        if (!slot->active) {
            continue;
        }
        gte_ldv0(&slot->x);
        gte_rtps();
        gte_stsxy(&work->words[1].screen);
        gte_stszotz(&work->words[0].value);
        left = work->words[1].screen.vx - slot->width;
        right = work->words[1].screen.vx + slot->width;
        y = work->words[1].screen.vy;
        bottom = y + slot->bottom;
        top = bottom - slot->height;
        if (top < -120 || bottom > 120) {
            slot->active = 0;
            continue;
        }
        quad->xy0 = SNOW_PAIR(left, top);
        quad->xy1 = SNOW_PAIR(right, top);
        quad->xy2 = SNOW_PAIR(left, bottom);
        quad->xy3 = SNOW_PAIR(right, bottom);
        SNOW_SET_TAG(quad, 9);
        quad->colorCode = 0x2E000000 | (slot->level << 16) | (slot->level << 8) | slot->level;
        quad->uvClut = 0x78C08000;
        quad->uvPage = (getTPage(0, 1, 0x140, 0x100) << 16) | 0x801F;
        quad->uv2 = 0x8F00;
        quad->uv3 = 0x8F1F;
        addPrim(&g_SnowOt[1], quad);
        quad++;
        if (moving) {
            slot->level -= slot->fade;
            if (slot->level < 8) {
                slot->active = 0;
                continue;
            }
            slot->x += slot->vx;
            slot->y += slot->vy;
            slot->z += slot->vz;
            slot->width += slot->widthStep;
            slot->height += slot->heightStep;
            slot->bottom += 4;
        }
    }
    g_SnowPrim = (u8*)quad;
}
#endif

// Draws the cloud of snow at the board. It gets lighter with the speed and is gone once the rider is in the air.
void SnowDrawWake(SnowRider* rider, MATRIX* camera, SnowWork* work, s32 moving) {
    SnowSprayQuad* quad;
    s32 level;
    s32 x;
    s32 y; // on the screen, then in the texture page
    s32 row;
    s16 left;
    s16 right;
    s16 top;
    s16 bottom;

#ifdef SNOW_SECOND_COURSE
#ifdef RETAIL_JP
    if (g_SnowTimeTrial) {
        return;
    }
#endif
    if (g_SnowCourse->flags[g_SnowSegment] & SNOW_SEGMENT_NO_SPRAY) {
        return;
    }
#endif
    if (moving) {
        g_SnowWakeFrame++;
    }
    if (rider->airborneTicks >= 3) {
        return;
    }
#ifndef SNOW_SECOND_COURSE
    if (g_SnowSurfaceType & SNOW_SURFACE_NO_SPRAY) {
        return;
    }
#endif
    quad = (SnowSprayQuad*)g_SnowPrim;
    SNOW_SET_TAG(quad, 9);
    level = rider->speed >> 3;
    if ((u32)level > 240) {
        level = 240;
    }
    quad->colorCode = 0x2E000000 | (level << 16) | (level << 8) | level;
    work->local.vx = (rider->position.vx >> 12) - g_SnowViewOrigin.x;
    work->local.vy = (rider->position.vy >> 12) - g_SnowViewOrigin.y;
    work->local.vz = (rider->position.vz >> 12) - g_SnowViewOrigin.z;
    ApplyMatrix(camera, &work->local, (VECTOR*)work->matrix.t);
    work->matrix.t[0] += camera->t[0];
    work->matrix.t[1] += camera->t[1];
    work->matrix.t[2] += camera->t[2];
    SetTransMatrix(&work->matrix);
    work->local.vx = work->local.vy = work->local.vz = 0;
    gte_ldv0(&work->local);
    gte_rtps();
    gte_stsxy(&work->words[0].screen);
    gte_stszotz(&work->words[1].value);
    x = work->words[0].screen.vx;
    y = work->words[0].screen.vy;
    left = x - 32;
    right = x + 32;
    top = y - 40;
    bottom = y + 24;
    y = ((g_SnowWakeFrame << 4) & 0x60) + 0x80; // four pictures, one above the other
    quad->xy0 = SNOW_PAIR(left, top);
    quad->xy1 = SNOW_PAIR(right, top);
    quad->xy2 = SNOW_PAIR(left, bottom);
    quad->xy3 = SNOW_PAIR(right, bottom);
    row = SNOW_UV(0, y);
    quad->uvClut = row | 0x78C00000;
    quad->uvPage = row | ((getTPage(0, 1, 0x140, 0x100) << 16) | 31);
    quad->uv2 = SNOW_UV(0, y + 31);
    quad->uv3 = SNOW_UV(31, y + 31);
#ifdef SNOW_SECOND_COURSE
    addPrim(&g_SnowOt[1], quad);
#else
    AddPrim(&g_SnowOt[1], quad);
#endif
    g_SnowPrim = (u8*)(quad + 1);
}
