//! PSYQ=3.3 CC1=2.6.3
#include "world_camera.h"
#include "world_effects.h"
#include "world_model.h"
#include "world_render.h"
#include "world_sprite.h"
#include "world_stream.h"
#include "world_terrain.h"
#include <inline_o.h>

#define MIN(a, b) ((b) < (a) ? (b) : (a))

void InitEffectPool(void) {
    s32 i;

    for (i = 0; i < NUM_SPRITES - 1; i++) {
        g_WorldSpritePool[i].next = &g_WorldSpritePool[i + 1];
    }
    g_WorldSpritePool[i].next = NULL;
    g_WorldFreeSprites = g_WorldSpritePool;
    g_WorldSprites = g_WorldFinishedSprites = g_WorldLastFinishedSprite = NULL;
    g_WorldSpriteTime = 0;
    for (i = 0; i < LEN(g_WorldSmoke); i++) {
        g_WorldSmoke[i].interval = 0;
    }
}

void WorldSpriteCreate(s16 offsetAngle, s16 speedAngle, s16 kind, u8 gravity) {
    MATRIX m;
    SVECTOR rotation;
    VECTOR out;
    WorldSprite* sprite;
    s32 i;

    sprite = g_WorldFreeSprites;
    if (sprite == NULL) {
        return;
    }
    g_WorldFreeSprites = sprite->next;
    sprite->next = g_WorldSprites;
    g_WorldSprites = sprite;

    m.t[0] = m.t[1] = m.t[2] = 0;
    SetTransMatrix(&m);
    rotation.vx = rotation.vz = 0;
    rotation.vy = speedAngle;
    RotMatrix(&rotation, &m);
    SetRotMatrix(&m);
    gte_ldv0(EMITTER_SPEED);
    gte_rt();
    gte_stlvnl(&out);
    sprite->speedX = out.vx;
    sprite->speedY = out.vy;
    sprite->speedZ = out.vz;
    sprite->position = *EMITTER_POSITION;
    rotation.vy = offsetAngle;
    RotMatrix(&rotation, &m);
    SetRotMatrix(&m);
    gte_ldv0(EMITTER_OFFSET);
    gte_rt();
    gte_stlvnl(&out);
    sprite->position.vx = EMITTER_POSITION->vx + out.vx;
    sprite->position.vy = EMITTER_POSITION->vy + out.vy;
    sprite->position.vz = EMITTER_POSITION->vz + out.vz;
    sprite->angle = EMITTER_ANGLE ^ HALF_TURN;
    sprite->gravity = gravity;
    sprite->frame = g_WorldSpriteKinds[kind].frame;
    sprite->flat = g_WorldSpriteKinds[kind].flat;
    sprite->frameTime = g_WorldSpriteFrames[sprite->frame].time & ~FRAME_FIRST;
    HAS_PEAKED(sprite) = 0;
    for (i = 0; i < 2; i++) {
        SetPolyFT4(&sprite->prims[i]);
        sprite->prims[i].r0 = sprite->prims[i].g0 = sprite->prims[i].b0 = sprite->brightness =
            ((g_WorldSpriteFrames[sprite->frame].flags & FRAME_KIND) != FRAME_LIGHT_UP) << 7;
    }
}

// Draws a rectangle around a position. A flat one lies on the ground
void WorldSpriteDraw(POLY_FT4* prim, WorldSpriteFrame* frame, SVECTOR* position, s16 flat) {
    SVECTOR corner;
    SVECTOR v[4];
    VECTOR zero;
    VECTOR out;
    MATRIX m;
    s32 z[3];
    s32 nearest;

    zero.vx = zero.vy = zero.vz = 0;
    TransMatrix(&m, &zero);
    SetTransMatrix(&m);
    corner.vx = -frame->width * 8;
    if (flat) {
        corner.vy = 0;
        corner.vz = -frame->height * 8;
    } else {
        corner.vy = -frame->height * 8;
        corner.vz = 0;
    }
    gte_ldv0(&corner);
    gte_rt();
    gte_stlvnl(&out);
    v[0].vx = out.vx;
    v[0].vy = out.vy;
    v[0].vz = out.vz;
    corner.vx += frame->width * 16;
    gte_ldv0(&corner);
    gte_rt();
    gte_stlvnl(&out);
    v[1].vx = out.vx;
    v[1].vy = out.vy;
    v[1].vz = out.vz;
    if (flat) {
        corner.vz += frame->height * 16;
    } else {
        corner.vy += frame->height * 16;
    }
    gte_ldv0(&corner);
    gte_rt();
    gte_stlvnl(&out);
    v[3].vx = out.vx;
    v[3].vy = out.vy;
    v[3].vz = out.vz;
    corner.vx -= frame->width * 16;
    gte_ldv0(&corner);
    gte_rt();
    gte_stlvnl(&out);
    v[2].vx = out.vx;
    v[2].vy = out.vy;
    v[2].vz = out.vz;
    prim->u0 = prim->u2 = frame->u0;
    prim->u1 = prim->u3 = frame->u1;
    prim->v0 = prim->v1 = frame->v0;
    prim->v2 = prim->v3 = frame->v1;
    prim->clut = frame->clut;
    setTPage(prim, 0, frame->flags, 640, 256);
    setSemiTrans(prim, 1);
    WorldApplyViewMatrix();
    gte_ldv0(position);
    gte_rt();
    gte_stlvnl(&out);
    TransMatrix(&m, &out);
    SetTransMatrix(&m);
    gte_ldv3(&v[0], &v[1], &v[2]);
    gte_rtpt();
    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
    gte_stsz3(&z[0], &z[1], &z[2]);
    z[0] = MIN(z[2], MIN(z[1], z[0]));
    gte_ldv0(&v[3]);
    gte_rtps();
    gte_stsxy(&prim->x3);
    gte_stsz(&z[1]);
    nearest = z[0];
    if (z[1] < nearest) {
        nearest = z[1];
    }
    nearest >>= 4;
    z[0] = nearest;
    if ((u32)nearest < WORLD_OT_SIZE) {
        addPrim(&g_WorldOt[nearest], prim);
    }
}

#define DARKEN(amount)                                                                                                 \
    sprite->brightness -= (amount);                                                                                    \
    if (sprite->brightness < 0) {                                                                                      \
        sprite->brightness = 0;                                                                                        \
    }                                                                                                                  \
    prim->r0 = prim->g0 = prim->b0 = sprite->brightness

void WorldSpritesDraw(void) {
    VECTOR camera;
    SVECTOR position;
    SVECTOR rotation;
    MATRIX flat;
    MATRIX facing;
    MATRIX turned; // computed, but never used
    WorldSprite* sprite;
    s32 dx;
    s32 dy;
    s32 dz;

    rotation.vx = 0;
    rotation.vy = -WorldGetRealCamRot();
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &turned);
    rotation.vx = -WorldGetViewPitch();
    RotMatrixYXZ(&rotation, &facing);
    WorldGetCameraTarget(&camera);
    for (sprite = g_WorldSprites; sprite != NULL; sprite = sprite->next) {
        dx = sprite->position.vx - camera.vx;
        dy = sprite->position.vy - g_WorldCameraTargetHeight;
        dz = sprite->position.vz - camera.vz;
        if (dx > -DRAW_DISTANCE && dx < DRAW_DISTANCE && dz > -DRAW_DISTANCE && dz < DRAW_DISTANCE) {
            position.vx = dx;
            position.vy = dy - WorldGetHorizonCurveDrop(dx, dz);
            position.vz = dz;
            if (sprite->flat) {
                rotation.vx = rotation.vz = 0;
                rotation.vy = sprite->angle;
                RotMatrix(&rotation, &flat);
                SetRotMatrix(&flat);
            } else {
                SetRotMatrix(&facing);
            }
            WorldSpriteDraw(&sprite->prims[WorldGetCurrRenderBufferId()], &g_WorldSpriteFrames[sprite->frame],
                            &position, sprite->flat);
        }
    }
}

// Moves the sprites, changes their frames and collects the finished ones
void WorldSpritesUpdate(void) {
    WorldSprite* sprite;
    WorldSprite* previous;
    WorldSpriteFrame* frame;
    POLY_FT4* prim;
    s32 size;

    previous = NULL;
    sprite = g_WorldSprites;
    while (sprite) {
        prim = &sprite->prims[WorldGetCurrRenderBufferId()];
        sprite->position.vx += sprite->speedX;
        sprite->position.vy += sprite->speedY;
        sprite->position.vz += sprite->speedZ;
        sprite->speedY -= sprite->gravity;
        frame = &g_WorldSpriteFrames[sprite->frame];
        if (frame->flags == 2) {
            prim->r0 = prim->g0 = prim->b0 = --sprite->brightness;
        } else {
            switch (frame->flags & FRAME_KIND) {
            case FRAME_GROW:
                DARKEN(12);
                frame->width = frame->height = frame->height + 16;
                break;
            case FRAME_LIGHT_UP:
                if (HAS_PEAKED(sprite) == 0) {
                    if ((prim->r0 = prim->g0 = prim->b0 = sprite->brightness += 8) >= 0x80) {
                        HAS_PEAKED(sprite) = 1;
                    }
                } else {
                    DARKEN(8);
                }
                break;
            case FRAME_FALL:
                if (HAS_PEAKED(sprite) == 0) {
                    HAS_PEAKED(sprite) = 1;
                    sprite->speedY = 200;
                    sprite->gravity = 30;
                }
                break;
            case FRAME_FADE_FAST:
                DARKEN(16);
                break;
            case FRAME_FADE:
                DARKEN(8);
                break;
            case FRAME_REPEAT:
                size = frame->height;
                frame->width = frame->height = frame->width < 32 ? (frame->width & 15 ? size + 3 : size - 5) : size;
                break;
            }
        }
        if (--sprite->frameTime == 0) {
            if ((sprite->frameTime = g_WorldSpriteFrames[++sprite->frame].time) & FRAME_FIRST) {
                if ((frame->flags & FRAME_KIND) == FRAME_REPEAT) {
                    while (!((sprite->frameTime = g_WorldSpriteFrames[--sprite->frame].time) & FRAME_FIRST)) {
                    }
                    sprite->frameTime &= ~FRAME_FIRST;
                } else {
                    if (previous) {
                        previous->next = sprite->next;
                    } else {
                        g_WorldSprites = sprite->next;
                    }
                    sprite->next = g_WorldFinishedSprites;
                    g_WorldFinishedSprites = sprite;
                    if (g_WorldLastFinishedSprite == NULL) {
                        g_WorldLastFinishedSprite = sprite;
                    }
                    sprite = previous ? previous->next : g_WorldSprites;
                    continue;
                }
            }
        }
        previous = sprite;
        sprite = sprite->next;
    }
    g_WorldSpriteTime++;
}
