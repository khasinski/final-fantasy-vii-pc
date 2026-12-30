//! PSYQ=3.3 CC1=2.6.3
#include "world_actor.h"
#include "world_camera.h"
#include "world_chunk.h"
#include "world_effects.h"
#include "world_model.h"
#include "world_savemap.h"
#include "world_sprite.h"
#include "world_terrain.h"
#include <inline_o.h>

#define CHOCOBO_TRACK_TERRAINS 0x01110701 // where its feet throw up dust or snow, a bit for each terrain

// Smoke, dust, footprints and splashes behind an actor
void WorldActorStartSprites(WorldActor* actor, s32 isMoving) {
    VECTOR out;
    SVECTOR rotation;
    MATRIX m;
    s32 angle;
    s32 terrain;
    s32 heading;
    s32 roll;
    s32 jet;
    s32 smoke;
    s32 kind;

    angle = actor->angle + (s16)actor->turn;
    EMITTER_ANGLE = angle;
    terrain = TERRAIN(actor->walkmesh);
    *EMITTER_POSITION = actor->previous;
    EMITTER_SPEED->vx = EMITTER_SPEED->vy = EMITTER_SPEED->vz = 0;
    EMITTER_OFFSET->vx = EMITTER_OFFSET->vy = EMITTER_OFFSET->vz = 0;
    if (actor->model == MODEL_HIGHWIND) {
        if (isMoving && WorldIsHighwindRefitted() && WorldGetBoarding() >= 0 &&
            DISTANCE(actor->pos.vx, actor->previous.vx) + DISTANCE(actor->pos.vz, actor->previous.vz) > 100) {
            jet = g_WorldSpriteTime % 3;
            smoke = g_WorldSpriteTime % 6;
            roll = WorldGetCameraRoll();
            *EMITTER_POSITION = actor->pos;
            heading = angle + roll * 4;
            EMITTER_OFFSET->vx = 300;
            EMITTER_OFFSET->vy = 400 - (roll < 0 ? 0 : roll);
            EMITTER_OFFSET->vz = -90;
            WorldSpriteCreate(heading, 0, roll * 4 < 200 ? SPRITE_SIDE_ENGINE + jet : SPRITE_SIDE_ENGINE_MIRRORED + jet,
                              0);
            WorldSpriteCreate(heading, 0, SPRITE_ENGINE_SMOKE + smoke, 0);
            EMITTER_OFFSET->vx = -300;
            EMITTER_OFFSET->vy = (roll > 0 ? 0 : roll) + 400;
            WorldSpriteCreate(heading, 0,
                              roll * 4 > -200 ? SPRITE_SIDE_ENGINE_MIRRORED + jet : SPRITE_SIDE_ENGINE + jet, 0);
            WorldSpriteCreate(heading, 0, SPRITE_ENGINE_SMOKE + smoke, 0);
            EMITTER_OFFSET->vx = 0;
            EMITTER_OFFSET->vy = 300;
            EMITTER_OFFSET->vz = -300;
            WorldSpriteCreate(heading, 0, SPRITE_REAR_ENGINE + jet, 0);
            WorldSpriteCreate(heading, 0, SPRITE_ENGINE_SMOKE + smoke, 0);
        }
        if (terrain >= TERRAIN_SEA && terrain <= TERRAIN_MARSH && actor->pos.vy < actor->ground + 1000 &&
            actor->frame % 3 == 0) {
            EMITTER_OFFSET->vx = EMITTER_OFFSET->vy = EMITTER_OFFSET->vz = 0;
            EMITTER_SPEED->vx = (actor->pos.vx - actor->previous.vx) >> 1;
            EMITTER_SPEED->vy = 50;
            EMITTER_SPEED->vz = (actor->pos.vz - actor->previous.vz) >> 1;
            if (abs(EMITTER_SPEED->vx) + abs(EMITTER_SPEED->vz) > 25) {
                EMITTER_POSITION->vx -= EMITTER_SPEED->vx * 4;
                EMITTER_POSITION->vy = actor->ground;
                EMITTER_POSITION->vz -= EMITTER_SPEED->vz * 4;
                WorldSpriteCreate(0, HALF_TURN - 0x100, SPRITE_WASH, 0);
                WorldSpriteCreate(0, HALF_TURN + 0x100, SPRITE_WASH_MIRRORED, 0);
            }
        }
    } else if (isMoving && WorldModelIsChocobo(actor->model) && (actor->frame == 2 || actor->frame == 14) &&
               IS_ONE_OF(terrain, CHOCOBO_TRACK_TERRAINS)) {
        EMITTER_SPEED->vx = actor->pos.vx - actor->previous.vx;
        EMITTER_SPEED->vy = 100;
        EMITTER_SPEED->vz = actor->pos.vz - actor->previous.vz;
        EMITTER_POSITION->vx -= EMITTER_SPEED->vx;
        EMITTER_POSITION->vy += 100;
        EMITTER_POSITION->vz -= EMITTER_SPEED->vz;
        WorldSpriteCreate(0, HALF_TURN, terrain == TERRAIN_SNOW ? SPRITE_CHOCOBO_SNOW : SPRITE_CHOCOBO_DUST, 50);
    } else if (terrain == TERRAIN_SNOW && WorldGetMapId() != WORLD_MAP_SNOW && isMoving) {
        if (WorldIsModelIdInMask(CHARACTER_MASK, actor->model) && (actor->frame == 1 || actor->frame == 8)) {
            EMITTER_OFFSET->vz = 40;
            WorldSpriteCreate(actor->frame >> 3 ? angle + FULL_TURN / 4 : angle + FULL_TURN * 3 / 4, 0,
                              actor->frame >> 3 ? SPRITE_FOOTPRINT : SPRITE_FOOTPRINT_OTHER, 0);
        } else if (WorldModelIsChocobo(actor->model) && (actor->frame == 1 || actor->frame == 13)) {
            EMITTER_OFFSET->vz = 120;
            WorldSpriteCreate(actor->frame >> 3 ? angle + FULL_TURN * 3 / 4 : angle + FULL_TURN / 4, 0,
                              SPRITE_CHOCOBO_FOOTPRINT, 0);
        }
    } else if (WorldIsModelIdInMask(CHARACTER_MASK, actor->model) &&
               ((terrain & 0xF) == TERRAIN_DESERT || // or TERRAIN_QUICKSAND
                terrain == TERRAIN_QUICKSAND_EDGE) &&
               (actor->frame == 1 || actor->frame == 8)) {
        EMITTER_SPEED->vx = 0;
        EMITTER_SPEED->vy = 20;
        EMITTER_SPEED->vz = 0;
        WorldSpriteCreate(0, 0, SPRITE_DESERT_DUST, 0);
    } else if (WorldIsModelIdInMask(1 << MODEL_TINY_BRONCO, actor->model) && !WorldPlayerIsFlying()) {
        if (isMoving && actor->frame % 3 == 0) {
            EMITTER_OFFSET->vx = 400;
            WorldSpriteCreate(angle, 0, SPRITE_BRONCO_WAKE, 0);
            EMITTER_OFFSET->vx = -500;
            WorldSpriteCreate(angle, 0, SPRITE_BRONCO_WAKE, 0);
        }
    } else if (isMoving && (WorldIsModelIdInMask(CHARACTER_MASK, actor->model) || WorldModelIsChocobo(actor->model)) &&
               (terrain == TERRAIN_FOREST || terrain == TERRAIN_JUNGLE) && actor->frame % 3 == 0) {
        EMITTER_POSITION->vy += 300;
        WorldSpriteCreate(angle, 0, SPRITE_FOREST, 0);
    } else if (WorldIsModelIdInMask(CHARACTER_MASK, actor->model) && terrain == TERRAIN_MARSH) {
        if (isMoving && (actor->frame == 1 || actor->frame == 8)) {
            EMITTER_SPEED->vx = actor->pos.vx - actor->previous.vx;
            EMITTER_SPEED->vz = actor->pos.vz - actor->previous.vz;
            WorldSpriteCreate(0, HALF_TURN, SPRITE_MARSH, 0);
        }
    } else if (isMoving && WorldModelIsChocobo(actor->model) && terrain >= TERRAIN_SEA && terrain <= TERRAIN_MARSH &&
               (actor->frame == 1 || actor->frame == 13)) {
        EMITTER_OFFSET->vz = -100;
        WorldSpriteCreate(angle, 0, SPRITE_CHOCOBO_SPLASH, 0);
    } else if (isMoving && actor->model == MODEL_BUGGY) {
        if ((terrain == TERRAIN_FOREST || terrain == TERRAIN_JUNGLE) && actor->frame % 3 == 0) {
            EMITTER_POSITION->vy += 300;
            WorldSpriteCreate(0, 0, SPRITE_BUGGY_FOREST, 0);
        } else if (actor->frame % 3 == 0) {
            kind = terrain == TERRAIN_FORD ? SPRITE_BUGGY_SPLASH : SPRITE_BUGGY_DUST;
            EMITTER_SPEED->vy = 20;
            EMITTER_OFFSET->vy = 100;
            EMITTER_OFFSET->vz = -300;
            EMITTER_OFFSET->vx = 150;
            m.t[0] = m.t[1] = m.t[2] = 0;
            SetTransMatrix(&m);
            m.m[0][0] = m.m[1][1] = m.m[2][2] = 0x1000;
            m.m[0][1] = m.m[0][2] = m.m[1][0] = m.m[1][2] = m.m[2][0] = m.m[2][1] = 0;
            WorldGetBuggyTilt(&rotation);
            RotMatrixY(angle, &m);
            RotMatrixX(rotation.vx, &m);
            RotMatrixZ(rotation.vz, &m);
            SetRotMatrix(&m);
            gte_ldv0(EMITTER_OFFSET);
            gte_rt();
            gte_stlvnl(&out);
            EMITTER_OFFSET->vx = out.vx;
            EMITTER_OFFSET->vy = out.vy;
            EMITTER_OFFSET->vz = out.vz;
            WorldSpriteCreate(0, 0, kind, 10);
            SetRotMatrix(&m);
            EMITTER_OFFSET->vx = -150;
            EMITTER_OFFSET->vy = 100;
            EMITTER_OFFSET->vz = -300;
            gte_ldv0(EMITTER_OFFSET);
            gte_rt();
            gte_stlvnl(&out);
            EMITTER_OFFSET->vx = out.vx;
            EMITTER_OFFSET->vy = out.vy;
            EMITTER_OFFSET->vz = out.vz;
            WorldSpriteCreate(0, 0, kind, 10);
        }
#ifdef RETAIL_JP // here the bubbles do not depend on the model
    } else if (isMoving && WorldGetMapId() == WORLD_MAP_UNDERWATER && (actor->frame & 7) == 0) {
        EMITTER_OFFSET->vy = 200;
        EMITTER_OFFSET->vz = -400;
        EMITTER_SPEED->vy = 50;
        WorldSpriteCreate(angle, angle, SPRITE_BUBBLES, 0);
    } else if (isMoving && actor->model == MODEL_SUBMARINE && WorldGetMapId() == WORLD_MAP_OVERWORLD) {
        EMITTER_OFFSET->vy = 240;
        EMITTER_OFFSET->vz = -500;
        WorldSpriteCreate(angle, 0, SPRITE_SUBMARINE_WAKE + (g_WorldSpriteTime & 3), 0);
    } else if (isMoving && actor->model == MODEL_CARGO_SHIP && (actor->frame & 3) == 0) {
        EMITTER_OFFSET->vz = -700;
        WorldSpriteCreate(angle, 0, SPRITE_SHIP_WAKE, 0);
#else
    } else if (isMoving) {
        if (actor->model == MODEL_SUBMARINE) {
            if (WorldGetMapId() == WORLD_MAP_UNDERWATER && (actor->frame & 7) == 0) {
                EMITTER_OFFSET->vy = 200;
                EMITTER_OFFSET->vz = -400;
                EMITTER_SPEED->vy = 50;
                WorldSpriteCreate(angle, angle, SPRITE_BUBBLES, 0);
            } else if (WorldGetMapId() == WORLD_MAP_OVERWORLD) {
                EMITTER_OFFSET->vy = 240;
                EMITTER_OFFSET->vz = -500;
                WorldSpriteCreate(angle, 0, SPRITE_SUBMARINE_WAKE + (g_WorldSpriteTime & 3), 0);
            }
        } else if (actor->model == MODEL_EMERALD_WEAPON && (actor->frame & 0xF) == 0) {
            EMITTER_OFFSET->vx = 600;
            EMITTER_OFFSET->vy = 1000;
            EMITTER_OFFSET->vz = -400;
            EMITTER_SPEED->vy = 50;
            WorldSpriteCreate(angle, angle, SPRITE_BUBBLES, 0);
            EMITTER_OFFSET->vx = -600;
            EMITTER_OFFSET->vy = 1000;
            EMITTER_OFFSET->vz = -400;
            EMITTER_SPEED->vy = 50;
            WorldSpriteCreate(angle, angle, SPRITE_BUBBLES, 0);
        } else if (actor->model == MODEL_CARGO_SHIP && (actor->frame & 3) == 0) {
            EMITTER_OFFSET->vz = -700;
            WorldSpriteCreate(angle, 0, SPRITE_SHIP_WAKE, 0);
        }
#endif
    }
}
