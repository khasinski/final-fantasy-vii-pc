//! PSYQ=3.3 CC1=2.6.3
#include "world_actor.h"
#include "world_camera.h"
#include "world_chunk.h"
#include "world_effects.h"
#include "world_math.h"
#include "world_model.h"
#include "world_render.h"
#include "world_stream.h"
#include "world_terrain.h"
#include <inline_o.h>

// None of those where the feet are hidden: water, forests and the marsh
#define TERRAINS_WITH_SHADOW 0x311B6F05

void WorldMoveActiveEntity(s32 dx, s32 dz) {
    if ((g_WorldActiveActor != NULL) && ((dx != 0) || (dz != 0))) {
        g_WorldActiveActor->pos.vx += dx;
        g_WorldActiveActor->pos.vz += dz;
        if (g_WorldActiveActor->pos.vx < 0) {
            g_WorldActiveActor->pos.vx += WORLD_WIDTH;
        }
        if (g_WorldActiveActor->pos.vx > WORLD_WIDTH - 1) {
            g_WorldActiveActor->pos.vx -= WORLD_WIDTH;
        }
        if (g_WorldActiveActor->pos.vz < 0) {
            g_WorldActiveActor->pos.vz += WORLD_HEIGHT;
        }
        if (g_WorldActiveActor->pos.vz > WORLD_HEIGHT - 1) {
            g_WorldActiveActor->pos.vz -= WORLD_HEIGHT;
        }
        g_WorldActiveActor->flags |= ACTOR_MOVED;
    }
}

void WorldPlayerSetTilt(s16 tilt, s16 turn, s16 roll) {
    g_WorldPlayerTilt = tilt;
    g_WorldPlayerTurn = turn;
    g_WorldPlayerRoll = roll;
}

// How much lower a place beyond the fog distance is drawn, as if the world were round.
// x and z are from the camera target
s32 WorldGetHorizonCurveDrop(s32 x, s32 z) {
    SVECTOR position = {0, 0, 0, 0};
    s32 depth;
    s32 screen;
    s16 screenX;

    WorldSetTranslationVectorInViewSpace(&position);
    position.vx = x;
    position.vy = 0;
    position.vz = z;
    gte_ldv0(&position);
    gte_rtps();
    gte_stszotz(&depth);
    gte_stsxy2(&screen);
    screenX = screen;
    depth -= WorldGetFogDistance();
    depth = depth > 0 ? ((depth * depth) >> 12) + ((screenX * screenX) >> 10) : 0;
    return depth >> 2;
}

// The buggy has other animations in the shallow water, and one for each way between
s32 WorldGetBuggyMoveAnimationId(u8* frame) {
    s32 previous;
    s32 terrain;

    previous = g_WorldBuggyAnimation;
    terrain = WorldGetPcEntityTerrainId();
    switch (g_WorldBuggyAnimation) {
    case 1:
        if (terrain == TERRAIN_RIVERSIDE) {
            g_WorldBuggyAnimation = 2;
        }
        break;
    case 2:
        if (*frame >= 6) {
            g_WorldBuggyAnimation = 3;
        }
        break;
    case 3:
        if (terrain != TERRAIN_FORD && terrain != TERRAIN_RIVERSIDE) {
            g_WorldBuggyAnimation = 4;
        }
        break;
    case 4:
        if (*frame >= 6) {
            g_WorldBuggyAnimation = 1;
        }
        break;
    default:
        g_WorldBuggyAnimation = 1;
        break;
    }
    if (g_WorldBuggyAnimation != previous) {
        *frame = 0;
    }
    return g_WorldBuggyAnimation;
}

// Draws an actor and the one that rides on it
void WorldActorDraw(WorldActor* actor) {
    VECTOR camera;
    SVECTOR rotation;
    VECTOR normal;
    FieldModel* model;
    FieldModel* rider;
    POLY_FT4* shadow;
    s32 squaredDistance;
    s32 drop;
    s32 x;
    s32 z;
    s32 offset;
    s16 animation;

    // The test for NULL comes too late
    if (actor->flags & ACTOR_HIDDEN) {
        actor->flags &= ~ACTOR_VISIBLE;
    }
    if (actor == NULL || g_WorldPlayer == NULL || !(actor->flags & ACTOR_VISIBLE)) {
        return;
    }
    model = WorldGetModelDataByModelId(actor->model);
    if (model == NULL) {
        actor->flags &= ~ACTOR_VISIBLE;
        return;
    }
    rider = NULL;
    if (actor->rider != NULL) {
        rider = WorldGetModelDataByModelId(actor->rider->model);
        if (rider == NULL) {
            actor->rider->flags &= ~ACTOR_VISIBLE;
            return;
        }
    }
    squaredDistance = 0;
    if (actor->animation != 0) {
        animation = actor->animation < 0 ? 0 : actor->animation;
    } else {
        x = DISTANCE(actor->pos.vx, actor->previous.vx);
        if (x >= WORLD_WIDTH / 2) {
            x = WORLD_WIDTH - x;
        }
        offset = DISTANCE(actor->pos.vz, actor->previous.vz); // along z; with z itself the code differs
        if (offset >= WORLD_HEIGHT / 2) {
            offset = WORLD_HEIGHT - offset;
        }
        squaredDistance = x * x + offset * offset;
        animation = squaredDistance >= 100;
        if (actor->model == MODEL_BUGGY) {
            actor->frameDuration = (actor == g_WorldPlayer) * DEFAULT_FRAME_DURATION;
            animation = squaredDistance ? WorldGetBuggyMoveAnimationId(&actor->frame) : 0;
        } else if (WorldIsModelIdInMask(MODEL_SUBMARINE_MASK, actor->model)) {
            actor->frameDuration = squaredDistance > 0 ? DEFAULT_FRAME_DURATION : 0;
        }
    }
    model->kawaiType = KAWAI_NONE;
    if (animation >= model->animationCount) {
        animation = model->animationCount - 1;
    }
    if (actor->frame >= GET_ANIMATIONS(model)[animation].frameCount) {
        actor->frame = actor->flags & ACTOR_HOLDS_FRAME ? GET_ANIMATIONS(model)[animation].frameCount - 1 : 0;
    }
    x = z = 0;
    rotation.vx = rotation.vy = rotation.vz = 0;
    drop = 0;
    if (actor->flags & ACTOR_FLIES && actor == g_WorldPlayer) {
        model->rotationX = g_WorldPlayerTilt - 64;
        model->rotationZ = model->rotationY = 0;
        model->translationX = 0;
        model->translationY = (actor->pos.vy - g_WorldCameraTargetHeight) / 4;
        model->translationZ = 0;
        rotation.vy = g_WorldPlayerTurn + actor->angle + actor->turn;
        rotation.vz = g_WorldPlayerRoll;
    } else {
        WorldGetCameraTarget(&camera);
        x = actor->pos.vx - camera.vx;
        if (x < -WORLD_WIDTH / 2) {
            x += WORLD_WIDTH;
        } else if (x >= WORLD_WIDTH / 2) {
            x -= WORLD_WIDTH;
        }
        model->translationX = x / 4;
        z = actor->pos.vz - camera.vz;
        if (z < -WORLD_HEIGHT / 2) {
            z += WORLD_HEIGHT;
        } else if (z >= WORLD_HEIGHT / 2) {
            z -= WORLD_HEIGHT;
        }
        model->translationZ = z / 4;
        if (actor != g_WorldPlayer) {
            drop = WorldGetHorizonCurveDrop(x, z);
        }
        offset = actor->pos.vy - g_WorldCameraTargetHeight + actor->offsetY;
        model->translationY = (offset - drop) / 4;
        model->rotationX = 192;
        model->rotationY = (actor->angle + (s16)actor->turn) >> 4;
        model->rotationZ = 0;
    }
    if (rider != NULL) {
        rider->translationX = model->translationX;
        rider->translationY = model->translationY;
        rider->translationZ = model->translationZ;
        rider->rotationX = model->rotationX;
        rider->rotationY = model->rotationY;
        rider->rotationZ = model->rotationZ;
    }
    if (actor->model == MODEL_BUGGY) {
        s32 frame = actor->frame;

        if (g_WorldPlayer->model == actor->model && g_WorldPlayer->flags & ACTOR_MOVED) {
            WorldGetGroundNormal(&normal);
            g_WorldBuggyPitch = (g_WorldBuggyPitch * 3 - WorldGetRotFromVector(normal.vz, -normal.vy)) >> 2;
            g_WorldBuggyRoll = (g_WorldBuggyRoll * 3 - WorldGetRotFromVector(normal.vx, -normal.vy)) >> 2;
        }
        rotation.vx = g_WorldBuggyPitch;
        rotation.vz = g_WorldBuggyRoll;
        WorldUpdateModelByAnimationFrame(model, actor, animation, frame, &rotation);
    } else {
        WorldUpdateModelByAnimationFrame(model, actor, animation, actor->frame, &rotation);
    }
    if (rider != NULL) {
        if (actor->model == MODEL_HIGHWIND) {
            if (actor->rider != NULL) {
                WorldUpdateModelByAnimationFrame(rider, NULL, 0, actor->rider->frame, &rotation);
            }
        } else {
            WorldUpdateModelByAnimationFrame(rider, NULL, animation ? 3 : 2, actor->frame, &rotation);
        }
    }
    WorldActorStartSprites(actor, actor->flags & ACTOR_MOVED);
    if (actor->frameDuration >> 4) {
        actor->frame += (actor->frameTime += g_WorldFrameSteps) / (actor->frameDuration >> 4);
        actor->frameTime %= actor->frameDuration >> 4;
    }
    if (actor->model == MODEL_HIGHWIND) {
        if (actor->flags & ACTOR_FLIES) {
            actor->frameDuration = DEFAULT_FRAME_DURATION;
        } else if (actor->frameDuration) {
            actor->frameDuration++;
        }
        if (squaredDistance >= 200 && actor->rider != NULL) {
            if (++actor->rider->frame >= GET_ANIMATIONS(rider)->frameCount) {
                actor->rider->frame = 0;
            }
        }
    } else if (actor->model == MODEL_TINY_BRONCO) {
        if (actor == g_WorldPlayer) {
            actor->frameDuration = DEFAULT_FRAME_DURATION;
        } else if (actor->frameDuration) {
            actor->frameDuration++;
        }
    }
    shadow = &actor->shadow[WorldGetCurrRenderBufferId()];
    rotation.vx = rotation.vz = 0; // from here on the way from the actor to its shadow
    if (actor->model == MODEL_HIGHWIND) {
        rotation.vx = -10;
        rotation.vz = 80;
    } else if (actor->model == MODEL_ULTIMATE_WEAPON) {
        rotation.vz = -360;
    }
    WorldRotateVectorByYAngle(&rotation, actor->angle + actor->turn + WorldGetCameraRoll() * 4);
    GROUND_X(shadow) = x + rotation.vx;
    actor->drawnGround = actor->ground - drop;
    GROUND_Z(shadow) = z + rotation.vz;
}

void WorldGetBuggyTilt(SVECTOR* rotation) {
    if (rotation != NULL) {
        rotation->vy = 0;
        rotation->vx = g_WorldBuggyPitch;
        rotation->vz = g_WorldBuggyRoll;
    }
}

void WorldActorDrawGroundShadow(WorldActor* actor) {
    if (!actor) {
        return;
    }
    if (!g_WorldPlayer) {
        return;
    }
    if (!(actor->flags & ACTOR_VISIBLE)) {
        return;
    }
    if ((WorldIsModelIdInMask(CHARACTER_MASK, actor->model) && (actor->animation < 2 || actor->animation > 5) ||
         WorldModelIsChocobo(actor->model)) &&
        (actor != g_WorldPlayer || g_WorldHeightStep == 0) && IS_ONE_OF(actor->walkmesh, TERRAINS_WITH_SHADOW)) {
        WorldActorDrawShadow(actor);
    } else if (actor->model == MODEL_HIGHWIND || actor->model == MODEL_ULTIMATE_WEAPON) {
        WorldActorDrawShadow(actor);
    }
}

void WorldActorStartFrame(WorldActor* actor) {
    if ((actor->collide != NULL) && ((actor->flags & ACTOR_MOVED) || (actor->collide->flags & ACTOR_MOVED))) {
        actor->collide = NULL;
    }
    actor->previous = actor->pos;
}

void WorldPrepareEntities(void) {
    WorldActor* actor;

    for (actor = g_WorldActors; actor != NULL; actor = actor->next) {
        WorldActorStartFrame(actor);
    }
    for (actor = g_WorldActors; actor != NULL; actor = actor->next) {
        actor->flags &= ~(ACTOR_MOVED | ACTOR_VISIBLE | ACTOR_Y_SET);
    }
}

void WorldDrawActors(void) {
    WorldActor* actor;

    for (actor = g_WorldActors; actor != NULL; actor = actor->next) {
        WorldActorDraw(actor);
    }
    for (actor = g_WorldActors; actor != NULL; actor = actor->next) {
        WorldActorDrawGroundShadow(actor);
    }
}
