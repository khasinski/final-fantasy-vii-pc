//! PSYQ=3.3 CC1=2.6.3
#include "world_actor.h"
#include "world_encounters.h"
#include "world_light.h"
#include "world_math.h"
#include "world_render.h"
#include "world_savemap.h"
#include "world_script.h"
#include "world_state.h"
#include "world_stream.h"
#include "world_ui.h"
#include "world_zolom.h"

#define MAX_PRIORITY 3
#define SCRIPTS_OF_MODELS 0x4000
#define SCRIPTS_OF_GROUND 0x8000

// What is on the stack, and in which bank in the low two bits
enum { VALUE_LITERAL = 0x110, VALUE_BIT = 0x114, VALUE_BYTE = 0x118, VALUE_WORD = 0x11C };
#define BANK_SPECIAL 3 // the state of the game:
enum {
    VALUE_CHUNK_X,
    VALUE_CHUNK_Z,
    VALUE_X,
    VALUE_Z,
    VALUE_DIRECTION,
    VALUE_ENTER,       // WORLD_EXIT_, what was before the map
    VALUE_ENTER_FIELD, // the entrance which the field gave
    VALUE_VIEW,
    VALUE_PLAYER_MODEL,
    VALUE_CHOCOBO_RATING,
    VALUE_BATTLE_ESCAPED,
    VALUE_ZOLOM_SIDE,
    VALUE_ANSWER,
    VALUE_GROUND_EVENT,
    VALUE_LEADER,
    VALUE_MODEL,
    VALUE_RANDOM,
    VALUE_JOINED_1,
    VALUE_JOINED_2,
    VALUE_LEFT_1,
    VALUE_LEFT_2
};
#define SCRIPT_CLEAR 0x100
enum { SCRIPT_JUMP = 0x200, SCRIPT_JUMP_IF_NOT, SCRIPT_RETURN = 0x203, SCRIPT_CALL };

enum {
    SCRIPT_NEGATE = 0x15,
    SCRIPT_NOT = 0x17,
    SCRIPT_DISTANCE_TO_LIGHT = 0x18,
    SCRIPT_DISTANCE_TO_MODEL = 0x19,
    SCRIPT_DISTANCE_TO_POINT = 0x1A,
    SCRIPT_DIRECTION_TO_LIGHT = 0x1B, // not in the first release
    SCRIPT_MULTIPLY = 0x30,
    SCRIPT_ADD = 0x40,
    SCRIPT_SUBTRACT = 0x41,
    SCRIPT_SHIFT_LEFT = 0x50,
    SCRIPT_SHIFT_RIGHT = 0x51,
    SCRIPT_LESS = 0x60,
    SCRIPT_GREATER = 0x61,
    SCRIPT_LESS_OR_EQUAL = 0x62,
    SCRIPT_GREATER_OR_EQUAL = 0x63,
    SCRIPT_EQUAL = 0x70,
    SCRIPT_NOT_EQUAL = 0x71,
    SCRIPT_BIT_AND = 0x80,
    SCRIPT_BIT_OR = 0xA0,
    SCRIPT_AND = 0xB0,
    SCRIPT_OR = 0xC0,
    SCRIPT_STORE = 0xE0
};

void WorldScriptInitVariables(WorldScripts* scripts) {
    s32 i;

    g_WorldScripts = scripts;
    g_WorldScriptCode = scripts->code;
    g_WorldScriptStack = g_WorldScriptValues;
    g_WorldScriptBanks[0] = Savemap.memory_bank_1;
    g_WorldScriptBanks[1] = g_WorldScriptBanks[2] = g_WorldScriptBanks[3] = g_WorldScriptMemory;
    g_WorldScriptActor = NULL;
    g_WorldPlayerEvent = 0;
    g_WorldScriptSkipsWaits = 0;
    g_WorldScriptMoved = 0;
    for (i = 0; i < LEN(g_WorldScriptMemory); i++) {
        g_WorldScriptMemory[i] = 0;
    }
    for (i = 0; i < NUM_WORLD_POINTS; i++) {
        g_WorldScriptPoints[i].vx = g_WorldScriptPoints[i].vy = g_WorldScriptPoints[i].vz = 0;
    }
    g_WorldPartyJoined[0] = g_WorldPartyJoined[1] = 0;
    g_WorldPartyLeft[0] = g_WorldPartyLeft[1] = 0;
    g_WorldSavedPosition.vx = g_WorldSavedPosition.vy = g_WorldSavedPosition.vz = 0;
}

void WorldScriptRunFunction(s32 id, s32 priority) {
    WorldScriptFunction* function;
    WorldScriptCall* call;
    s32 called;
    s32 step;

    called = 0;
    if (g_WorldActiveActor != NULL &&
        (g_WorldActiveActor->priority < priority ||
         (g_WorldActiveActor->priority == priority && priority == MAX_PRIORITY) || g_WorldActiveActor->script == 0)) {
        if (g_WorldActiveActor->callDepth >= LEN(g_WorldActiveActor->calls)) {
            WorldDebugError(65);
        }
        if (g_WorldActiveActor->script != 0) {
            call = &g_WorldActiveActor->calls[g_WorldActiveActor->callDepth++];
            call->script = g_WorldActiveActor->script;
            call->waitFrames = g_WorldActiveActor->waitFrames;
            called = 1;
            call->priority = g_WorldActiveActor->priority;
        }

        for (step = LEN(g_WorldScripts->functions) / 4,
            function = &g_WorldScripts->functions[LEN(g_WorldScripts->functions) / 2];
             step != 0; step >>= 1) {
            if (function->id == id) {
                break;
            }
            if (function->id < id) {
                function += step;
            } else {
                function -= step;
            }
        }

        if (function->id == id) {
            g_WorldActiveActor->script = function->start;
            g_WorldActiveActor->priority = priority;
        } else {
            g_WorldActiveActor->script = 0;
            g_WorldActiveActor->priority = 0;
        }
        if (called && g_WorldActiveActor->script == 0) {
            call = &g_WorldActiveActor->calls[--g_WorldActiveActor->callDepth];
            g_WorldActiveActor->script = call->script;
            g_WorldActiveActor->waitFrames = call->waitFrames;
            g_WorldActiveActor->priority = call->priority;
        }
    }
}

void WorldScriptDisableForPcEntity(s32 disabled) {
    if (g_WorldPlayer != NULL) {
        if (disabled) {
            g_WorldPlayer->flags |= ACTOR_IGNORED;
        } else {
            g_WorldPlayer->flags &= ~ACTOR_IGNORED;
        }
    }
}

void WorldActorStartFunction(s32 function) {
    s32 priority;
    s32 id;

    if (g_WorldActiveActor != NULL) {
        priority = function - FUNCTION_MAIN;
        if (!(g_WorldActiveActor->flags & ACTOR_IGNORED)) {
            id = function & 0xFF;
            if (priority < 0) {
                priority = 0;
            }
            if (priority > MAX_PRIORITY) {
                priority = MAX_PRIORITY;
            }
            WorldScriptRunFunction(id, priority);
        }
    }
}

// Bug: when the model is not on the map, the actor that was active before runs its script
void WorldActorStartScript(s32 model, s32 function) {
    s32 priority;
    s32 modelBits;
    s32 functionBits;
    s32 id;

    WorldSetActiveEntityWithModelId(model);
    if (g_WorldActiveActor != NULL) {
        priority = function - FUNCTION_MAIN;
        if (!(g_WorldActiveActor->flags & ACTOR_IGNORED)) {
            modelBits = (model << 8) & 0x3F00;
            functionBits = (function & 0xFF) | SCRIPTS_OF_MODELS;
            id = modelBits | functionBits;
            if (priority < 0) {
                priority = 0;
            }
            if (priority > MAX_PRIORITY) {
                priority = MAX_PRIORITY;
            }
            WorldScriptRunFunction(id, priority);
        }
    }
}

void WorldStartEvent(s32 event) {
    s32 priority;
    s32 id;

    g_WorldActiveActor = &g_WorldSystemActor;
    if (event == FUNCTION_END) {
        g_WorldScriptSkipsWaits = event;
    }
    priority = event - FUNCTION_MAIN;
    id = event & 0xFF;
    if (priority < 0) {
        priority = 0;
    }
    if (priority > MAX_PRIORITY) {
        priority = MAX_PRIORITY;
    }
    WorldScriptRunFunction(id, priority);
}

void WorldStartGroundEvent(s16 kind, s16 group) {
    s16 chunkX;
    s16 chunkZ;
    s32 chunk;
    s32 function;

    g_WorldActiveActor = &g_WorldSystemActor;
    WorldExtractLoopCoordsTopBottomParts(&g_WorldPlayer->pos, NULL, &chunkX, &chunkZ);
    chunk = (((chunkZ * CHUNK_COLUMNS) + chunkX) * 16 & 0x3FF0);
    function = ((kind + (group * 5)) & 0xF) | SCRIPTS_OF_GROUND;
    WorldScriptRunFunction(chunk | function, MAX_PRIORITY);
}

s32 WorldScriptPopStack(void) {
    s32 result;
    u8* bytes;

    result = 0;
    if (g_WorldScriptValues >= g_WorldScriptStack--) {
        WorldDebugError(62);
    }

    if ((g_WorldScriptStack->kind & 3) < BANK_SPECIAL) {
        switch (g_WorldScriptStack->kind & ~3) {
        case VALUE_LITERAL:
            result = g_WorldScriptStack->value;
            break;
        case VALUE_BIT:
            result = g_WorldScriptBanks[g_WorldScriptStack->kind & 3][g_WorldScriptStack->value >> 3] >>
                         (g_WorldScriptStack->value & 7) &
                     1;
            break;
        case VALUE_BYTE:
            result = g_WorldScriptBanks[g_WorldScriptStack->kind & 3][g_WorldScriptStack->value];
            break;
        case VALUE_WORD:
            bytes = &g_WorldScriptBanks[g_WorldScriptStack->kind & 3][g_WorldScriptStack->value];
            if ((uintptr_t)bytes & 1) {
                WorldDebugError(63);
            }
            result = *(s16*)bytes;
        }
    } else {
        switch (g_WorldScriptStack->value) {
        case VALUE_CHUNK_X:
            result = g_WorldActiveActor->pos.vx >> CHUNK_SHIFT;
            break;
        case VALUE_CHUNK_Z:
            result = g_WorldActiveActor->pos.vz >> CHUNK_SHIFT;
            break;
        case VALUE_X:
            result = g_WorldActiveActor->pos.vx & (CHUNK_SIZE - 1);
            break;
        case VALUE_Z:
            result = g_WorldActiveActor->pos.vz & (CHUNK_SIZE - 1);
            break;
        case VALUE_DIRECTION:
            result = (g_WorldActiveActor->direction >> 4) & 0xFF;
            break;
        case VALUE_ENTER:
            result = WorldGetExitKind();
            break;
        case VALUE_ENTER_FIELD:
            result = WorldGetExitField();
            break;
        case VALUE_VIEW:
            result = WorldGetCamViewAndMode();
            break;
        case VALUE_PLAYER_MODEL:
            result = WorldGetModelIdFromPcEntity();
            break;
        case VALUE_MODEL:
            result = g_WorldActiveActor->model;
            break;
        case VALUE_CHOCOBO_RATING:
            result = WorldGetChocoboRating();
            break;
        case VALUE_BATTLE_ESCAPED:
            result = WorldIsBattleEscaped();
            break;
        case VALUE_ZOLOM_SIDE:
            result = WorldZolomGetSide();
            break;
        case VALUE_ANSWER:
            result = WorldDialogGetAnswer();
            break;
        case VALUE_GROUND_EVENT:
            result = (g_WorldActiveActor->walkmesh >> 5) & 7;
            break;
        case VALUE_LEADER:
            result = WorldGetPcCharModelIdFromParty();
            break;
        case VALUE_RANDOM:
            result = WorldRandom();
            break;
        case VALUE_JOINED_1:
            result = g_WorldPartyJoined[0];
            break;
        case VALUE_JOINED_2:
            result = g_WorldPartyJoined[1];
            break;
        case VALUE_LEFT_1:
            result = g_WorldPartyLeft[0];
            break;
        case VALUE_LEFT_2:
            result = g_WorldPartyLeft[1];
        }
    }
    return result;
}

void WorldScriptWriteBank(s32 value) {
    s32 bit;
    s32 byte;
    u8* bytes;

    if (g_WorldScriptValues >= g_WorldScriptStack--) {
        WorldDebugError(62);
    }

    bytes = g_WorldScriptBanks[g_WorldScriptStack->kind & 3];
    switch (g_WorldScriptStack->kind & ~3) {
    case VALUE_BIT:
        bytes = &bytes[g_WorldScriptStack->value >> 3];
        bit = 1 << (g_WorldScriptStack->value & 7);
        *bytes &= ~bit;
        byte = *bytes;
        if (value) {
            byte |= bit;
        }
        *bytes = byte;
        break;
    case VALUE_BYTE:
        bytes[g_WorldScriptStack->value] = (u8)value;
        break;
    case VALUE_WORD:
        bytes = &bytes[g_WorldScriptStack->value];
        if ((uintptr_t)bytes & 1) {
            WorldDebugError(63);
        }
        *(u16*)bytes = value;
        break;
    default:
        WorldDebugError(64);
        break;
    }
    g_WorldScriptStack->value = value;
    g_WorldScriptStack->kind = VALUE_LITERAL;
    g_WorldScriptStack++;
}

// Operators of the scripts. The result replaces the operands on the stack. Only SCRIPT_STORE leaves a second value
// behind it, until the next SCRIPT_CLEAR
void WorldScriptOpcode000Handle(u16 opcode) {
    VECTOR position;
    WorldActor* actor;
    s32 right;
    s32 left;

    switch (opcode) {
    case SCRIPT_NEGATE:
        g_WorldScriptStack->value = -WorldScriptPopStack();
        break;
    case SCRIPT_NOT:
        g_WorldScriptStack->value = WorldScriptPopStack() == 0;
        break;
    case SCRIPT_MULTIPLY:
        right = WorldScriptPopStack();
        g_WorldScriptStack->value = WorldScriptPopStack() * right;
        break;
    case SCRIPT_ADD:
        right = WorldScriptPopStack();
        g_WorldScriptStack->value = WorldScriptPopStack() + right;
        break;
    case SCRIPT_SUBTRACT:
        right = WorldScriptPopStack();
        g_WorldScriptStack->value = WorldScriptPopStack() - right;
        break;
    case SCRIPT_LESS:
        right = WorldScriptPopStack();
        g_WorldScriptStack->value = WorldScriptPopStack() < right;
        break;
    case SCRIPT_GREATER:
        right = WorldScriptPopStack();
        g_WorldScriptStack->value = right < WorldScriptPopStack();
        break;
    case SCRIPT_LESS_OR_EQUAL:
        right = WorldScriptPopStack();
        g_WorldScriptStack->value = right >= WorldScriptPopStack();
        break;
    case SCRIPT_GREATER_OR_EQUAL:
        right = WorldScriptPopStack();
        g_WorldScriptStack->value = WorldScriptPopStack() >= right;
        break;
    case SCRIPT_EQUAL:
        right = WorldScriptPopStack();
        g_WorldScriptStack->value = WorldScriptPopStack() == right;
        break;
    case SCRIPT_NOT_EQUAL:
        right = WorldScriptPopStack();
        g_WorldScriptStack->value = WorldScriptPopStack() != right;
        break;
    case SCRIPT_SHIFT_LEFT:
        right = WorldScriptPopStack();
        g_WorldScriptStack->value = WorldScriptPopStack() << right;
        break;
    case SCRIPT_SHIFT_RIGHT:
        right = WorldScriptPopStack();
        g_WorldScriptStack->value = WorldScriptPopStack() >> right;
        break;
    case SCRIPT_BIT_AND:
        right = WorldScriptPopStack();
        g_WorldScriptStack->value = WorldScriptPopStack() & right;
        break;
    case SCRIPT_BIT_OR:
        right = WorldScriptPopStack();
        g_WorldScriptStack->value = WorldScriptPopStack() | right;
        break;
    case SCRIPT_AND:
        right = WorldScriptPopStack();
        left = WorldScriptPopStack();
        g_WorldScriptStack->value = left && right;
        break;
    case SCRIPT_OR:
        right = WorldScriptPopStack();
        left = WorldScriptPopStack();
        g_WorldScriptStack->value = left || right;
        break;
    case SCRIPT_STORE:
        WorldScriptWriteBank(WorldScriptPopStack());
        break;
    case SCRIPT_DISTANCE_TO_LIGHT:
        WorldLightSelect(WorldScriptPopStack(), -1);
        WorldGetPosFromActiveEntity(&position);
        g_WorldScriptStack->value = WorldGetDistanceToActivePoint(&position) >> 5;
        break;
    case SCRIPT_DISTANCE_TO_MODEL:
        actor = g_WorldActiveActor;
        g_WorldScriptStack->value = 0; // Bug: above the operand, which stays as the result when there is no such actor
        if (WorldSetActiveEntityWithModelId(WorldScriptPopStack())) {
            g_WorldScriptStack->value = WorldGetDistanceBetweenPoints(&g_WorldActiveActor->pos, &actor->pos) >> 4;
        }
        g_WorldActiveActor = actor;
        break;
    case SCRIPT_DISTANCE_TO_POINT: {
        s32 index = WorldScriptPopStack();
        WorldScriptValue* result = g_WorldScriptStack;

        position = g_WorldActiveActor->pos;
        position.vy = 0;
        if (index >= 0 && index < NUM_WORLD_POINTS) {
            result->value = WorldGetDistanceBetweenPoints(&position, &g_WorldScriptPoints[index]) >> 4;
        } else {
            result->value = 0;
        }
        break;
    }
#ifndef RETAIL_JP
    case SCRIPT_DIRECTION_TO_LIGHT:
        WorldLightSelect(WorldScriptPopStack(), -1);
        WorldGetPosFromActiveEntity(&position);
        g_WorldScriptStack->value = WorldGetDirectionToLight(&position) >> 4;
        break;
#endif
    }
    g_WorldScriptStack->kind = VALUE_LITERAL;
    g_WorldScriptStack++;
}

void WorldScriptOpcode100Handle(u16 opcode) {
    if (opcode == SCRIPT_CLEAR) {
        g_WorldScriptStack = g_WorldScriptValues;
        return;
    }
    if (g_WorldScriptStack == NULL || g_WorldScriptActor == NULL) {
        WorldDebugError(61);
    }
    g_WorldScriptStack->kind = opcode;
    (g_WorldScriptStack++)->value = g_WorldScriptCode[g_WorldScriptActor->script++];
}

s32 WorldScriptOpcode200Handle(u16 opcode) {
    WorldActor* actor;
    WorldScriptCall* call;
    s32 stops;
    s16 target;

    stops = 0;
    switch (opcode) {
    case SCRIPT_JUMP:
        target = g_WorldScriptCode[g_WorldScriptActor->script++];
        g_WorldScriptActor->script = target;
        break;
    case SCRIPT_JUMP_IF_NOT:
        target = g_WorldScriptCode[g_WorldScriptActor->script++];
        if (WorldScriptPopStack() == 0) {
            g_WorldScriptActor->script = target;
        }
        break;
    case SCRIPT_RETURN:
        if (g_WorldScriptActor->callDepth != 0) {
            call = &g_WorldScriptActor->calls[--g_WorldScriptActor->callDepth];
            g_WorldScriptActor->script = call->script;
            g_WorldScriptActor->waitFrames = call->waitFrames;
            g_WorldScriptActor->priority = call->priority;
            break;
        }
        g_WorldScriptActor->script = g_WorldScriptActor->priority = 0;
        if (g_WorldScriptSkipsWaits) {
            if (g_WorldScriptActor == &g_WorldSystemActor) {
                for (actor = g_WorldActors; actor != NULL; actor = actor->next) {
                    WorldActorStartScript(actor->model, FUNCTION_END);
                }
            }
        } else {
            if (g_WorldScriptActor == &g_WorldSystemActor) {
                WorldStartEvent(FUNCTION_MAIN);
            } else {
                WorldActorStartScript(g_WorldScriptActor->model, FUNCTION_MAIN);
            }
        }
        stops = 1;
        break;
    default:
        g_WorldScriptActor->calledModel = WorldScriptPopStack();
        if (g_WorldScriptActor->calledModel < NUM_MODELS) {
            WorldActorStartScript(g_WorldScriptActor->calledModel, opcode - SCRIPT_CALL);
        } else {
            g_WorldScriptActor->calledModel = g_WorldActiveActor->model;
            WorldActorStartFunction(opcode - SCRIPT_CALL);
        }
        stops = 1;
    }
    return stops;
}
