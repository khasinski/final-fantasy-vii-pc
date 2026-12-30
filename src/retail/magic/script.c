//! PSYQ=3.3 CC1=2.6.3

#include "effect.h"
#include "camera.h"
#if !defined(CAM_ARC) && !defined(CAM_NO_RELEASE)
#include "camera_script.h" // CAM_OP_PROJECTION and CAM_OP_RELEASE
#endif

// Runs a camera script (camera_script.h): one path for the eye and one for the point it looks at. Choco0UpdateCamera in
// the Previews demo is an early form of it. Each overlay has its own copy, and the units script_*.c set what differs:
// - Older scripts end at DETACH (CAM_NO_RELEASE) or have RELEASE as opcode 8 (CAM_NO_PROJECTION). Later ones have the
//   projection there and RELEASE at 9. knights puts two arcs before ATTACH (CAM_ARC), which moves the last four. Its
//   ATTACH counts the knights, so actor 0 does not stand for the caster.
// - CAM_FIXED_EASE: always the same easing. CAM_REPEAT_EASE: the operand counts the sines. Else MagicEaseCamera.
// - CAM_LOCAL_ATTACH, CAM_LOCAL_DETACH: the command converts the position from the scene to the actor or back, so that
//   the camera does not jump. Without them the numbers stay and count from the new origin.
// - CAM_LOCAL_ATTACH for the target and CAM_LOCAL_EYE for the eye also add the position to the actor's in the space of
//   the scene, not in that of the battle.
// - CAM_DETACHED: satan runs it in the list of BattleDetachedRegister and stops it with a flag of its scene.
#ifdef CAM_ARC
#define CAM_OP_ARC_TO 6
#define CAM_OP_ARC_TO_COUNTER_EASE 7 // the same arc, but the way to the side is eased the other way round
#define CAM_ATTACH_OP 8
#define CAM_DETACH_OP 9
#define CAM_OP_PROJECTION 10
#define CAM_OP_RELEASE 11
#else
#define CAM_ATTACH_OP CAM_OP_ATTACH
#define CAM_DETACH_OP CAM_OP_DETACH
#endif

typedef struct {
    s16 opcode;
    s16 framesLeft;
    union {
        struct {
            s32 distance; // to the other path
            s32 distanceStep;
        } dolly;
        struct {
            s32 progress; // 0 to 0x1000
            s32 progressStep;
        } ease;
    } u;
    s16 actorIndex; // -1: attached to none
    s16 partIndex;  // -1: the actor itself
    SVECTOR pos;
    SVECTOR startPos; // the acceleration for CAM_OP_ACCEL_TO, the moving point on the line for CAM_OP_DOLLY_TO
    SVECTOR step;     // the whole displacement for CAM_OP_EASE_TO and the arcs
#ifndef CAM_FIXED_EASE
    s16 ease;
#endif
#ifdef CAM_ARC
    s16 bend; // how far an arc goes to the side, 0x1000 is the horizontal length of the way
#endif
} MagicCameraPath;

MagicCameraPath g_MagicEye;
MagicCameraPath g_MagicTarget;
MagicCameraPath* g_MagicPath;
MagicCameraPath* g_MagicOther;

// RELEASE advances the timer without overwriting the corresponding vector.
#ifdef CAM_OP_RELEASE
#define CAM_WRITES(path) ((path).opcode != CAM_OP_RELEASE)
#else
#define CAM_WRITES(path) 1
#endif

// Some overlays extrapolate for this move's duration rather than
// the number of frames left on the other path.
#ifdef CAM_DOLLY_CURRENT
#define CAM_DOLLY_FRAMES g_MagicPath->framesLeft
#else
#define CAM_DOLLY_FRAMES g_MagicOther->framesLeft
#endif

#ifdef CAM_DETACHED
extern MagicCameraEffect g_BattleDetachedSlots[];
s32 g_MagicFlags;
#define SCENE_SECOND_PART 0x80 // as in satan.h, whose slots have another type
#endif

#define CAM_READ_DISPLACEMENT()                                                                                        \
    {                                                                                                                  \
        g_MagicPath->u.ease.progress = 0;                                                                              \
        g_MagicPath->startPos.vx = g_MagicPath->pos.vx;                                                                \
        g_MagicPath->startPos.vy = g_MagicPath->pos.vy;                                                                \
        g_MagicPath->startPos.vz = g_MagicPath->pos.vz;                                                                \
        g_MagicPath->u.ease.progressStep = 0x1000 / g_MagicPath->framesLeft;                                           \
        g_MagicPath->step.vx = *effect->script++ - g_MagicPath->pos.vx;                                                \
        g_MagicPath->step.vy = *effect->script++ - g_MagicPath->pos.vy;                                                \
        g_MagicPath->step.vz = *effect->script++ - g_MagicPath->pos.vz;                                                \
    }

#ifdef CAM_ARC
// A half sine adds displacement perpendicular to the horizontal motion. "easing" is for this part only, the forward
// progress always uses the script value.
#define CAM_STEP_ARC(easing)                                                                                           \
    {                                                                                                                  \
        t = g_MagicPath->u.ease.progress += g_MagicPath->u.ease.progressStep;                                          \
        side = rsin(MagicEaseCamera(t, (easing)) / 2);                                                                 \
        side = (side * g_MagicPath->bend) >> 12;                                                                       \
        t = MagicEaseCamera(t, g_MagicPath->ease);                                                                     \
        g_MagicPath->pos.vx =                                                                                          \
            g_MagicPath->startPos.vx + ((g_MagicPath->step.vx * t) >> 12) - ((g_MagicPath->step.vz * side) >> 12);     \
        g_MagicPath->pos.vy = g_MagicPath->startPos.vy + ((g_MagicPath->step.vy * t) >> 12);                           \
        g_MagicPath->pos.vz =                                                                                          \
            g_MagicPath->startPos.vz + ((g_MagicPath->step.vz * t) >> 12) + ((g_MagicPath->step.vx * side) >> 12);     \
    }
#endif

void MagicUpdateCamera(void) {
    MagicCameraEffect* effect;
    SVECTOR* delta;
    SVECTOR* otherEnd;
    VECTOR* worldPos; // for CAM_OP_DOLLY_TO the way to the other path
    s32 i;
    u16 command;
    s32 t;
#ifdef CAM_ARC
    s32 side;
#endif
#ifdef CAM_REPEAT_EASE
    s32 pass;
#endif
    u8 unused[0x100]; // the original reserves this space
    s32 flag;

#ifdef CAM_DETACHED
    effect = CURRENT_DETACHED;
    if (g_MagicFlags & SCENE_SECOND_PART) {
        effect->startFrame = EFFECT_DONE;
        return;
    }
#endif
    otherEnd = (SVECTOR*)getScratchAddr(2);
    worldPos = (VECTOR*)getScratchAddr(4);
#ifndef CAM_DETACHED
    effect = CURRENT_EFFECT;
#endif
    delta = (SVECTOR*)getScratchAddr(0);
#ifdef CAM_NO_RELEASE
    // lamu does not write the view while the battle is paused, just as odin1 and siva (CAM_RECHECK_PAUSE).
    if (g_BattlePaused) {
        return;
    }
    {
#else
    if (g_BattlePaused == 0) {
#endif
        if (effect->started == 0) {
            g_MagicEye.actorIndex = -1;
            g_MagicTarget.actorIndex = -1;
            g_MagicEye.framesLeft = 0;
            g_MagicTarget.framesLeft = 0;
            effect->started = 1;
        }
        while (g_MagicEye.framesLeft == 0 || g_MagicTarget.framesLeft == 0) {
            command = *effect->script++;
            if (command & CAM_EYE) {
                g_MagicPath = &g_MagicEye;
                g_MagicOther = &g_MagicTarget;
            } else {
                g_MagicPath = &g_MagicTarget;
                g_MagicOther = &g_MagicEye;
            }
            g_MagicPath->opcode = command & ~(CAM_EYE | CAM_TARGET);
            switch (g_MagicPath->opcode) {
#ifndef CAM_OP_RELEASE
            case CAM_OP_HOLD:
                g_MagicPath->framesLeft = MagicReadScriptValue(&effect->script);
                break;
#endif
            case CAM_OP_SET_POS:
                g_MagicPath->pos.vx = *effect->script++;
                g_MagicPath->pos.vy = *effect->script++;
                g_MagicPath->pos.vz = *effect->script++;
                break;
            case CAM_OP_MOVE_TO:
                g_MagicPath->framesLeft = MagicReadScriptValue(&effect->script);
                g_MagicPath->step.vx = (*effect->script++ - g_MagicPath->pos.vx) / g_MagicPath->framesLeft;
                g_MagicPath->step.vy = (*effect->script++ - g_MagicPath->pos.vy) / g_MagicPath->framesLeft;
                g_MagicPath->step.vz = (*effect->script++ - g_MagicPath->pos.vz) / g_MagicPath->framesLeft;
                break;
            case CAM_OP_DOLLY_TO:
                delta->vx = g_MagicOther->pos.vx - g_MagicPath->pos.vx;
                delta->vy = g_MagicOther->pos.vy - g_MagicPath->pos.vy;
                delta->vz = g_MagicOther->pos.vz - g_MagicPath->pos.vz;
                g_MagicPath->u.dolly.distance =
                    SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz);
                g_MagicPath->startPos = g_MagicPath->pos;
                g_MagicPath->framesLeft = MagicReadScriptValue(&effect->script);
                delta->vx = *effect->script++;
                delta->vy = *effect->script++;
                delta->vz = *effect->script++;
                g_MagicPath->step.vx = (delta->vx - g_MagicPath->pos.vx) / g_MagicPath->framesLeft;
                g_MagicPath->step.vy = (delta->vy - g_MagicPath->pos.vy) / g_MagicPath->framesLeft;
                g_MagicPath->step.vz = (delta->vz - g_MagicPath->pos.vz) / g_MagicPath->framesLeft;
                if (g_MagicOther->opcode == CAM_OP_MOVE_TO) {
                    otherEnd->vx = g_MagicOther->pos.vx + g_MagicOther->step.vx * CAM_DOLLY_FRAMES;
                    otherEnd->vy = g_MagicOther->pos.vy + g_MagicOther->step.vy * CAM_DOLLY_FRAMES;
                    otherEnd->vz = g_MagicOther->pos.vz + g_MagicOther->step.vz * CAM_DOLLY_FRAMES;
                } else {
                    otherEnd->vx = g_MagicOther->pos.vx;
                    otherEnd->vy = g_MagicOther->pos.vy;
                    otherEnd->vz = g_MagicOther->pos.vz;
                }
                delta->vx -= otherEnd->vx;
                delta->vy -= otherEnd->vy;
                delta->vz -= otherEnd->vz;
                g_MagicPath->u.dolly.distanceStep =
                    (SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz) -
                     g_MagicPath->u.dolly.distance) /
                    g_MagicPath->framesLeft;
                break;
            case CAM_OP_ACCEL_TO:
                g_MagicPath->framesLeft = MagicReadScriptValue(&effect->script);
                delta->vx = *effect->script++ - g_MagicPath->pos.vx;
                delta->vy = *effect->script++ - g_MagicPath->pos.vy;
                delta->vz = *effect->script++ - g_MagicPath->pos.vz;
                g_MagicPath->startPos.vx = ((delta->vx - g_MagicPath->step.vx * g_MagicPath->framesLeft) * 2) /
                                           (g_MagicPath->framesLeft * g_MagicPath->framesLeft);
                g_MagicPath->startPos.vy = ((delta->vy - g_MagicPath->step.vy * g_MagicPath->framesLeft) * 2) /
                                           (g_MagicPath->framesLeft * g_MagicPath->framesLeft);
                g_MagicPath->startPos.vz = ((delta->vz - g_MagicPath->step.vz * g_MagicPath->framesLeft) * 2) /
                                           (g_MagicPath->framesLeft * g_MagicPath->framesLeft);
                break;
            case CAM_OP_EASE_TO:
                g_MagicPath->framesLeft = MagicReadScriptValue(&effect->script);
#ifndef CAM_FIXED_EASE
                g_MagicPath->ease = *effect->script++;
#endif
                CAM_READ_DISPLACEMENT();
                break;
#ifdef CAM_ARC
            case CAM_OP_ARC_TO:
            case CAM_OP_ARC_TO_COUNTER_EASE:
                g_MagicPath->framesLeft = MagicReadScriptValue(&effect->script);
                g_MagicPath->ease = *effect->script++;
                g_MagicPath->bend = *effect->script++;
                CAM_READ_DISPLACEMENT();
                break;
#endif
            case CAM_ATTACH_OP:
                g_MagicPath->actorIndex = *effect->script++;
#ifndef CAM_ARC
                if (g_MagicPath->actorIndex == 0) {
                    g_MagicPath->actorIndex = effect->actor;
                }
#endif
                g_MagicPath->partIndex = *effect->script++;
#ifdef CAM_LOCAL_ATTACH
                MagicGetCameraAnchor(g_MagicPath->actorIndex, g_MagicPath->partIndex, effect->scene, delta);
                g_MagicPath->pos.vx -= delta->vx;
                g_MagicPath->pos.vy -= delta->vy;
                g_MagicPath->pos.vz -= delta->vz;
#endif
                break;
            case CAM_DETACH_OP:
#ifdef CAM_LOCAL_DETACH
                MagicGetCameraAnchor(g_MagicPath->actorIndex, g_MagicPath->partIndex, effect->scene, delta);
                g_MagicPath->pos.vx += delta->vx;
                g_MagicPath->pos.vy += delta->vy;
                g_MagicPath->pos.vz += delta->vz;
#endif
                g_MagicPath->actorIndex = -1;
                break;
#ifdef CAM_OP_RELEASE
            case CAM_OP_HOLD:
            case CAM_OP_RELEASE:
                g_MagicPath->framesLeft = MagicReadScriptValue(&effect->script);
                break;
#endif
#ifdef CAM_OP_PROJECTION
            case CAM_OP_PROJECTION:
                g_BattleProjection = *effect->script++;
                break;
#endif
            default:
                effect->startFrame = EFFECT_DONE;
                return;
            }
        }
        g_MagicPath = &g_MagicEye;
        g_MagicOther = &g_MagicTarget;
        for (i = 0; i < 2; i++) {
            switch (g_MagicPath->opcode) {
            case CAM_OP_HOLD:
            case CAM_OP_SET_POS:
                break;
            case CAM_OP_ACCEL_TO:
                g_MagicPath->step.vx += g_MagicPath->startPos.vx;
                g_MagicPath->step.vy += g_MagicPath->startPos.vy;
                g_MagicPath->step.vz += g_MagicPath->startPos.vz;
                // fall through
            case CAM_OP_MOVE_TO:
                g_MagicPath->pos.vx += g_MagicPath->step.vx;
                g_MagicPath->pos.vy += g_MagicPath->step.vy;
                g_MagicPath->pos.vz += g_MagicPath->step.vz;
                break;
            case CAM_OP_DOLLY_TO:
                g_MagicPath->startPos.vx += g_MagicPath->step.vx;
                g_MagicPath->startPos.vy += g_MagicPath->step.vy;
                g_MagicPath->startPos.vz += g_MagicPath->step.vz;
                g_MagicPath->u.dolly.distance += g_MagicPath->u.dolly.distanceStep;
                worldPos->vx = g_MagicOther->pos.vx - g_MagicPath->startPos.vx;
                worldPos->vy = g_MagicOther->pos.vy - g_MagicPath->startPos.vy;
                worldPos->vz = g_MagicOther->pos.vz - g_MagicPath->startPos.vz;
                VectorNormalS(worldPos, delta);
                g_MagicPath->pos.vx = g_MagicOther->pos.vx - ((delta->vx * g_MagicPath->u.dolly.distance) >> 12);
                g_MagicPath->pos.vy = g_MagicOther->pos.vy - ((delta->vy * g_MagicPath->u.dolly.distance) >> 12);
                g_MagicPath->pos.vz = g_MagicOther->pos.vz - ((delta->vz * g_MagicPath->u.dolly.distance) >> 12);
                break;
            case CAM_OP_EASE_TO:
                t = g_MagicPath->u.ease.progress += g_MagicPath->u.ease.progressStep;
#ifdef CAM_FIXED_EASE
                t = rsin(rsin(t / 4) / 4);
#else
#ifdef CAM_REPEAT_EASE
                for (pass = 0; pass < g_MagicPath->ease; pass++) {
                    t = rsin(t / 4);
                }
#else
                t = MagicEaseCamera(t, g_MagicPath->ease);
#endif
#endif
                g_MagicPath->pos.vx = g_MagicPath->startPos.vx + ((g_MagicPath->step.vx * t) >> 12);
                g_MagicPath->pos.vy = g_MagicPath->startPos.vy + ((g_MagicPath->step.vy * t) >> 12);
                g_MagicPath->pos.vz = g_MagicPath->startPos.vz + ((g_MagicPath->step.vz * t) >> 12);
                break;
#ifdef CAM_ARC
            case CAM_OP_ARC_TO:
                CAM_STEP_ARC(g_MagicPath->ease);
                break;
            case CAM_OP_ARC_TO_COUNTER_EASE:
                CAM_STEP_ARC(-g_MagicPath->ease);
                break;
#endif
            }
            g_MagicPath->framesLeft--;
            g_MagicPath = &g_MagicTarget;
            g_MagicOther = &g_MagicEye;
        }
    }
#ifdef CAM_RECHECK_PAUSE
    // odin1 and siva read the pause flag again before they write the view.
    if (g_BattlePaused != 0) {
        return;
    }
#endif
    if (effect->scene) {
        if (CAM_WRITES(g_MagicEye)) {
            SetRotMatrix(effect->scene);
            SetTransMatrix(effect->scene);
            if (g_MagicEye.actorIndex == -1) {
                RotTrans(&g_MagicEye.pos, worldPos, &flag);
                g_BattleCameraPos.vx = worldPos->vx;
                g_BattleCameraPos.vy = worldPos->vy;
                g_BattleCameraPos.vz = worldPos->vz;
            } else {
#ifdef CAM_LOCAL_EYE
                MagicGetCameraAnchor(g_MagicEye.actorIndex, g_MagicEye.partIndex, effect->scene, delta);
                delta->vx += g_MagicEye.pos.vx;
                delta->vy += g_MagicEye.pos.vy;
                delta->vz += g_MagicEye.pos.vz;
                SetRotMatrix(effect->scene);
                SetTransMatrix(effect->scene);
                RotTrans(delta, worldPos, &flag);
                g_BattleCameraPos.vx = worldPos->vx;
                g_BattleCameraPos.vy = worldPos->vy;
                g_BattleCameraPos.vz = worldPos->vz;
#else
                ApplyRotMatrix(&g_MagicEye.pos, worldPos);
                if (g_MagicEye.partIndex != -1) {
                    BattleGetPartPosition(g_MagicEye.actorIndex, g_MagicEye.partIndex, delta);
                } else {
                    delta->vx = g_BattleModels[g_MagicEye.actorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[g_MagicEye.actorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[g_MagicEye.actorIndex].rootTrans.vz;
                }
                g_BattleCameraPos.vx = worldPos->vx + delta->vx;
                g_BattleCameraPos.vy = worldPos->vy + delta->vy;
                g_BattleCameraPos.vz = worldPos->vz + delta->vz;
                SetRotMatrix(effect->scene);
                SetTransMatrix(effect->scene);
#endif
            }
        }
        if (CAM_WRITES(g_MagicTarget)) {
            if (g_MagicTarget.actorIndex == -1) {
                RotTrans(&g_MagicTarget.pos, worldPos, &flag);
                g_BattleCameraTarget.vx = worldPos->vx;
                g_BattleCameraTarget.vy = worldPos->vy;
                g_BattleCameraTarget.vz = worldPos->vz;
            } else {
#ifdef CAM_LOCAL_ATTACH
                MagicGetCameraAnchor(g_MagicTarget.actorIndex, g_MagicTarget.partIndex, effect->scene, delta);
                delta->vx += g_MagicTarget.pos.vx;
                delta->vy += g_MagicTarget.pos.vy;
                delta->vz += g_MagicTarget.pos.vz;
                SetRotMatrix(effect->scene);
                SetTransMatrix(effect->scene);
                RotTrans(delta, worldPos, &flag);
                g_BattleCameraTarget.vx = worldPos->vx;
                g_BattleCameraTarget.vy = worldPos->vy;
                g_BattleCameraTarget.vz = worldPos->vz;
#else
                ApplyRotMatrix(&g_MagicTarget.pos, worldPos);
                if (g_MagicTarget.partIndex != -1) {
                    BattleGetPartPosition(g_MagicTarget.actorIndex, g_MagicTarget.partIndex, delta);
                } else {
                    delta->vx = g_BattleModels[g_MagicTarget.actorIndex].rootTrans.vx;
                    delta->vy = g_BattleModels[g_MagicTarget.actorIndex].rootTrans.vy;
                    delta->vz = g_BattleModels[g_MagicTarget.actorIndex].rootTrans.vz;
                }
                g_BattleCameraTarget.vx = worldPos->vx + delta->vx;
                g_BattleCameraTarget.vy = worldPos->vy + delta->vy;
                g_BattleCameraTarget.vz = worldPos->vz + delta->vz;
#endif
            }
        }
    } else {
        if (CAM_WRITES(g_MagicEye)) {
            g_BattleCameraPos = g_MagicEye.pos;
        }
        if (CAM_WRITES(g_MagicTarget)) {
            g_BattleCameraTarget = g_MagicTarget.pos;
        }
    }
}
