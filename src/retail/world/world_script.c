//! PSYQ=3.3 CC1=2.6.3
#include "world_actor.h"
#include "world_camera.h"
#include "world_effects.h"
#include "world_encounters.h"
#include "world_light.h"
#include "world_math.h"
#include "world_model.h"
#include "world_movement.h"
#include "world_render.h"
#include "world_savemap.h"
#include "world_script.h"
#include "world_sound.h"
#include "world_state.h"
#include "world_terrain.h"
#include "world_track.h"
#include "world_ui.h"
#include "world_zolom.h"

#define CHUNK_MASK (CHUNK_SIZE - 1)

enum {
    SCRIPT_ADD_ACTOR = 0x300,
    SCRIPT_SET_PLAYER = 0x302, // the active actor becomes the player
    SCRIPT_SET_SPEED = 0x303,
    SCRIPT_SET_DIRECTION = 0x304,
    SCRIPT_SET_WAIT = 0x305,
    SCRIPT_WAIT_MOVING = 0x306,
    SCRIPT_SET_CONTROL = 0x307,
    SCRIPT_SET_CHUNK = 0x308,
    SCRIPT_SET_POSITION = 0x309,
    SCRIPT_SET_SINK_SPEED = 0x30A,
    SCRIPT_SET_OFFSET = 0x30B,
    SCRIPT_ENTER_ACTOR = 0x30C,
    SCRIPT_STEP_BACK = 0x30D,
    SCRIPT_SET_ANIMATION = 0x30E,
    SCRIPT_SELECT_LIGHT = 0x310,
    SCRIPT_SET_LIGHT_CHUNK = 0x311,
    SCRIPT_SET_LIGHT_POSITION = 0x312,
    SCRIPT_SET_LIGHT_COLOR = 0x313,
    SCRIPT_SET_LIGHT_RANGE = 0x314,
    SCRIPT_SET_SKY_TOP = 0x315,
    SCRIPT_SET_SKY_BOTTOM = 0x316,
    SCRIPT_START_BATTLE = 0x317,
    SCRIPT_ENTER_FIELD = 0x318,
    SCRIPT_SET_MAP_VIEW = 0x319,
    SCRIPT_REMOVE_ACTOR = 0x31A,
    SCRIPT_SET_CONTROL_MODE = 0x31C,
    SCRIPT_PLAY_SOUND = 0x31D,
    SCRIPT_TURN_CAMERA = 0x31E,
    SCRIPT_SET_CAMERA_TURN_SPEED = 0x31F,
    SCRIPT_START_ZOLOM = 0x320,
    SCRIPT_FACE_LIGHT = 0x321,
    SCRIPT_SET_WINDOW = 0x324,
    SCRIPT_SHOW_MESSAGE = 0x325,
    SCRIPT_SHOW_QUESTION = 0x326,
    SCRIPT_WAIT_ANSWER = 0x327,
    SCRIPT_SET_WALK_DIRECTION = 0x328, // the actor looks where it did
    SCRIPT_SET_CAMERA_TILT_SPEED = 0x329,
    SCRIPT_SET_CAMERA_ZOOM_SPEED = 0x32A,
    SCRIPT_SET_ENCOUNTERS = 0x32B,
    SCRIPT_SET_WINDOW_MODE = 0x32C,
    SCRIPT_CLOSE_WINDOW = 0x32D,
    SCRIPT_WAIT_WINDOW_CLOSED = 0x32E,
    SCRIPT_SET_CAMERA_ANGLE = 0x32F,
    SCRIPT_SELECT_ACTOR = 0x330,
    SCRIPT_GET_OFF = 0x331,
    SCRIPT_SEND_CHOCOBO_AWAY = 0x332,
    SCRIPT_FACE_ACTOR = 0x333,
    SCRIPT_WAIT_CALLED = 0x334,
    SCRIPT_LEAVE_VEHICLE = 0x335,
    SCRIPT_SET_FAST_SPEED = 0x336,
    SCRIPT_SET_BRONCO_FLIES = 0x337,
    SCRIPT_SHOW_ACTOR = 0x338,
    SCRIPT_HIDE_ACTOR = 0x339,
    SCRIPT_SET_RISE_SPEED = 0x33A,
    SCRIPT_FADE_OUT = 0x33B,
    SCRIPT_LEAVE_UNDERWATER = 0x33C,
    SCRIPT_RESTART_FROM_FIELD = 0x33D,
    SCRIPT_PLAY_MUSIC = 0x33E,
    SCRIPT_FIND_TRACK = 0x33F,
    SCRIPT_START_TRACK = 0x340,
    SCRIPT_WAIT_TRACK = 0x341,
    SCRIPT_WAIT_TRACK_MOVES = 0x342,
    SCRIPT_RIDE_ACTOR = 0x343,
    SCRIPT_STORE_POINT = 0x344,
    SCRIPT_FACE_POINT = 0x345,
    SCRIPT_SET_MODEL = 0x346,
    SCRIPT_MOVE_TO_ACTOR = 0x347,
    SCRIPT_FADE_IN = 0x348,
    SCRIPT_SET_PROGRESS = 0x349,
    SCRIPT_START_EFFECT = 0x34A,
    SCRIPT_SET_CHOCOBO_KIND = 0x34B,
    SCRIPT_SET_SUBMARINE_COLOR = 0x34C,
    SCRIPT_START_SMOKE = 0x34D,
    SCRIPT_STOP_SMOKE = 0x34E,
    SCRIPT_SET_HEIGHT = 0x34F,
    SCRIPT_SET_METEOR = 0x350,
    SCRIPT_SET_MUSIC_VOLUME = 0x351,
    SCRIPT_SET_SHAKING = 0x352,
    SCRIPT_RESTORE_POSITION = 0x353,
    SCRIPT_SET_ENTERABLE = 0x354,
    SCRIPT_START_COUNTDOWN = 0x355
};

// Runs one of the commands 0x300 to 0x355 of the scripts; returns 1 when the script has to wait
s32 WorldScriptOpcode300Handle(u16 opcode) {
    SVECTOR step;
    RECT window;
    VECTOR position;
    WorldActor* actor;
    s32 value;
    s32 first;
    s32 second;
    s32 speed;
    s32 third;

    if (g_WorldActiveActor == NULL) {
        WorldDebugError(0x43);
    }
    switch (opcode) {
    case SCRIPT_ADD_ACTOR:
        value = WorldScriptPopStack();
        if (!WorldSetActiveEntityWithModelId(value)) {
            WorldInsertInEntityStructList();
            WorldInitActiveEntityStruct(value);
            WorldActorStartScript(value, FUNCTION_START);
        }
        break;
    case SCRIPT_RIDE_ACTOR:
        WorldScriptPushToStoreStack(g_WorldActiveActor->model);
        actor = g_WorldActiveActor;
        WorldUnlinkEntityFromAll(actor);
        value = WorldScriptPopStack();
        if (!WorldSetActiveEntityWithModelId(value)) {
            WorldInsertInEntityStructList();
            WorldInitActiveEntityStruct(value);
        }
        g_WorldActiveActor->rider = actor;
        g_WorldActiveActor->flags |= ACTOR_VISIBLE;
        break;
    case SCRIPT_SET_PLAYER:
        WorldSetActiveEntityAsPcEntity();
        WorldSetPlayerDirection(g_WorldPlayer->direction);
        break;
    case SCRIPT_SELECT_ACTOR:
        WorldSetActiveEntityWithModelId(WorldScriptPopStack());
        break;
    case SCRIPT_SET_MODEL:
        g_WorldActiveActor->model = WorldScriptPopStack();
        break;
    case SCRIPT_SET_CONTROL:
        WorldSetInputOn(WorldScriptPopStack(), INPUT_OFF_SCRIPT);
        break;
    case SCRIPT_SET_FAST_SPEED:
        g_WorldActiveActor->walkSpeed = WorldScriptPopStack();
        g_WorldActiveActor->flags |= ACTOR_FAST;
        break;
    case SCRIPT_SET_SPEED:
        g_WorldActiveActor->walkSpeed = WorldScriptPopStack();
        g_WorldActiveActor->flags &= ~ACTOR_FAST;
        break;
    case SCRIPT_SET_DIRECTION:
        g_WorldActiveActor->walkDirection = g_WorldActiveActor->direction =
            (WorldScriptPopStack() << 4) & (FULL_TURN - 1);
        if (g_WorldActiveActor == g_WorldPlayer) {
            WorldSetPlayerDirection(g_WorldActiveActor->direction);
        }
        break;
    case SCRIPT_SET_WALK_DIRECTION:
        g_WorldActiveActor->walkDirection = (WorldScriptPopStack() << 4) & (FULL_TURN - 1);
        break;
    case SCRIPT_FACE_ACTOR:
        actor = g_WorldActiveActor;
        value = WorldScriptPopStack() << 4;
        if (g_WorldActiveActor != NULL && WorldSetActiveEntityWithModelId(WorldScriptPopStack())) {
            actor->direction = WorldGetRotBetweenPoints(&actor->pos, &g_WorldActiveActor->pos) + value;
        }
        g_WorldActiveActor = actor;
        break;
    case SCRIPT_STORE_POINT:
        value = WorldScriptPopStack();
        if (value >= 0 && value < NUM_WORLD_POINTS) {
            g_WorldScriptPoints[value] = g_WorldActiveActor->pos;
            g_WorldScriptPoints[value].vy = 0;
        }
        break;
    case SCRIPT_FACE_POINT:
        value = WorldScriptPopStack();
        if (value >= 0 && value < NUM_WORLD_POINTS) {
            g_WorldActiveActor->walkDirection = g_WorldActiveActor->direction =
                WorldGetRotBetweenPoints(&g_WorldActiveActor->pos, &g_WorldScriptPoints[value]);
        }
        break;
    case SCRIPT_SET_CHUNK:
        second = WorldScriptPopStack();
        first = WorldScriptPopStack();
        g_WorldActiveActor->pos.vx &= CHUNK_MASK;
        g_WorldActiveActor->pos.vx |= (first << CHUNK_SHIFT);
        g_WorldActiveActor->pos.vz &= CHUNK_MASK;
        g_WorldActiveActor->pos.vz |= (second << CHUNK_SHIFT);
        if (g_WorldActiveActor->pos.vx != g_WorldActiveActor->previous.vx ||
            g_WorldActiveActor->pos.vz != g_WorldActiveActor->previous.vz) {
            g_WorldActiveActor->flags |= ACTOR_MOVED;
        }
        break;
    case SCRIPT_SET_POSITION:
        second = WorldScriptPopStack();
        first = WorldScriptPopStack();
        g_WorldActiveActor->pos.vx &= ~CHUNK_MASK;
        g_WorldActiveActor->pos.vx |= (first & CHUNK_MASK);
        g_WorldActiveActor->pos.vz &= ~CHUNK_MASK;
        g_WorldActiveActor->pos.vz |= (second & CHUNK_MASK);
        if (g_WorldActiveActor->pos.vx != g_WorldActiveActor->previous.vx ||
            g_WorldActiveActor->pos.vz != g_WorldActiveActor->previous.vz) {
            g_WorldActiveActor->flags |= ACTOR_MOVED;
        }
        break;
    case SCRIPT_MOVE_TO_ACTOR:
        actor = g_WorldActiveActor;
        if (actor != NULL && WorldSetActiveEntityWithModelId(WorldScriptPopStack())) {
            actor->pos = g_WorldActiveActor->pos;
            actor->previous = g_WorldActiveActor->previous;
            actor->flags |= ACTOR_MOVED;
        }
        g_WorldActiveActor = actor;
        break;
    case SCRIPT_SET_ANIMATION:
        if (WorldScriptPopStack()) {
            g_WorldActiveActor->flags &= ~ACTOR_HOLDS_FRAME;
        } else {
            g_WorldActiveActor->flags |= ACTOR_HOLDS_FRAME;
        }
        g_WorldActiveActor->animation = WorldScriptPopStack();
        g_WorldActiveActor->frame = 0;
        break;
    case SCRIPT_RESTORE_POSITION:
        WorldSetPcEntityPosAndAltPos(&g_WorldSavedPosition);
        break;
    case SCRIPT_SET_SINK_SPEED:
        g_WorldActiveActor->sinkSpeed = WorldScriptPopStack();
        break;
    case SCRIPT_SET_OFFSET:
        g_WorldActiveActor->offsetY = WorldScriptPopStack();
        break;
    case SCRIPT_SET_RISE_SPEED:
        g_WorldActiveActor->riseSpeed = WorldScriptPopStack();
        g_WorldActiveActor->flags |= ACTOR_FLIES;
        break;
    case SCRIPT_SET_HEIGHT:
        g_WorldActiveActor->pos.vy = WorldScriptPopStack();
        g_WorldActiveActor->flags |= ACTOR_FLIES;
        break;
    case SCRIPT_STEP_BACK:
        WorldActorStepBack();
        break;
    case SCRIPT_ENTER_ACTOR:
        if (WorldIsActiveEntitySeparateFromPcEntity()) {
            WorldPlayerEnter(1);
        }
        break;
    case SCRIPT_REMOVE_ACTOR:
        WorldActiveActorFree();
        break;
    case SCRIPT_SHOW_ACTOR:
        g_WorldActiveActor->flags &= ~ACTOR_HIDDEN;
        break;
    case SCRIPT_HIDE_ACTOR:
        g_WorldActiveActor->flags |= ACTOR_HIDDEN;
        break;
    case SCRIPT_FADE_IN:
        second = WorldScriptPopStack();
        WorldSetFadeIn(WorldScriptPopStack(), second);
        break;
    case SCRIPT_FADE_OUT:
        second = WorldScriptPopStack();
        WorldSetFadeOut(WorldScriptPopStack(), second);
        break;
    case SCRIPT_SELECT_LIGHT:
        second = WorldScriptPopStack();
        WorldLightSelect(WorldScriptPopStack(), second);
        break;
    case SCRIPT_SET_LIGHT_CHUNK:
        second = WorldScriptPopStack();
        WorldSetActivePointMeshCoords(WorldScriptPopStack(), second);
        break;
    case SCRIPT_SET_LIGHT_POSITION:
        second = WorldScriptPopStack();
        WorldSetActivePointCoordsInMesh(WorldScriptPopStack(), second);
        break;
    case SCRIPT_SET_LIGHT_COLOR:
        third = WorldScriptPopStack();
        second = WorldScriptPopStack();
        WorldSetActivePointColour(WorldScriptPopStack(), second, third);
        break;
    case SCRIPT_SET_LIGHT_RANGE:
        WorldLightSetRadius(WorldScriptPopStack());
        WorldLightSetRange(WorldScriptPopStack());
        break;
    case SCRIPT_SET_SKY_TOP:
        third = WorldScriptPopStack();
        second = WorldScriptPopStack();
        WorldLightSetSkyTop(WorldScriptPopStack(), second, third);
        break;
    case SCRIPT_SET_SKY_BOTTOM:
        third = WorldScriptPopStack();
        second = WorldScriptPopStack();
        WorldLightSetSkyBottom(WorldScriptPopStack(), second, third);
        break;
    case SCRIPT_SET_CONTROL_MODE:
        WorldSetControlMode(WorldScriptPopStack());
        break;
    case SCRIPT_TURN_CAMERA:
        WorldSetDesiredCamRot(WorldScriptPopStack() << 4);
        break;
    case SCRIPT_SET_CAMERA_ANGLE:
        WorldSetCamRot(WorldScriptPopStack() << 4);
        break;
    case SCRIPT_SET_CAMERA_TURN_SPEED:
        WorldSetCameraTurnSpeed(WorldScriptPopStack());
        break;
    case SCRIPT_SET_CAMERA_TILT_SPEED:
        WorldSetCameraTiltSpeed(WorldScriptPopStack());
        break;
    case SCRIPT_SET_CAMERA_ZOOM_SPEED:
        WorldSetCameraZoomSpeed(WorldScriptPopStack());
        break;
    case SCRIPT_SET_SHAKING:
        WorldSetShaking(WorldScriptPopStack());
        break;
    case SCRIPT_PLAY_SOUND:
        WorldPlaySound(WorldScriptPopStack());
        break;
    case SCRIPT_START_ZOLOM:
        WorldZolomStart();
        break;
    case SCRIPT_START_BATTLE:
        WorldSetMusicForced(1);
        PlayMusicTrack(MUSIC_BATTLE);
        WorldStartBattle(WorldScriptPopStack());
        break;
#ifdef WORLD_BATTLE_HAS_TIMER
    case SCRIPT_START_COUNTDOWN:
        WorldStartCountdown(WorldScriptPopStack());
        break;
#endif
    case SCRIPT_SET_ENCOUNTERS:
        WorldSetEncounters(WorldScriptPopStack());
        break;
    case SCRIPT_ENTER_FIELD:
        second = WorldScriptPopStack();
        WorldEnterField(WORLD_ENTRANCE_CODE(WorldScriptPopStack(), second));
        break;
    case SCRIPT_RESTART_FROM_FIELD:
        WorldRestartFromField(WorldScriptPopStack());
        break;
    case SCRIPT_SET_MAP_VIEW:
        WorldSetCamViewAndMode(WorldScriptPopStack());
        break;
    case SCRIPT_SET_WAIT:
        g_WorldScriptActor->waitFrames = WorldScriptPopStack();
        break;
    case SCRIPT_GET_OFF:
        WorldPlayerGetOff();
        break;
    case SCRIPT_LEAVE_UNDERWATER:
        WorldSubmarineFloatToPlanet();
        break;
    case SCRIPT_LEAVE_VEHICLE:
        WorldPlayerLeaveVehicle();
        break;
    case SCRIPT_SET_ENTERABLE:
        if (WorldScriptPopStack()) {
            g_WorldActiveActor->flags &= ~ACTOR_IGNORED;
        } else {
            g_WorldActiveActor->flags |= ACTOR_IGNORED;
        }
        break;
    case SCRIPT_SEND_CHOCOBO_AWAY:
        g_WorldActiveActor->flags |= ACTOR_IGNORED;
        WorldTrackSetEvent(TRACK_EVENT_CHOCOBO);
        break;
    case SCRIPT_SET_BRONCO_FLIES:
        WorldSetBroncoFlies(WorldScriptPopStack());
        break;
    case SCRIPT_SET_CHOCOBO_KIND:
        value = WorldScriptPopStack();
        WorldSetChocoboKind(value);
        WorldApplyModelLightingById(MODEL_CHOCOBO, value);
        break;
    case SCRIPT_SET_SUBMARINE_COLOR:
        WorldApplyModelLightingById(MODEL_SUBMARINE, WorldScriptPopStack() + 5); // after those of the chocobos
        break;
    case SCRIPT_FACE_LIGHT:
        if (g_WorldActiveActor != NULL) {
            WorldLightSelect(WorldScriptPopStack(), -1);
            WorldGetPosFromActiveEntity(&position);
            g_WorldActiveActor->walkDirection = g_WorldActiveActor->direction = g_WorldActiveActor->angle =
                WorldGetDirectionToLight(&position);
            g_WorldActiveActor->turn = 0;
        }
        break;
    case SCRIPT_SET_PROGRESS:
        WorldSetProgress(WorldScriptPopStack());
        break;
    case SCRIPT_START_EFFECT:
        WorldEffectStart(g_WorldActiveActor, WorldScriptPopStack());
        break;
    case SCRIPT_START_SMOKE:
        third = WorldScriptPopStack();
        second = WorldScriptPopStack();
        value = WorldScriptPopStack();
        if (g_WorldActiveActor != NULL) {
            WorldSmokeStart(value, g_WorldActiveActor->model, second, third);
        }
        break;
    case SCRIPT_STOP_SMOKE:
        WorldSmokeStop(WorldScriptPopStack());
        break;
    case SCRIPT_SET_METEOR:
        WorldSetMeteorVisible(WorldScriptPopStack());
        break;
    case SCRIPT_PLAY_MUSIC:
        WorldSetMusicForced(1);
        value = WorldScriptPopStack();
        PlayMusicTrack(value); // Bug: 0 reads the word before g_WorldMusicTracks, but no script passes it
        if (value) {
            WorldSetMusicForced(0);
        }
        break;
    case SCRIPT_SET_MUSIC_VOLUME:
        WorldSetMusicVolume(WorldScriptPopStack());
        break;
    case SCRIPT_SET_WINDOW:
        window.h = WorldScriptPopStack();
        window.w = WorldScriptPopStack();
        window.y = WorldScriptPopStack();
        window.x = WorldScriptPopStack();
        WorldDialogSetPosAndSize(&window);
        break;
    case SCRIPT_SET_WINDOW_MODE:
        second = WorldScriptPopStack();
        WorldDialogSetStyle(WorldScriptPopStack(), second);
        break;
    case SCRIPT_SHOW_MESSAGE:
        WorldDialogShowMessage(WorldScriptPopStack());
        break;
    case SCRIPT_SHOW_QUESTION:
        third = WorldScriptPopStack();
        second = WorldScriptPopStack();
        WorldDialogShowQuestion(WorldScriptPopStack(), second, third);
        break;
    // Bug: the next four move the script of the active actor back, not the running one. They differ only when the
    // script has selected another actor in the same frame
    case SCRIPT_WAIT_ANSWER:
        if (WorldDialogGetAnswer() < 0 && !g_WorldScriptSkipsWaits) {
            g_WorldActiveActor->script--;
            return 1;
        }
        break;
    case SCRIPT_CLOSE_WINDOW:
        if (!g_WorldScriptSkipsWaits) {
            value = WorldDialogClose();
            g_WorldActiveActor->script -= value;
            return value;
        }
        break;
    case SCRIPT_WAIT_WINDOW_CLOSED:
        if (!g_WorldScriptSkipsWaits) {
            value = WorldDialogIsOpen();
            g_WorldActiveActor->script -= value;
            return value;
        }
        break;
    case SCRIPT_WAIT_CALLED:
        if (!g_WorldScriptSkipsWaits) {
            actor = g_WorldActiveActor;
            WorldSetActiveEntityWithModelId(g_WorldScriptActor->calledModel);
            value = g_WorldActiveActor->priority != 0;
            g_WorldActiveActor = actor;
            actor->script -= value;
            return value;
        }
        break;
    case SCRIPT_FIND_TRACK:
        WorldTrackRequestRestart();
        break;
    case SCRIPT_WAIT_TRACK:
        if (!g_WorldScriptSkipsWaits) {
            value = WorldTrackGetState() == 0;
            g_WorldScriptActor->script -= value;
            return value;
        }
        break;
    case SCRIPT_START_TRACK:
        WorldTrackStart(WorldScriptPopStack());
        break;
    case SCRIPT_WAIT_TRACK_MOVES:
        if (!g_WorldScriptSkipsWaits) {
            value = WorldTrackIsMoving();
            g_WorldScriptActor->script -= value;
            return value;
        }
        break;
    case SCRIPT_WAIT_MOVING:
        if (g_WorldScriptMoved) {
            g_WorldScriptActor->script--;
            return 1;
        }
        if (--g_WorldScriptActor->waitFrames) {
            g_WorldScriptActor->script--;
        } else {
            g_WorldScriptMoved = 1;
        }
        step.vx = step.vy = 0;
        speed = g_WorldActiveActor->walkSpeed;
        if (g_WorldActiveActor->flags & ACTOR_FAST) {
            speed <<= 4;
        }
        step.vz = speed;
        WorldRotateVectorByYAngle(&step, g_WorldActiveActor->walkDirection);
        WorldMoveActiveEntity(step.vx, step.vz);
        g_WorldActiveActor->offsetY -= g_WorldActiveActor->sinkSpeed;
        g_WorldActiveActor->pos.vy += g_WorldActiveActor->riseSpeed;
        return g_WorldScriptActor->waitFrames != 0;
    }
    return 0;
}
