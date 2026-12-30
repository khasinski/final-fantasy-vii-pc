//! PSYQ=3.3 CC1=2.6.3
// Runs the scripts, stores what they need to know, and decides which loading may run.
#include "world_actor.h"
#include "world_movement.h"
#include "world_render.h"
#include "world_savemap.h"
#include "world_script.h"

#define FIRST_GROUND_EVENT 3
#define GROUND_BLOCKED 7 // SCRIPT_BLOCKED of the triangle, shifted down

void WorldScriptRunOne(WorldActor* actor) {
    s32 stops;
    u16 opcode;

    g_WorldScriptMoved = 0;
    if (g_WorldScriptActor->script != 0) {
        stops = 0;
        do {
            opcode = g_WorldScriptCode[g_WorldScriptActor->script++];
            if (opcode < 0x100) {
                WorldScriptOpcode000Handle(opcode);
            } else if (opcode < 0x200) {
                WorldScriptOpcode100Handle(opcode);
            } else if (opcode < 0x300) {
                stops = WorldScriptOpcode200Handle(opcode);
            } else {
                stops = WorldScriptOpcode300Handle(opcode);
            }
        } while (!stops);
    }
    WorldActiveActorTurnTo(actor->direction);
    if (actor->collide != NULL && g_WorldScriptSkipsWaits == 0 && WorldIsInputOn() != 0) {
        WorldActorStartScript(actor->collide->model,
                              (InputReadPads() & PAD_CIRCLE) ? FUNCTION_TOUCHED_OK : FUNCTION_TOUCHED);
    }
}

void WorldScriptRunAll(void) {
    WorldActor* actor;

    WorldScriptRunOne(g_WorldActiveActor = g_WorldScriptActor = &g_WorldSystemActor);
    for (actor = g_WorldActors; actor != NULL; actor = actor->next) {
        WorldScriptRunOne(g_WorldScriptActor = g_WorldActiveActor = actor);
    }
}

// Starts the script of the ground below the player, who is sent back where it is blocked
void WorldUpdateGroundEvent(void) {
    s32 event;

    if (g_WorldScriptSkipsWaits != 0 || (g_WorldPlayer->flags & ACTOR_HIDDEN)) {
        return;
    }
    if (WorldIsPcEntityModelInMask(MODEL_SUBMARINE_MASK) != 0) {
        if (g_WorldPlayer->pos.vy - g_WorldPlayer->ground >= 500) {
            return;
        }
    } else if (g_WorldPlayer->flags & ACTOR_FLIES) {
        return;
    }
    event = WorldGetPcEntityWalkmeshKind();
    if (event >= FIRST_GROUND_EVENT) {
        if (g_WorldPlayerEvent != event) {
            g_WorldPlayerEvent = event;
            WorldStartGroundEvent(event - FIRST_GROUND_EVENT, 0);
        }
        if (event == GROUND_BLOCKED && WorldIsPcEntityModelInMask(MODEL_SUBMARINE_MASK) == 0) {
            WorldPlayerStepBack();
        }
    } else {
        g_WorldPlayerEvent = 0;
    }
}

s32 WorldScriptIsAnyScriptRuns(void) {
    WorldActor* actor;
    s32 runs;

    runs = g_WorldSystemActor.script != 0;
    actor = g_WorldActors;
    while (actor != NULL && runs == 0) {
        runs |= actor->script != 0;
        actor = actor->next;
    }
    return runs;
}

// WorldSavedActor stores only the most significant eight bits of a turn (0x1000 units).
#define SAVED_X_MASK 0x7FFFF
#define SAVED_MODEL_SHIFT 19
#define SAVED_MODEL_MASK 0x1F
#define SAVED_DIRECTION_SHIFT 20
#define SAVED_DIRECTION_MASK 0xFF0u
#define PACKED_MODEL_MASK (SAVED_MODEL_MASK << SAVED_MODEL_SHIFT)
#define PACKED_DIRECTION_MASK (SAVED_DIRECTION_MASK << SAVED_DIRECTION_SHIFT)
#define SAVED_Z_MASK 0x3FFFF
#define SAVED_HEIGHT_SHIFT 18

void SaveActorState(WorldActor* actor) {
    u8 model;
    u8 slot;
    WorldSavedActor* saved;

    model = actor->model;
    slot = g_WorldSavedSlots[model];
    if (slot < NUM_SAVED_ACTORS) {
        saved = &g_WorldSavedActors[slot];
        saved->xModelDir = (actor->previous.vx & SAVED_X_MASK) | ((model << SAVED_MODEL_SHIFT) & PACKED_MODEL_MASK) |
                           ((actor->direction << SAVED_DIRECTION_SHIFT) & PACKED_DIRECTION_MASK);
        saved->yz = (actor->previous.vz & SAVED_Z_MASK) | (actor->previous.vy << SAVED_HEIGHT_SHIFT);
    }
}

void WorldActorsSave(void) {
    WorldActor* actor;

    for (actor = g_WorldActors; actor != NULL; actor = actor->next) {
        if (!(actor->flags & ACTOR_HIDDEN)) {
            SaveActorState(actor);
        }
    }
}

void WorldRestoreEntityPosAndDirFromSavemap(WorldActor* actor) {
    WorldSavedActor* saved;
    s32 position;
    s16 direction;

    for (saved = g_WorldSavedActors; saved < &g_WorldSavedActors[NUM_SAVED_ACTORS]; saved++) {
        if (((saved->xModelDir >> SAVED_MODEL_SHIFT) & SAVED_MODEL_MASK) == actor->model) {
            break;
        }
    }
    if (saved < &g_WorldSavedActors[NUM_SAVED_ACTORS] && actor != NULL) {
        position = saved->xModelDir & SAVED_X_MASK;
        actor->previous.vx = position;
        actor->pos.vx = position;
        position = saved->yz >> SAVED_HEIGHT_SHIFT;
        actor->previous.vy = position;
        actor->pos.vy = position;
        position = saved->yz & SAVED_Z_MASK;
        actor->previous.vz = position;
        actor->pos.vz = position;
        direction = (saved->xModelDir >> SAVED_DIRECTION_SHIFT) & SAVED_DIRECTION_MASK;
        actor->turn = 0;
        actor->direction = direction;
        actor->angle = direction;
        actor->walkDirection = direction;
    }
}

// Cait Sith goes first in the lists
void WorldBuildPartyChangeLists(u32 before, u32 after) {
    u32 changed;
    u32 count;
    s32 member;
    s32 caitSith;

    changed = before & ~after;
    count = 0;
    caitSith = 1 << CHAR_CAITSITH;
    g_WorldPartyJoined[0] = g_WorldPartyJoined[1] = 0;
    g_WorldPartyLeft[0] = g_WorldPartyLeft[1] = 0;
    if (changed & caitSith) {
        g_WorldPartyLeft[0] = MODEL_MEMBERS + CHAR_CAITSITH;
        count = 1;
        changed &= ~caitSith;
    }
    member = 0;
    while (count < LEN(g_WorldPartyLeft)) {
        if (changed == 0) {
            break;
        }
        if (changed & 1) {
            g_WorldPartyLeft[count] = MODEL_MEMBERS + member;
            count++;
        }
        changed >>= 1;
        member++;
    }

    changed = ~before & after;
    count = 0;
    if (changed & caitSith) {
        g_WorldPartyJoined[0] = MODEL_MEMBERS + CHAR_CAITSITH;
        count = 1;
        changed &= ~caitSith;
    }
    member = 0;
    while (count < LEN(g_WorldPartyJoined)) {
        if (changed == 0) {
            break;
        }
        if (changed & 1) {
            g_WorldPartyJoined[count] = MODEL_MEMBERS + member;
            count++;
        }
        changed >>= 1;
        member++;
    }
}

void WorldStoreChocoboPosition(VECTOR* position) { g_WorldSavedPosition = *position; }

void WorldMutexInit(void) { g_WorldMutex = 0; }

s32 WorldAddMutexPriority(s16 priority) {
    if (g_WorldMutex >> priority & 1) {
        if (!((-1 << (priority + 1)) & g_WorldMutex)) {
            return 1;
        }
    }
    if (g_WorldMutex < (1 << priority)) {
        if (g_WorldMutex == 1 << LOADS_MAP) {
            WorldAbortMapLoading();
        } else if (g_WorldMutex & (1 << LOADS_MODEL)) {
            WorldAbortModelLoading();
        }
        g_WorldMutex |= 1 << priority;
        return 1;
    }
    return 0;
}

void WorldRemoveMutexPriority(s16 priority) {
    u32 next;

    if (((-1 << (priority + 1)) & g_WorldMutex) || !((g_WorldMutex >> priority) & 1)) {
        WorldDebugError(80);
    }

    g_WorldMutex &= ~(1 << priority);
    if (priority != 0) {
        for (next = 1 << (priority - 1); next && !(next & g_WorldMutex); next >>= 1)
            ;
        if (next == 1 << LOADS_MAP) {
            WorldResumeMapLoading();
        }
    }
}
