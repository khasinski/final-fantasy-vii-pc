//! PSYQ=3.3 CC1=2.6.3
#include "world_actor.h"
#include "world_chunk.h"
#include "world_model.h"
#include "world_movement.h"
#include "world_render.h"
#include "world_savemap.h"
#include "world_script.h"
#include "world_stream.h"

#define HEIGHT_FRAMES 30
#define MIN_HEIGHT_CHANGE 50

#define IS_CHOCOBO(model)                                                                                              \
    ((model) == MODEL_WILD_CHOCOBO || (model) == MODEL_CHOCOBO || (model) == MODEL_FIRST_CHOCOBO ||                    \
     (model) == MODEL_SECOND_CHOCOBO)

void WorldCleanEntityStruct(WorldActor* actor);

// Forgets the loaded blocks from slot on and all that wait, and returns the memory from slot on
u8* WorldReserveMapBuffer(s16 slot) {
    WorldBlock* block;
    WorldBlock* last;
    WorldBlock* previous;

    if (g_WorldMapLoadingOn != 0) {
        WorldDebugError(14);
    }
    last = NULL;
    for (block = g_WorldWaitingBlockRequests; block != NULL; block = block->next) {
        last = block;
    }
    previous = NULL;
    if (last != NULL) {
        last->next = g_WorldFreeBlockRequests;
        g_WorldFreeBlockRequests = g_WorldWaitingBlockRequests;
        g_WorldWaitingBlockRequests = NULL;
    }
    // From here on last is the block at hand, a variable of its own gives other code
    for (last = g_WorldWaitingBlocks; last != NULL; last = last->next) {
        previous = last;
    }
    if (previous != NULL) {
        previous->next = g_WorldFreeBlocks;
        g_WorldFreeBlocks = g_WorldWaitingBlocks;
        g_WorldWaitingBlocks = NULL;
    }
    previous = NULL;
    last = g_WorldLoadedBlocks;
    while (last != NULL) {
        if (last >= &g_WorldBlocks[slot]) {
            if (previous != NULL) {
                previous->next = last->next;
            } else {
                g_WorldLoadedBlocks = last->next;
            }
            last->next = g_WorldFreeBlocks;
            g_WorldFreeBlocks = last;
            if (previous != NULL) {
                last = previous->next;
            } else {
                last = g_WorldLoadedBlocks;
            }
        } else {
            previous = last;
            last = last->next;
        }
    }
    return slot * BLOCK_BYTES + g_WorldBlockData;
}

void WorldPlayerStepForward(s32 distance) {
    g_WorldPlayerStep = STEP_REQUESTED;
    g_WorldPlayerStepDistance = distance;
}

void WorldSetProgress(s32 progress) { g_WorldProgress = progress; }

void WorldGetGroundNormal(VECTOR* normal) {
    u8* vertices;
    SVECTOR* normals;
    SVECTOR* a;
    SVECTOR* b;
    SVECTOR* c;

    vertices = g_WorldPlayerTriangle->vertices;
    normals = g_WorldPlayerChunk->normals;
    a = &normals[vertices[0]];
    b = &normals[vertices[1]];
    c = &normals[vertices[2]];
    normal->vx = a->vx + b->vx + c->vx;
    normal->vy = a->vy + b->vy + c->vy;
    normal->vz = a->vz + b->vz + c->vz;
}

void WorldInitAllEntityStructs(WorldSavedActor* saved) {
    s32 i;

    for (i = 0; i < NUM_ACTORS - 1; i++) {
        g_WorldActorPool[i].next = &g_WorldActorPool[i + 1];
    }
    g_WorldActorPool[i].next = NULL;
    g_WorldFreeActors = g_WorldActorPool;
    g_WorldActors = g_WorldActiveActor = g_WorldPlayer = NULL;

    WorldCleanEntityStruct(&g_WorldSystemActor);
    WorldCleanEntityStruct(&g_WorldPropellers);
    g_WorldPropellers.model = MODEL_PROPELLERS;
    g_WorldSystemActor.next = NULL;
    g_WorldPropellers.next = NULL;
    WorldPlayerSetTilt(0, 0, 0);
    g_WorldSavedActors = saved;
    g_WorldBuggyPitch = g_WorldBuggyRoll = 0;
    g_WorldHeightStep = g_WorldHeightFrames = g_WorldFloatDepth = 0;
}

WorldActor* WorldInsertInEntityStructList(void) {
    WorldActor* actor;
    WorldActor* first;
    WorldActor* next;

    actor = g_WorldFreeActors;
    if (actor == NULL) {
        WorldDebugError(50);
    }
    next = actor->next;
    first = g_WorldActors;
    g_WorldActiveActor = actor;
    g_WorldActors = actor;
    g_WorldFreeActors = next;
    actor->next = first;
    WorldCleanEntityStruct(actor);
    return actor;
}

void WorldActorsResetKawai(void) {
    WorldActor* actor;

    for (actor = g_WorldActors; actor != NULL; actor = actor->next) {
        actor->kawaiType = KAWAI_NONE;
    }
}

void WorldCleanEntityStruct(WorldActor* actor) {
    WorldActor** word;

    actor->kawaiType = KAWAI_NONE; // lost: the loop sets it to 0

    for (word = &actor->collide; word < (WorldActor**)(actor + 1); word++) {
        *word = NULL;
    }
}

void WorldActorFree(WorldActor* actor) {
    WorldActor* first;

    WorldUnlinkEntityFromAll(actor);
    first = g_WorldFreeActors;
    g_WorldFreeActors = actor;
    actor->next = first;
}

void WorldUnlinkEntityFromAll(WorldActor* actor) {
    WorldActor* other;
    WorldActor* previous;
    FieldModel* model;

    if (actor == g_WorldActiveActor) {
        g_WorldActiveActor = NULL;
    }
    if (actor == g_WorldPlayer) {
        g_WorldPlayer = NULL;
    }
    for (other = g_WorldActors; other != NULL; other = other->next) {
        if (other->collide == actor) {
            other->collide = NULL;
        }
        if (other->rider == actor) {
            other->rider = NULL;
        }
    }
    previous = NULL;
    for (other = g_WorldActors; other != NULL; other = other->next) {
        if (other == actor) {
            break;
        }
        previous = other;
    }
    if (other != NULL) {
        if (previous != NULL) {
            previous->next = other->next;
        } else {
            g_WorldActors = other->next;
        }
    }
    if (other != NULL) {
        other->next = NULL;
    }
    model = WorldGetModelDataByModelId(actor->model);
    if (model != NULL && model->kawaiType == KAWAI_CLIP_PLANE) {
        WorldShowAllModelParts(model);
        actor->kawaiType = KAWAI_NONE;
    }
}

void WorldInsertStructInEntityStructList(WorldActor* actor) {
    WorldActor* first;

    if ((actor != NULL) && (actor->next == NULL)) {
        first = g_WorldActors;
        g_WorldActors = actor;
        actor->next = first;
    }
}

// Is there a member of the party besides the leader, or one of the two chocobos that came with them?
s32 WorldHasMembers(void) {
    WorldActor* actor;

    for (actor = g_WorldActors; actor != NULL && actor->model < MODEL_MEMBERS; actor = actor->next)
        ;
    return actor != NULL;
}

void WorldLinkPcToActiveEntity(void) {
    WorldActor* player;

    player = g_WorldPlayer;
    if ((player != NULL) && (g_WorldActiveActor != NULL) && (g_WorldActiveActor->rider == NULL)) {
        WorldUnlinkEntityFromAll(player);
        g_WorldActiveActor->rider = player;
        g_WorldPlayer = g_WorldActiveActor;
    }
}

// The rider stands where the vehicle is and takes its place as the player or the active actor.
static inline void WorldPutDownRider(WorldActor** current) {
    WorldActor* rider;
    WorldActor* vehicle;
    u16 turn;

    if (*current == NULL) {
        return;
    }
    rider = (*current)->rider;
    if (rider != NULL) {
        WorldInsertStructInEntityStructList(rider);
        rider->collide = *current;
        rider->pos = (*current)->pos;
        rider->previous = (*current)->previous;
        rider->direction = (*current)->direction;
        rider->walkDirection = (*current)->walkDirection;
        rider->angle = (*current)->angle;
        turn = (*current)->turn;
        rider->flags |= ACTOR_VISIBLE;
        vehicle = *current;
        *current = rider;
        rider->turn = turn;
        vehicle->rider = NULL;
    }
}

void WorldPlayerLeaveVehicle(void) { WorldPutDownRider(&g_WorldPlayer); }

void WorldActorPutDownRider(void) { WorldPutDownRider(&g_WorldActiveActor); }

s32 WorldActorHasRider(void) { return g_WorldActiveActor == NULL ? 0 : g_WorldActiveActor->rider != NULL; }

void WorldPlayerFree(void) {
    if (g_WorldPlayer) {
        WorldActorFree(g_WorldPlayer);
    }
}

void WorldActiveActorFree(void) {
    if (g_WorldActiveActor) {
        WorldActorFree(g_WorldActiveActor);
    }
}

static inline void WorldRemoveRider(WorldActor** current) {
    WorldActor* rider;

    if (*current == NULL) {
        return;
    }
    rider = (*current)->rider;
    if (rider != NULL) {
        WorldActorFree(rider);
        (*current)->rider = NULL;
    }
}

void WorldPlayerRemoveRider(void) { WorldRemoveRider(&g_WorldPlayer); }

void WorldActorRemoveRider(void) { WorldRemoveRider(&g_WorldActiveActor); }

void WorldActorsForgetChunk(s16 x, s16 z) {
    WorldActor* actor;
    WorldStoredTriangle* triangle;

    for (actor = g_WorldActors; actor != NULL; actor = actor->next) {
        for (triangle = actor->triangles; triangle < &actor->triangles[LEN(actor->triangles)]; triangle++) {
            if ((triangle->x == x) && (triangle->z == z)) {
                triangle->tri = NULL;
            }
        }
    }
}

void WorldSetPcEntityAsActiveEntity(void) {
    if (g_WorldPlayer != NULL) {
        g_WorldActiveActor = g_WorldPlayer;
    }
}

void WorldSetActiveEntityAsPcEntity(void) {
    if (g_WorldActiveActor != NULL) {
        g_WorldPlayer = g_WorldActiveActor;
    }
}

WorldStoredTriangle* WorldPlayerGetTriangles(void) { return g_WorldPlayer != NULL ? g_WorldPlayer->triangles : NULL; }

s32 WorldGetModelIdFromActiveEntity(void) { return g_WorldActiveActor != NULL ? g_WorldActiveActor->model : 0; }

s32 WorldGetModelIdFromPcEntity(void) { return g_WorldPlayer != NULL ? g_WorldPlayer->model : 0; }

// The model is not used: the only caller has made its actor the active one
WorldActor* WorldGetActiveEntity(s32 model) { return g_WorldActiveActor; }

s32 WorldIsPcEntityModelInMask(s32 mask) {
    return g_WorldPlayer != NULL && g_WorldPlayer->model < NUM_MAP_MODELS ? (mask >> g_WorldPlayer->model) & 1 : 0;
}

// Never called
s32 WorldIsActiveEntityModelInMask(s32 mask) {
    return g_WorldActiveActor != NULL && g_WorldActiveActor->model < NUM_MAP_MODELS
               ? (mask >> g_WorldActiveActor->model) & 1
               : 0;
}

s32 WorldIsModelIdInMask(s32 mask, u8 model) { return model >= NUM_MAP_MODELS ? 0 : (mask >> model) & 1; }

static inline s32 WorldIsChocobo(WorldActor* actor) {
    s32 isChocobo;

    if (actor != NULL) {
        isChocobo = 0;
        if (IS_CHOCOBO(actor->model)) {
            isChocobo = 1;
        }
    } else {
        isChocobo = 0;
    }
    return isChocobo;
}

s32 WorldIsPlayerOnChocobo(void) { return WorldIsChocobo(g_WorldPlayer); }

s32 WorldActorIsChocobo(void) { return WorldIsChocobo(g_WorldActiveActor); }

s32 WorldModelIsChocobo(u8 model) { return IS_CHOCOBO(model); }

void WorldInitActiveEntityStruct(s32 model) {
    RECT rect;

    if (g_WorldActiveActor != NULL) {
        g_WorldActiveActor->model = model;
        switch (model) {
        case MODEL_TINY_BRONCO:
        case MODEL_SUBMARINE:
        case 28:
            break; // rect stays without values, but no shadow of these is drawn
        case MODEL_HIGHWIND:
            if (WorldIsHighwindRefitted() == 0) {
                g_WorldActiveActor->rider = &g_WorldPropellers;
            }

            rect.x = 24;
            rect.y = 72;
            rect.w = 14;
            rect.h = 31;
            break;
        case MODEL_DIAMOND_WEAPON:
            rect.x = 144;
            rect.w = 15;
            rect.h = 15;
            rect.y = 0;
            g_WorldActiveActor->frameDuration = 4 * DEFAULT_FRAME_DURATION;
            break;
        case MODEL_ULTIMATE_WEAPON:
            rect.y = 56;
            rect.w = 23;
            rect.h = 47;
            rect.x = 0;
            g_WorldActiveActor->frameDuration = DEFAULT_FRAME_DURATION;
            break;
        case MODEL_WILD_CHOCOBO:
            WorldApplyModelLightingById(MODEL_WILD_CHOCOBO, 0);
            // fallthrough
        default:
            rect.x = 24;
            rect.y = 56;
            rect.w = 15;
            rect.h = 15;
            g_WorldActiveActor->frameDuration = DEFAULT_FRAME_DURATION;
        }
        WorldCreateShadowPacket(g_WorldActiveActor->shadow, &rect);
        WorldRestoreEntityPosAndDirFromSavemap(g_WorldActiveActor);
    }
}

void WorldSetActiveEntityDirectionAndRot(s16 angle) {
    if (g_WorldActiveActor != NULL) {
        g_WorldActiveActor->direction = angle;
        g_WorldActiveActor->walkDirection = angle;
        g_WorldActiveActor->turn = 0;
    }
}

// Never called
void WorldPlayerSetDirectionAndTurn(s16 angle) {
    if (g_WorldPlayer != NULL) {
        g_WorldPlayer->direction = angle;
        g_WorldPlayer->walkDirection = angle;
        g_WorldPlayer->turn = 0;
    }
}

void WorldSetActiveEntityDirection(s16 angle) {
    if (g_WorldActiveActor != NULL) {
        g_WorldActiveActor->direction = angle;
        g_WorldActiveActor->walkDirection = angle;
    }
}

void WorldActorSetAngle(s16 angle) {
    if (g_WorldActiveActor != NULL) {
        g_WorldActiveActor->direction = angle;
        g_WorldActiveActor->angle = angle;
        g_WorldActiveActor->walkDirection = angle;
        g_WorldActiveActor->turn = 0;
    }
}

void WorldActorTurnTo(WorldActor* actor, s16 direction) {
    s16 straight;
    s16 toLower;
    s16 toHigher;
    s16 target;
    u32 angle;

    target = direction;
    if (actor == NULL) {
        return;
    }
    if (direction < 0) {
        target = direction + FULL_TURN;
    }
    straight = actor->angle - target > 0 ? actor->angle - target : target - actor->angle;
    // The ways to the same direction one turn lower and one turn higher
    toLower = abs(actor->angle - target + FULL_TURN);
    toHigher =
        actor->angle - target - FULL_TURN > 0 ? actor->angle - target - FULL_TURN : FULL_TURN - (actor->angle - target);
    if (straight > toLower) {
        if (toLower > toHigher) {
            target += FULL_TURN;
        } else {
            target -= FULL_TURN;
        }
    } else if (toHigher < straight) {
        target += FULL_TURN;
    }
    if (g_WorldFrameSteps == 1) {
        angle = (u32)(actor->angle * 7 + target) >> 3;
    } else {
        angle = (u32)(actor->angle * 3 + target) >> 2;
    }
    actor->angle = angle;
    if ((s16)angle < 0) {
        actor->angle = angle + FULL_TURN;
    } else if ((s16)angle >= FULL_TURN) {
        actor->angle = angle - FULL_TURN;
    }
}

void WorldActiveActorTurnTo(s16 direction) { WorldActorTurnTo(g_WorldActiveActor, direction); }

// Never called
void WorldPlayerTurnTo(s16 direction) { WorldActorTurnTo(g_WorldPlayer, direction); }

void WorldActorBlendTurn(s16 turn) {
    WorldActor* actor;
    u32 blend;

    if (g_WorldActiveActor == NULL) {
        return;
    }
    actor = g_WorldActiveActor;
    if (g_WorldFrameSteps == 1) {
        if (actor->flags & ACTOR_MOVED) {
            blend = (u32)(((s16)actor->turn * 15) + turn) >> 4;
        } else {
            blend = (u32)(((s16)actor->turn * 3) + turn) >> 2;
        }
    } else if (actor->flags & ACTOR_MOVED) {
        blend = (u32)(((s16)actor->turn * 7) + turn) >> 3;
    } else {
        blend = (u32)((s16)actor->turn + turn) >> 1;
    }
    actor->turn = blend;
}

s16 WorldGetActiveEntityTotalRot(void) {
    return g_WorldActiveActor == NULL ? 0 : g_WorldActiveActor->angle + g_WorldActiveActor->turn;
}

s16 WorldGetPcEntityTotalRot(void) { return g_WorldPlayer == NULL ? 0 : g_WorldPlayer->angle + g_WorldPlayer->turn; }

void WorldAddToActiveEntityY(s32 distance) {
    if (g_WorldActiveActor != NULL) {
        g_WorldActiveActor->pos.vy += distance;
    }
}

s32 WorldActorIsMoving(void) { return g_WorldActiveActor == NULL ? 0 : g_WorldActiveActor->flags & ACTOR_MOVED; }

s32 WorldIsPcEntityMoving(void) { return g_WorldPlayer == NULL ? 0 : g_WorldPlayer->flags & ACTOR_MOVED; }

void WorldPlayerSetFlying(s32 flies) {
    u8 flags;
    WorldActor* player;

    player = g_WorldPlayer;

    if (player != NULL) {
        if (flies) {
            flags = player->flags | ACTOR_FLIES;
        } else {
            flags = player->flags & ~ACTOR_FLIES;
        }
        player->flags = flags;
    }
}

s32 WorldPlayerIsFlying(void) { return g_WorldPlayer == NULL ? 0 : (g_WorldPlayer->flags & ACTOR_FLIES) != 0; }

s32 WorldGetPcEntityOriginalY(void) { return g_WorldPlayer == NULL ? 0 : g_WorldPlayer->ground; }

s32 WorldSetActiveEntityWithModelId(s32 model) {
    WorldActor* actor;

    for (actor = g_WorldActors; actor != NULL && actor->model != model; actor = actor->next)
        ;
    if (actor != NULL) {
        g_WorldActiveActor = actor;
    }
    return actor != NULL;
}

void WorldSetCollidingActorAsActiveEntity(void) {
    if (g_WorldPlayer != NULL && g_WorldPlayer->collide != NULL) {
        g_WorldActiveActor = g_WorldPlayer->collide;
    }
}

s32 WorldIsActiveEntitySeparateFromPcEntity(void) {
    return g_WorldPlayer != NULL && g_WorldActiveActor != NULL && g_WorldPlayer != g_WorldActiveActor &&
           !(g_WorldActiveActor->flags & ACTOR_IGNORED);
}

void WorldSetPcEntityModelId(s8 model) {
    if (g_WorldPlayer) {
        g_WorldPlayer->model = model;
    }
}

void WorldSetPcEntityTerrainData(s16 walkmesh) {
    if (g_WorldPlayer) {
        g_WorldPlayer->walkmesh = walkmesh;
    }
}

s32 WorldGetPcEntityTerrainId(void) { return g_WorldPlayer == NULL ? 0 : TERRAIN(g_WorldPlayer->walkmesh); }

s32 WorldGetPcEntityWalkmeshRegion(void) { return g_WorldPlayer == NULL ? 0 : (g_WorldPlayer->walkmesh >> 9) & 0x1F; }

u32 WorldGetPcEntityWalkmeshFlag(void) { return g_WorldPlayer == NULL ? 0 : (u16)g_WorldPlayer->walkmesh >> 0xF; }

s32 WorldGetPcEntityWalkmeshKind(void) { return g_WorldPlayer == NULL ? 0 : (g_WorldPlayer->walkmesh >> 5) & 7; }

s32 WorldGetModelYOffset(s32 walkmesh, s32 model) {
    s32 id = model & 0xFF;
    s32 terrain = TERRAIN(walkmesh);
    s32 target;

    switch (id) {
    case MODEL_CARGO_SHIP:
        return -15;
    case MODEL_SUBMARINE:
        return -240;
    case MODEL_CHOCOBO:
        if ((terrain >= TERRAIN_SEA && terrain <= 6) || terrain == 26) {
            if (g_WorldPlayer->flags & ACTOR_MOVED) {
                if (g_WorldFloatDepth >= 0) {
                    return g_WorldFloatDepth;
                }
                g_WorldFloatDepth += 20;
                if (g_WorldFloatDepth > 0) {
                    g_WorldFloatDepth = 0;
                }
                return g_WorldFloatDepth;
            }
            target = (terrain == TERRAIN_FORD || terrain == 6) ? -50 : -250;
            if (target < g_WorldFloatDepth) {
                g_WorldFloatDepth -= 10;
            } else if (g_WorldFloatDepth < target - 20) {
                g_WorldFloatDepth = target;
            }
            return g_WorldFloatDepth;
        }
        g_WorldFloatDepth = 0;
        break;
    case MODEL_NEVER_SINKS:
        return 0;
    }
    if (terrain != TERRAIN_FOREST && terrain != TERRAIN_JUNGLE) {
        if (terrain == TERRAIN_FORD || terrain == TERRAIN_MARSH) {
            return -64;
        }
        return 0;
    }
    return -192;
}

void WorldSetActorPos(WorldActor* actor, VECTOR* position) {
    if (position != NULL && actor != NULL) {
        WorldLoopCoordsAroundWorld(position);
        if (actor->flags & ACTOR_FLIES) {
            actor->pos.vx = position->vx;
            actor->pos.vz = position->vz;
        } else {
            actor->pos = *position;
            actor->pos.vy += WorldGetModelYOffset(actor->walkmesh, actor->model);
        }
        actor->ground = position->vy;
        actor->flags = actor->pos.vx != actor->previous.vx || actor->pos.vz != actor->previous.vz
                           ? actor->flags | ACTOR_MOVED
                           : actor->flags & ~ACTOR_MOVED;
    }
}

void WorldSetActiveEntityPos(VECTOR* position) { WorldSetActorPos(g_WorldActiveActor, position); }

void WorldSetPcEntityPos(VECTOR* position) { WorldSetActorPos(g_WorldPlayer, position); }

void WorldSetPcEntityPosAndAltPos(VECTOR* position) {
    WorldSetActorPos(g_WorldPlayer, position);
    if (g_WorldPlayer != NULL) {
        g_WorldPlayer->previous = g_WorldPlayer->pos;
    }
}

// Moves the player. In a forest and for HEIGHT_FRAMES moves after it a change of the height by more than
// MIN_HEIGHT_CHANGE, up or down, is made step by step, each twice as large as the last one
void WorldPlayerSetPosition(VECTOR* position) {
    s32 terrain;
    s32 height;
    s32 isHigher;
    s32 isNotHigher;

    terrain = WorldGetPcEntityTerrainId();
    WorldSetActorPos(g_WorldPlayer, position);
    if (terrain == TERRAIN_FOREST || terrain == TERRAIN_JUNGLE) {
        g_WorldHeightFrames = HEIGHT_FRAMES;
    } else if (terrain == 2 || terrain == 12) {
        g_WorldHeightFrames = 0;
    }
    if (!(g_WorldPlayer->flags & ACTOR_FLIES) && g_WorldHeightFrames) {
        g_WorldHeightFrames -= g_WorldPlayer->flags & ACTOR_MOVED;
        if (g_WorldHeightStep) {
            isHigher = g_WorldPlayer->pos.vy > g_WorldPlayer->previous.vy;
            if (g_WorldHeightStep > 0 ? (isNotHigher = g_WorldPlayer->pos.vy <= g_WorldPlayer->previous.vy) != 0
                                      : isHigher) {
                g_WorldHeightStep = 0;
                g_WorldPlayer->pos.vy = g_WorldPlayer->previous.vy;
            } else if (g_WorldPlayer->flags & ACTOR_MOVED) {
                if (g_WorldPlayer->pos.vy > g_WorldPlayer->previous.vy) {
                    if (g_WorldHeightStep < g_WorldPlayer->pos.vy - g_WorldPlayer->previous.vy) {
                        g_WorldPlayer->pos.vy = g_WorldPlayer->previous.vy + g_WorldHeightStep;
                        g_WorldHeightStep *= 2;
                    } else {
                        g_WorldHeightStep = 0;
                    }
                } else if (g_WorldPlayer->pos.vy - g_WorldPlayer->previous.vy < g_WorldHeightStep) {
                    g_WorldPlayer->pos.vy = g_WorldPlayer->previous.vy + g_WorldHeightStep;
                    g_WorldHeightStep *= 2;
                } else {
                    g_WorldHeightStep = 0;
                }
            } else {
                g_WorldPlayer->pos.vy = g_WorldPlayer->previous.vy;
            }
        } else {
            height = g_WorldPlayer->pos.vy - g_WorldPlayer->previous.vy;
            if (height < -MIN_HEIGHT_CHANGE) {
                g_WorldPlayer->pos.vy = g_WorldPlayer->previous.vy;
                g_WorldHeightStep = -1;
            } else if (height > MIN_HEIGHT_CHANGE) {
                g_WorldPlayer->pos.vy = g_WorldPlayer->previous.vy;
                g_WorldHeightStep = 1;
            }
        }
    } else {
        g_WorldHeightStep = 0;
        g_WorldHeightFrames = 0;
    }
}

void WorldSetPcEntityY(s32 y) {
    if (g_WorldPlayer) {
        g_WorldPlayer->pos.vy = y;
    }
}

void WorldPlayerSetY(s32 y) {
    if (g_WorldPlayer != NULL) {
        g_WorldPlayer->pos.vy = y;
        g_WorldPlayer->flags |= ACTOR_Y_SET;
    }
}

// Never called
void WorldPlayerSetUnused4E(s16 value) {
    if (g_WorldPlayer) {
        g_WorldPlayer->unused4E = value;
    }
}

void WorldGetPosFromActiveEntity(VECTOR* position) {
    if (position != NULL && g_WorldActiveActor != NULL) {
        *position = g_WorldActiveActor->pos;
    }
}

void WorldGetPosFromPcEntity(VECTOR* position) {
    if (position != NULL && g_WorldPlayer != NULL) {
        *position = g_WorldPlayer->pos;
    }
}

void WorldGetPos2FromActiveEntity(VECTOR* position) {
    if (position != NULL && g_WorldActiveActor != NULL) {
        *position = g_WorldActiveActor->previous;
    }
}

void WorldGetPos2FromPcEntity(VECTOR* position) {
    if (position != NULL && g_WorldPlayer != NULL) {
        *position = g_WorldPlayer->previous;
    }
}

static inline void WorldStepBack(WorldActor** current) {
    if (*current != NULL) {
        if ((*current)->flags & ACTOR_Y_SET) {
            (*current)->pos.vx = (*current)->previous.vx;
            (*current)->pos.vz = (*current)->previous.vz;
        } else {
            (*current)->pos = (*current)->previous;
        }
        (*current)->flags &= ~ACTOR_MOVED;
    }
}

void WorldActorStepBack(void) { WorldStepBack(&g_WorldActiveActor); }

void WorldPlayerStepBack(void) { WorldStepBack(&g_WorldPlayer); }

void WorldPlayerHide(void) {
    if (g_WorldPlayer != NULL) {
        g_WorldPlayer->flags &= ~ACTOR_VISIBLE;
    }
}

void WorldSetActiveEntityAnimId(s8 animation) {
    if (g_WorldActiveActor) {
        g_WorldActiveActor->animation = animation;
    }
}
