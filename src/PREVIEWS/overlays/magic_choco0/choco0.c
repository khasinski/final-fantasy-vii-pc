//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic/magic.h"
#include "magic/magic_private.h"
#include "battle/battle.h"
#include <libc.h>

// Choco/Mog (チョコモグ), the chocobo-and-moogle summon.

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    union {
        SVECTOR velocity; // dust, smoke
        struct {
            s16 pad0;
            s16 angle;
        } stars;
        struct {
            s16* script;
            MATRIX* sceneMatrix;
        } camera;
    } u;
    s16 scale; // the camera effect keeps the caster index here
    char pad1[0xA];
} HOST_SLOT Choco0Data;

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
    s16 actorIndex;
    s16 partIndex;
    SVECTOR pos;
    SVECTOR startPos; // the acceleration for CAM_OP_ACCEL_TO
    SVECTOR step;     // the whole displacement for CAM_OP_EASE_TO
} Choco0CameraPath;

extern Choco0Data g_BattleEffectSlots[];

Choco0CameraPath g_Choco0CameraEyePath;
Choco0CameraPath g_Choco0CameraTargetPath;
Choco0CameraPath* g_Choco0CameraPathCur;
Choco0CameraPath* g_Choco0CameraPathOther;
MATRIX g_Choco0SceneMatrix;
MATRIX g_Choco0ViewMatrix;
s32 g_Choco0TargetMask;
s16 g_Choco0CameraScriptVars[2];

static void Choco0MainSetup(s32 targetMask, s32 callbackArg);

u32 g_Choco0Texture[32952]; // from the disc
u32 g_Choco0PuffAnims[17][8] = {
    {0x2023, 1, 0x00010000, 0x00000200, 0xFFE0FFE0, 0x00000000, 0x7808002C, 0x3F403F40},
    {0x2023, 1, 0x00010000, 0x00000200, 0xFFE0FFE0, 0x00000040, 0x7848002C, 0x3F403F40},
    {0x2023, 1, 0x00010000, 0x00000200, 0xFFE0FFE0, 0x00000080, 0x7888002C, 0x3F403F40},
    {0x2023, 1, 0x00010000, 0x00000200, 0xFFE0FFE0, 0x000000C0, 0x78C8002C, 0x3F403F40},
    {0x2023, 1, 0x00010000, 0x00000200, 0xFFE0FFE0, 0x00400000, 0x7908002C, 0x3F403F40},
    {0x2023, 1, 0x00010000, 0x00000200, 0xFFE0FFE0, 0x00400040, 0x7948002C, 0x3F403F40},
    {0x2023, 1, 0x00010000, 0x00000200, 0xFFE0FFE0, 0x00400080, 0x7988002C, 0x3F403F40},
    {0x2023, 1, 0x00010000, 0x00000200, 0xFFE0FFE0, 0x004000C0, 0x79C8002C, 0x3F403F40},
    {0x2023, 1, 0x00010000, 0x00000200, 0xFFE0FFE0, 0x00800000, 0x7A08002C, 0x3F403F40},
    {0x2023, 1, 0x00010000, 0x00000200, 0xFFE0FFE0, 0x00800040, 0x7A48002C, 0x3F403F40},
    {0x2023, 1, 0x00010000, 0x00000200, 0xFFE0FFE0, 0x00800080, 0x7A88002C, 0x3F403F40},
    {0x2023, 1, 0x00010000, 0x00000200, 0xFFE0FFE0, 0x008000C0, 0x7AC8002C, 0x3F403F40},
    {0x2023, 1, 0x00010000, 0x00000200, 0xFFE0FFE0, 0x00C00000, 0x7B08002C, 0x3E3F3F40},
    {0x2023, 1, 0x00010000, 0x00000200, 0xFFE0FFE0, 0x00C00040, 0x7B48002C, 0x3E3F3F40},
    {0x2023, 1, 0x00010000, 0x00000200, 0xFFE0FFE0, 0x00C00080, 0x7B88002C, 0x3E3F3F40},
    {0x2023, 1, 0x00010000, 0x00000200, 0xFFE0FFE0, 0x00C000C0, 0x7BC8002C, 0x3E3F3F40},
    {0x2023, 1, 0x00010000, 0x00000200, 0xFFF0FFF0, 0x00C00000, 0x7C08002D, 0x1F201F20},
};
SpriteAnim* g_Choco0PuffFrames[16] = {
    (SpriteAnim*)g_Choco0PuffAnims[0], (SpriteAnim*)g_Choco0PuffAnims[1],
    (SpriteAnim*)g_Choco0PuffAnims[2], (SpriteAnim*)g_Choco0PuffAnims[3],
    (SpriteAnim*)g_Choco0PuffAnims[4], (SpriteAnim*)g_Choco0PuffAnims[5],
    (SpriteAnim*)g_Choco0PuffAnims[6], (SpriteAnim*)g_Choco0PuffAnims[7],
    (SpriteAnim*)g_Choco0PuffAnims[8], (SpriteAnim*)g_Choco0PuffAnims[9],
    (SpriteAnim*)g_Choco0PuffAnims[10], (SpriteAnim*)g_Choco0PuffAnims[11],
    (SpriteAnim*)g_Choco0PuffAnims[12], (SpriteAnim*)g_Choco0PuffAnims[13],
    (SpriteAnim*)g_Choco0PuffAnims[14], (SpriteAnim*)g_Choco0PuffAnims[15],
};
// 8-frame swirl eye animation.
u32 g_Choco0SwirlEyeAnim[50] = {
    0x2023, 8,
    0x00010000, 0x00000000, 0xFFE0FFE0, 0x00800000, 0x7D48002F, 0x40404040,
    0x00010000, 0x00000000, 0xFFE0FFE0, 0x00800040, 0x7D48002F, 0x40404040,
    0x00010000, 0x00000000, 0xFFE0FFE0, 0x00800080, 0x7D48002F, 0x40404040,
    0x00010000, 0x00000200, 0xFFE0FFE0, 0x008000C0, 0x7D48002F, 0x40403F40,
    0x00010000, 0x00000200, 0xFFE0FFE0, 0x00C00000, 0x7D48002F, 0x3F404040,
    0x00010000, 0x00000200, 0xFFE0FFE0, 0x00C00040, 0x7D48002F, 0x3F404040,
    0x00010000, 0x00000200, 0xFFE0FFE0, 0x00C00080, 0x7D48002F, 0x3F404040,
    0x00010000, 0x00000200, 0xFFE0FFE0, 0x00C000C0, 0x7D48002F, 0x3F403F40,
};
u32 g_Choco0Model[19510]; // from the disc
SVECTOR g_Choco0SceneRot = {0, 0, 0, 0};
SVECTOR g_Choco0ModelPos = {0, 0, -15000, 0};
s16 g_Choco0CameraScriptA[80] = {
    CAM_SET_POS(CAM_TARGET, 0, 0, -15000),
    CAM_SET_POS(CAM_EYE, 0, -500, 5000),
    CAM_HOLD(CAM_TARGET, 24),
    CAM_HOLD(CAM_EYE, 24),
    CAM_ATTACH(CAM_TARGET, 3, 0),
    CAM_ATTACH(CAM_EYE, 3, 0),
    CAM_SET_POS(CAM_TARGET, 0, 0, 0),
    CAM_SET_POS(CAM_EYE, -500, -1000, 1000),
    CAM_MOVE_TO(CAM_EYE, 20, -800, -1200, 3000),
    CAM_MOVE_TO(CAM_EYE, 20, -2000, -1500, 5000),
    CAM_HOLD(CAM_TARGET, 20),
    CAM_HOLD(CAM_EYE, 20),
    CAM_DETACH(CAM_TARGET),
    CAM_DETACH(CAM_EYE),
    CAM_SET_POS(CAM_TARGET, 0, 0, 0),
    CAM_SET_POS(CAM_EYE, -5000, -5000, -5000),
    CAM_HOLD(CAM_TARGET, 40),
    CAM_HOLD(CAM_EYE, 40),
    CAM_SET_POS(CAM_TARGET, 0, -200, -5000),
    CAM_SET_POS(CAM_EYE, 0, -300, -7000),
    CAM_HOLD(CAM_TARGET, 50),
    CAM_HOLD(CAM_EYE, 50),
    CAM_SET_POS(CAM_TARGET, 0, 0, 0),
    CAM_SET_POS(CAM_EYE, -10000, -5000, -5000),
    CAM_HOLD(CAM_TARGET, 15),
    CAM_HOLD(CAM_EYE, 15),
    CAM_END,
    0,
};
s16 g_Choco0CameraScriptB[74] = {
    CAM_SET_POS(CAM_TARGET, 0, 0, -15000),
    CAM_SET_POS(CAM_EYE, 0, -1000, 5000),
    CAM_HOLD(CAM_TARGET, 24),
    CAM_HOLD(CAM_EYE, 24),
    CAM_ATTACH(CAM_TARGET, 3, 0),
    CAM_ATTACH(CAM_EYE, 3, 0),
    CAM_SET_POS(CAM_TARGET, 0, 0, 1000),
    CAM_SET_POS(CAM_EYE, -800, -500, 1000),
    CAM_MOVE_TO(CAM_EYE, 20, -6000, -500, 2000),
    CAM_HOLD(CAM_TARGET, 20),
    CAM_HOLD(CAM_EYE, 20),
    CAM_DETACH(CAM_TARGET),
    CAM_DETACH(CAM_EYE),
    CAM_SET_POS(CAM_TARGET, 0, 0, 0),
    CAM_SET_POS(CAM_EYE, -2000, -2000, -7000),
    CAM_HOLD(CAM_TARGET, 40),
    CAM_HOLD(CAM_EYE, 40),
    CAM_SET_POS(CAM_TARGET, 0, -200, -5000),
    CAM_SET_POS(CAM_EYE, 0, -300, -7000),
    CAM_HOLD(CAM_TARGET, 50),
    CAM_HOLD(CAM_EYE, 50),
    CAM_SET_POS(CAM_TARGET, 0, 0, 0),
    CAM_SET_POS(CAM_EYE, -10000, -5000, -5000),
    CAM_HOLD(CAM_TARGET, 15),
    CAM_HOLD(CAM_EYE, 15),
    CAM_END,
};
MATRIX g_Choco0SpriteMatrix = {
    {
        {0},
    },
    {0},
};
SpriteRenderDesc g_Choco0DustDesc = {0, {128, 128, 128, 46}, 0, 0};
BattleSpriteDesc g_Choco0ScreenQuad = {-128, -96, 0, 0, 255, 191, 128, 128, 128, 44, 141, 16368};
MATRIX g_Choco0ScreenMatrix = {
    {
        {4096},
        {0, 4096},
        {0, 0, 4096},
    },
    {0},
};
VECTOR* g_Choco0ScratchVec = (void*)PSX_SCRATCHPAD(0x000);
SpriteRenderDesc g_Choco0StarDesc = {(SpriteAnim*)g_Choco0PuffAnims[16], {128, 128, 128, 44}, 0, 0};
SVECTOR* g_Choco0ScratchSvec = (void*)PSX_SCRATCHPAD(0x000);
SpriteRenderDesc g_Choco0SmokeDesc = {0, {128, 128, 128, 46}, 0, 0};
SVECTOR g_Choco0LeftEyeOffset = {-50, 80, -90, 0};
SVECTOR g_Choco0RightEyeOffset = {50, 80, -90, 0};
MATRIX g_Choco0LeftEyeMatrix = {
    {
        {512},
        {0, 512},
        {0, 0, 512},
    },
    {0},
};
MATRIX g_Choco0RightEyeMatrix = {
    {
        {512},
        {0, 512},
        {0, 0, 512},
    },
    {0},
};
SpriteRenderDesc g_Choco0SwirlEyeDesc = {(SpriteAnim*)g_Choco0SwirlEyeAnim, {128, 128, 128, 44}, 0, 0};
RECT g_Choco0ClearRect = {960, 0, 32, 64};

void* MAGIC_Choco0(s32 targetMask, s32 callbackArg) {
    Choco0MainSetup(targetMask, callbackArg);
    return (EffectModel*)g_Choco0Model;
}

static s32 Choco0ReadScriptValue(s16** script) {
    s32 word;
    s16* cursor;

    cursor = *script;
    *script = cursor + 1;
    word = *cursor;
    if (word < 0) {
        word = g_Choco0CameraScriptVars[-word - 1];
    }
    return word;
}

static void Choco0UpdateCamera(void) {
    Choco0Data* effect;
    SVECTOR* delta;
    SVECTOR* otherEnd;
    VECTOR* worldPos;
    s32 i;
    u16 command;
    s32 t;
    u8 unused[0x100];
    s32 flag;

    otherEnd = (SVECTOR*)getScratchAddr(2);
    worldPos = (VECTOR*)getScratchAddr(4);
    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    delta = (SVECTOR*)getScratchAddr(0);
    if (g_BattlePaused == 0) {
        if (effect->frame == 0) {
            g_Choco0CameraEyePath.actorIndex = -1;
            g_Choco0CameraTargetPath.actorIndex = -1;
            g_Choco0CameraEyePath.framesLeft = 0;
            g_Choco0CameraTargetPath.framesLeft = 0;
            effect->frame = 1;
        }
        while (g_Choco0CameraEyePath.framesLeft == 0 || g_Choco0CameraTargetPath.framesLeft == 0) {
            command = *effect->u.camera.script++;
            if (command & CAM_EYE) {
                g_Choco0CameraPathCur = &g_Choco0CameraEyePath;
                g_Choco0CameraPathOther = &g_Choco0CameraTargetPath;
            } else {
                g_Choco0CameraPathCur = &g_Choco0CameraTargetPath;
                g_Choco0CameraPathOther = &g_Choco0CameraEyePath;
            }
            g_Choco0CameraPathCur->opcode = command & ~(CAM_EYE | CAM_TARGET);
            switch (g_Choco0CameraPathCur->opcode) {
            case CAM_OP_HOLD:
                g_Choco0CameraPathCur->framesLeft = Choco0ReadScriptValue(&effect->u.camera.script);
                break;
            case CAM_OP_SET_POS:
                g_Choco0CameraPathCur->pos.vx = *effect->u.camera.script++;
                g_Choco0CameraPathCur->pos.vy = *effect->u.camera.script++;
                g_Choco0CameraPathCur->pos.vz = *effect->u.camera.script++;
                break;
            case CAM_OP_MOVE_TO:
                g_Choco0CameraPathCur->framesLeft = Choco0ReadScriptValue(&effect->u.camera.script);
                g_Choco0CameraPathCur->step.vx =
                    (*effect->u.camera.script++ - g_Choco0CameraPathCur->pos.vx) / g_Choco0CameraPathCur->framesLeft;
                g_Choco0CameraPathCur->step.vy =
                    (*effect->u.camera.script++ - g_Choco0CameraPathCur->pos.vy) / g_Choco0CameraPathCur->framesLeft;
                g_Choco0CameraPathCur->step.vz =
                    (*effect->u.camera.script++ - g_Choco0CameraPathCur->pos.vz) / g_Choco0CameraPathCur->framesLeft;
                break;
            case CAM_OP_DOLLY_TO:
                delta->vx = g_Choco0CameraPathOther->pos.vx - g_Choco0CameraPathCur->pos.vx;
                delta->vy = g_Choco0CameraPathOther->pos.vy - g_Choco0CameraPathCur->pos.vy;
                delta->vz = g_Choco0CameraPathOther->pos.vz - g_Choco0CameraPathCur->pos.vz;
                g_Choco0CameraPathCur->u.dolly.distance =
                    SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz);
                g_Choco0CameraPathCur->startPos = g_Choco0CameraPathCur->pos;
                g_Choco0CameraPathCur->framesLeft = Choco0ReadScriptValue(&effect->u.camera.script);
                delta->vx = *effect->u.camera.script++;
                delta->vy = *effect->u.camera.script++;
                delta->vz = *effect->u.camera.script++;
                g_Choco0CameraPathCur->step.vx =
                    (delta->vx - g_Choco0CameraPathCur->pos.vx) / g_Choco0CameraPathCur->framesLeft;
                g_Choco0CameraPathCur->step.vy =
                    (delta->vy - g_Choco0CameraPathCur->pos.vy) / g_Choco0CameraPathCur->framesLeft;
                g_Choco0CameraPathCur->step.vz =
                    (delta->vz - g_Choco0CameraPathCur->pos.vz) / g_Choco0CameraPathCur->framesLeft;
                if (g_Choco0CameraPathOther->opcode == CAM_OP_MOVE_TO) {
                    otherEnd->vx = g_Choco0CameraPathOther->pos.vx +
                                   g_Choco0CameraPathOther->step.vx * g_Choco0CameraPathOther->framesLeft;
                    otherEnd->vy = g_Choco0CameraPathOther->pos.vy +
                                   g_Choco0CameraPathOther->step.vy * g_Choco0CameraPathOther->framesLeft;
                    otherEnd->vz = g_Choco0CameraPathOther->pos.vz +
                                   g_Choco0CameraPathOther->step.vz * g_Choco0CameraPathOther->framesLeft;
                } else {
                    otherEnd->vx = g_Choco0CameraPathOther->pos.vx;
                    otherEnd->vy = g_Choco0CameraPathOther->pos.vy;
                    otherEnd->vz = g_Choco0CameraPathOther->pos.vz;
                }
                delta->vx -= otherEnd->vx;
                delta->vy -= otherEnd->vy;
                delta->vz -= otherEnd->vz;
                g_Choco0CameraPathCur->u.dolly.distanceStep =
                    (SquareRoot0(delta->vx * delta->vx + delta->vy * delta->vy + delta->vz * delta->vz) -
                     g_Choco0CameraPathCur->u.dolly.distance) /
                    g_Choco0CameraPathCur->framesLeft;
                break;
            case CAM_OP_ACCEL_TO:
                g_Choco0CameraPathCur->framesLeft = Choco0ReadScriptValue(&effect->u.camera.script);
                delta->vx = *effect->u.camera.script++ - g_Choco0CameraPathCur->pos.vx;
                delta->vy = *effect->u.camera.script++ - g_Choco0CameraPathCur->pos.vy;
                delta->vz = *effect->u.camera.script++ - g_Choco0CameraPathCur->pos.vz;
                g_Choco0CameraPathCur->startPos.vx =
                    ((delta->vx - g_Choco0CameraPathCur->step.vx * g_Choco0CameraPathCur->framesLeft) * 2) /
                    (g_Choco0CameraPathCur->framesLeft * g_Choco0CameraPathCur->framesLeft);
                g_Choco0CameraPathCur->startPos.vy =
                    ((delta->vy - g_Choco0CameraPathCur->step.vy * g_Choco0CameraPathCur->framesLeft) * 2) /
                    (g_Choco0CameraPathCur->framesLeft * g_Choco0CameraPathCur->framesLeft);
                g_Choco0CameraPathCur->startPos.vz =
                    ((delta->vz - g_Choco0CameraPathCur->step.vz * g_Choco0CameraPathCur->framesLeft) * 2) /
                    (g_Choco0CameraPathCur->framesLeft * g_Choco0CameraPathCur->framesLeft);
                break;
            case CAM_OP_EASE_TO:
                g_Choco0CameraPathCur->framesLeft = Choco0ReadScriptValue(&effect->u.camera.script);
                g_Choco0CameraPathCur->u.ease.progress = 0;
                g_Choco0CameraPathCur->startPos.vx = g_Choco0CameraPathCur->pos.vx;
                g_Choco0CameraPathCur->startPos.vy = g_Choco0CameraPathCur->pos.vy;
                g_Choco0CameraPathCur->startPos.vz = g_Choco0CameraPathCur->pos.vz;
                g_Choco0CameraPathCur->u.ease.progressStep = 0x1000 / g_Choco0CameraPathCur->framesLeft;
                g_Choco0CameraPathCur->step.vx = *effect->u.camera.script++ - g_Choco0CameraPathCur->pos.vx;
                g_Choco0CameraPathCur->step.vy = *effect->u.camera.script++ - g_Choco0CameraPathCur->pos.vy;
                g_Choco0CameraPathCur->step.vz = *effect->u.camera.script++ - g_Choco0CameraPathCur->pos.vz;
                break;
            case CAM_OP_ATTACH:
                g_Choco0CameraPathCur->actorIndex = *effect->u.camera.script++;
                if (g_Choco0CameraPathCur->actorIndex == 0) {
                    g_Choco0CameraPathCur->actorIndex = effect->scale;
                }
                g_Choco0CameraPathCur->partIndex = *effect->u.camera.script++;
                break;
            case CAM_OP_DETACH:
                g_Choco0CameraPathCur->actorIndex = -1;
                break;
            default:
                effect->startFrame = EFFECT_DONE;
                return;
            }
        }
        g_Choco0CameraPathCur = &g_Choco0CameraEyePath;
        g_Choco0CameraPathOther = &g_Choco0CameraTargetPath;
        for (i = 0; i < 2; i++) {
            switch (g_Choco0CameraPathCur->opcode) {
            case CAM_OP_HOLD:
            case CAM_OP_SET_POS:
                break;
            case CAM_OP_ACCEL_TO:
                g_Choco0CameraPathCur->step.vx += g_Choco0CameraPathCur->startPos.vx;
                g_Choco0CameraPathCur->step.vy += g_Choco0CameraPathCur->startPos.vy;
                g_Choco0CameraPathCur->step.vz += g_Choco0CameraPathCur->startPos.vz;
            case CAM_OP_MOVE_TO:
                g_Choco0CameraPathCur->pos.vx += g_Choco0CameraPathCur->step.vx;
                g_Choco0CameraPathCur->pos.vy += g_Choco0CameraPathCur->step.vy;
                g_Choco0CameraPathCur->pos.vz += g_Choco0CameraPathCur->step.vz;
                break;
            case CAM_OP_DOLLY_TO:
                g_Choco0CameraPathCur->startPos.vx += g_Choco0CameraPathCur->step.vx;
                g_Choco0CameraPathCur->startPos.vy += g_Choco0CameraPathCur->step.vy;
                g_Choco0CameraPathCur->startPos.vz += g_Choco0CameraPathCur->step.vz;
                g_Choco0CameraPathCur->u.dolly.distance += g_Choco0CameraPathCur->u.dolly.distanceStep;
                worldPos->vx = g_Choco0CameraPathOther->pos.vx - g_Choco0CameraPathCur->startPos.vx;
                worldPos->vy = g_Choco0CameraPathOther->pos.vy - g_Choco0CameraPathCur->startPos.vy;
                worldPos->vz = g_Choco0CameraPathOther->pos.vz - g_Choco0CameraPathCur->startPos.vz;
                VectorNormalS(worldPos, delta);
                g_Choco0CameraPathCur->pos.vx =
                    g_Choco0CameraPathOther->pos.vx - ((delta->vx * g_Choco0CameraPathCur->u.dolly.distance) >> 12);
                g_Choco0CameraPathCur->pos.vy =
                    g_Choco0CameraPathOther->pos.vy - ((delta->vy * g_Choco0CameraPathCur->u.dolly.distance) >> 12);
                g_Choco0CameraPathCur->pos.vz =
                    g_Choco0CameraPathOther->pos.vz - ((delta->vz * g_Choco0CameraPathCur->u.dolly.distance) >> 12);
                break;
            case CAM_OP_EASE_TO:
                t = g_Choco0CameraPathCur->u.ease.progress += g_Choco0CameraPathCur->u.ease.progressStep;
                t = rsin(rsin(t / 4) / 4);
                g_Choco0CameraPathCur->pos.vx =
                    g_Choco0CameraPathCur->startPos.vx + ((g_Choco0CameraPathCur->step.vx * t) >> 12);
                g_Choco0CameraPathCur->pos.vy =
                    g_Choco0CameraPathCur->startPos.vy + ((g_Choco0CameraPathCur->step.vy * t) >> 12);
                g_Choco0CameraPathCur->pos.vz =
                    g_Choco0CameraPathCur->startPos.vz + ((g_Choco0CameraPathCur->step.vz * t) >> 12);
                break;
            }
            g_Choco0CameraPathCur->framesLeft--;
            g_Choco0CameraPathCur = &g_Choco0CameraTargetPath;
            g_Choco0CameraPathOther = &g_Choco0CameraEyePath;
        }
    }
    if (effect->u.camera.sceneMatrix) {
        SetRotMatrix(effect->u.camera.sceneMatrix);
        SetTransMatrix(effect->u.camera.sceneMatrix);
        if (g_Choco0CameraEyePath.actorIndex == -1) {
            RotTrans(&g_Choco0CameraEyePath.pos, worldPos, &flag);
            g_BattleCameraPos.vx = worldPos->vx;
            g_BattleCameraPos.vy = worldPos->vy;
            g_BattleCameraPos.vz = worldPos->vz;
        } else {
            ApplyRotMatrix(&g_Choco0CameraEyePath.pos, worldPos);
            if (g_Choco0CameraEyePath.partIndex != -1) {
                BattleGetPartPosition(g_Choco0CameraEyePath.actorIndex, g_Choco0CameraEyePath.partIndex, delta);
            } else {
                delta->vx = g_BattleModels[g_Choco0CameraEyePath.actorIndex].rootTrans.vx;
                delta->vy = g_BattleModels[g_Choco0CameraEyePath.actorIndex].rootTrans.vy;
                delta->vz = g_BattleModels[g_Choco0CameraEyePath.actorIndex].rootTrans.vz;
            }
            g_BattleCameraPos.vx = worldPos->vx + delta->vx;
            g_BattleCameraPos.vy = worldPos->vy + delta->vy;
            g_BattleCameraPos.vz = worldPos->vz + delta->vz;
            SetRotMatrix(effect->u.camera.sceneMatrix);
            SetTransMatrix(effect->u.camera.sceneMatrix);
        }
        if (g_Choco0CameraTargetPath.actorIndex == -1) {
            RotTrans(&g_Choco0CameraTargetPath.pos, worldPos, &flag);
            g_BattleCameraTarget.vx = worldPos->vx;
            g_BattleCameraTarget.vy = worldPos->vy;
            g_BattleCameraTarget.vz = worldPos->vz;
        } else {
            ApplyRotMatrix(&g_Choco0CameraTargetPath.pos, worldPos);
            if (g_Choco0CameraTargetPath.partIndex != -1) {
                BattleGetPartPosition(g_Choco0CameraTargetPath.actorIndex, g_Choco0CameraTargetPath.partIndex, delta);
            } else {
                delta->vx = g_BattleModels[g_Choco0CameraTargetPath.actorIndex].rootTrans.vx;
                delta->vy = g_BattleModels[g_Choco0CameraTargetPath.actorIndex].rootTrans.vy;
                delta->vz = g_BattleModels[g_Choco0CameraTargetPath.actorIndex].rootTrans.vz;
            }
            g_BattleCameraTarget.vx = worldPos->vx + delta->vx;
            g_BattleCameraTarget.vy = worldPos->vy + delta->vy;
            g_BattleCameraTarget.vz = worldPos->vz + delta->vz;
        }
    } else {
        g_BattleCameraPos = g_Choco0CameraEyePath.pos;
        g_BattleCameraTarget = g_Choco0CameraTargetPath.pos;
    }
}

static void Choco0SpawnCamera(s16* script, MATRIX* sceneMatrix, s32 callbackArg) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[BattleEffectRegister(Choco0UpdateCamera)];
    effect->u.camera.script = script;
    effect->u.camera.sceneMatrix = sceneMatrix;
    effect->scale = callbackArg;
}

static MATRIX* Choco0SetSpriteMatrix(SVECTOR* pos, s32 scale, s32 depthBias) {
    VECTOR dir;
    s32 flag;

    g_Choco0SpriteMatrix.m[0][0] = g_Choco0SpriteMatrix.m[1][1] = g_Choco0SpriteMatrix.m[2][2] = scale;
    SetRotMatrix(&g_Choco0ViewMatrix);
    SetTransMatrix(&g_Choco0ViewMatrix);
    RotTrans(pos, (VECTOR*)g_Choco0SpriteMatrix.t, &flag);
    if (depthBias) {
        VectorNormal((VECTOR*)g_Choco0SpriteMatrix.t, &dir);
        g_Choco0SpriteMatrix.t[0] += (depthBias * dir.vx) >> 12;
        g_Choco0SpriteMatrix.t[1] += (depthBias * dir.vy) >> 12;
        g_Choco0SpriteMatrix.t[2] += (depthBias * dir.vz) >> 12;
    }
    SetRotMatrix(&g_Choco0SpriteMatrix);
    SetTransMatrix(&g_Choco0SpriteMatrix);
    return &g_Choco0SpriteMatrix;
}

static void Choco0RenderDust(void) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    Choco0SetSpriteMatrix(&effect->pos, effect->scale, 0);
    g_Choco0DustDesc.frames = g_Choco0PuffFrames[effect->frame];
    g_BattlePrim = BattleSpriteAnimAdd(&g_Choco0DustDesc, g_CurrentDb->ot, 12, g_BattlePrim);
    if (g_BattlePaused == 0) {
        if (++effect->frame >= 16) {
            effect->startFrame = EFFECT_DONE;
        } else {
            effect->pos.vx += effect->u.velocity.vx;
            effect->pos.vy += effect->u.velocity.vy;
            effect->pos.vz += effect->u.velocity.vz;
            effect->u.velocity.vx = (effect->u.velocity.vx * 7) >> 3;
            effect->u.velocity.vz = (effect->u.velocity.vz * 7) >> 3;
        }
    }
}

static void Choco0SpawnDust(void) {
    Choco0Data* effect;
    Choco0Data* child;
    s32 i;
    s32 speed;
    s32 angle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (g_BattlePaused) {
        return;
    }
    for (i = 0; i < 3; i++) {
        child = &g_BattleEffectSlots[BattleEffectRegister(Choco0RenderDust)];
        child->pos.vx = g_Choco0ModelPos.vx;
        child->pos.vy = g_Choco0ModelPos.vy;
        child->pos.vz = g_Choco0ModelPos.vz;
        speed = rand() % 100 + 100;
        angle = rand() & 0x7FF;
        child->u.velocity.vx = (rcos(angle) * speed) >> 12;
        child->u.velocity.vy = -(rand() % 30 + 20);
        child->u.velocity.vz = (-rsin(angle) * speed) >> 12;
        child->scale = rand() % 0x800 + 0x1000;
    }
    if (++effect->frame >= 60) {
        effect->startFrame = EFFECT_DONE;
    }
}

static void Choco0RenderBoom(void) {
    Choco0Data* effect;
    s32 phase;
    s16 scale;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    phase = effect->frame % 7;
    if (phase < 3) {
        scale = (phase << 12) / 3 + 0x1000;
        g_Choco0ScreenMatrix.m[1][1] = scale;
        g_Choco0ScreenMatrix.m[0][0] = scale;
    } else {
        phase -= 3;
        scale = -(phase << 12) / 4 + 0x2000;
        g_Choco0ScreenMatrix.m[1][1] = scale;
        g_Choco0ScreenMatrix.m[0][0] = scale;
    }
    g_Choco0ScreenMatrix.t[2] = ReadGeomScreen() * 8;
    SetRotMatrix(&g_Choco0ScreenMatrix);
    SetTransMatrix(&g_Choco0ScreenMatrix);
    g_BattlePrim = BattleEffectSpriteAdd(&g_Choco0ScreenQuad, &g_CurrentDb->otFront[1], 0, g_BattlePrim);
    if (g_BattlePaused == 0) {
        if (++effect->frame >= 20) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

static void Choco0MoveModel(void) {
    Choco0Data* effect;
    s32 frame;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (g_BattlePaused) {
        return;
    }
    frame = effect->frame;
    if (frame < 60) {
        g_Choco0ModelPos.vz = frame * 250 - 15000;
    } else if ((frame -= 60) < 20) {
        if (frame == 19) {
            g_Choco0ModelPos.vz = -5000;
            g_Choco0ModelPos.vx = -750;
            g_BattleModels[EFFECT_MODEL_SLOT].rootRot.vy += 0x400;
        }
    } else if ((frame -= 20) >= 50) {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    SetRotMatrix(&g_Choco0SceneMatrix);
    SetTransMatrix(&g_Choco0SceneMatrix);
    RotTrans(&g_Choco0ModelPos, g_Choco0ScratchVec, (s32*)(g_Choco0ScratchVec + 1));
    g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vx = g_Choco0ScratchVec->vx;
    g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vy = g_Choco0ScratchVec->vy;
    g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vz = g_Choco0ScratchVec->vz;
    effect->frame++;
}

static void Choco0RenderStars(void) {
    Choco0Data* effect;
    s32 i;
    s32 angle;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    angle = effect->u.stars.angle;
    for (i = 0; i < 4; i++) {
        g_Choco0ScratchSvec->vx = effect->pos.vx + ((rsin(angle) * 150) >> 12);
        g_Choco0ScratchSvec->vy = effect->pos.vy;
        g_Choco0ScratchSvec->vz = effect->pos.vz + ((rcos(angle) * 150) >> 12);
        angle += 0x400;
        Choco0SetSpriteMatrix(g_Choco0ScratchSvec, 0x500, 0);
        g_BattlePrim = BattleSpriteAnimAdd(&g_Choco0StarDesc, g_CurrentDb->ot, 12, g_BattlePrim);
    }
    if (g_BattlePaused == 0) {
        if (++effect->frame >= 35) {
            effect->startFrame = EFFECT_DONE;
        } else {
            effect->u.stars.angle += 0x40;
        }
    }
}

static void Choco0RenderSmoke(void) {
    Choco0Data* effect;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    Choco0SetSpriteMatrix(&effect->pos, effect->scale, 0);
    g_Choco0SmokeDesc.frames = g_Choco0PuffFrames[effect->frame];
    g_BattlePrim = BattleSpriteAnimAdd(&g_Choco0SmokeDesc, g_CurrentDb->ot, 12, g_BattlePrim);
    if (g_BattlePaused == 0) {
        if (++effect->frame >= 16) {
            effect->startFrame = EFFECT_DONE;
        } else {
            effect->pos.vy += effect->u.velocity.vy;
        }
    }
}

static void Choco0SpawnSmoke(void) {
    Choco0Data* effect;
    Choco0Data* child;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (g_BattlePaused) {
        return;
    }
    for (i = 0; i < 3; i++) {
        child = &g_BattleEffectSlots[BattleEffectRegister(Choco0RenderSmoke)];
        child->pos.vx = rand() % 4000 - 2000;
        child->pos.vy = 0;
        child->pos.vz = rand() % 3000 - 3000;
        child->u.velocity.vx = 0;
        child->u.velocity.vy = -(rand() % 30 + 20);
        child->u.velocity.vz = 0;
        child->scale = rand() % 0x2000 + 0x1000;
    }
    if (++effect->frame >= 50) {
        effect->startFrame = EFFECT_DONE;
    }
}

static void Choco0RenderSwirlEyes(void) {
    Choco0Data* effect;
    s32 flag;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    SetRotMatrix(&g_BattleModels[EFFECT_MODEL_SLOT].bones[13].m);
    SetTransMatrix(&g_BattleModels[EFFECT_MODEL_SLOT].bones[13].m);
    RotTrans(&g_Choco0LeftEyeOffset, (VECTOR*)g_Choco0LeftEyeMatrix.t, &flag);
    RotTrans(&g_Choco0RightEyeOffset, (VECTOR*)g_Choco0RightEyeMatrix.t, &flag);
    g_Choco0SwirlEyeDesc.frameIndex = effect->frame & 7;
    SetRotMatrix(&g_Choco0LeftEyeMatrix);
    SetTransMatrix(&g_Choco0LeftEyeMatrix);
    g_BattlePrim = BattleSpriteAnimAdd(&g_Choco0SwirlEyeDesc, &g_CurrentDb->otFront[1], 0, g_BattlePrim);
    SetRotMatrix(&g_Choco0RightEyeMatrix);
    SetTransMatrix(&g_Choco0RightEyeMatrix);
    g_BattlePrim = BattleSpriteAnimAdd(&g_Choco0SwirlEyeDesc, &g_CurrentDb->otFront[1], 0, g_BattlePrim);
    if (g_BattlePaused == 0) {
        if (++effect->frame >= 50) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

static void Choco0AnimationUpdate(void) {
    Choco0Data* effect;
    Choco0Data* child;
    BattleEvent* event;
    s32 frame;
    s32 i;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    CompMatrix(&g_BattleWorldView.m, &g_Choco0SceneMatrix, &g_Choco0ViewMatrix);
    if (g_BattlePaused) {
        return;
    }
    frame = effect->frame;
    if (frame < 5) {
        if (frame == 4) {
            event = BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_START);
            event->pos.vx = 0;
            event->pos.vy = 0;
            event->pos.vz = g_Choco0SceneMatrix.t[2] - 15000;
            event->u.rotY = g_Choco0SceneRot.vy + 0x800;
        }
    } else if ((frame -= 5) < 20) {
        if (frame == 0) {
            BattleEffectRegister(Choco0SpawnDust);
            BattleEffectRegister(Choco0MoveModel);
            BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, SFX_CHOCO0_RUN_1, SFX_CHOCO0_RUN_2,
                              SFX_CHOCO0_RUN_3);
        }
    } else if ((frame -= 20) < 20) {
        // wait
    } else if ((frame -= 20) < 20) {
        // wait
    } else if ((frame -= 20) < 20) {
        if (frame == 0) {
            BattleEffectRegister(Choco0RenderBoom);
            BattleEffectRegister(Choco0SpawnSmoke);
        }
        if (frame == 19) {
            BattleEnqueueClearImage(&g_Choco0ClearRect, 0, 0, 0);
        }
        if (frame == 0) {
            BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, SFX_CHOCO0_BOOM_1, SFX_CHOCO0_BOOM_2,
                              SFX_CHOCO0_BOOM_3);
        }
    } else if ((frame -= 20) < 25) {
        if (frame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(Choco0RenderStars)];
            child->pos.vx = 50;
            child->pos.vy = -500;
            child->pos.vz = -5000;
            BattleEffectRegister(Choco0RenderSwirlEyes);
        }
    } else if ((frame -= 25) < 5) {
        // wait
    } else if ((frame -= 5) < 20) {
        if (frame == 18) {
            BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_END);
        }
    } else if ((frame -= 20) < 15) {
        if (frame == 0) {
            for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                if ((g_Choco0TargetMask >> i) & 1) {
                    BattleQueueTargetImpact(i);
                }
            }
        }
    } else {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

static void Choco0MainSetup(s32 targetMask, s32 callbackArg) {
    SVECTOR center;

    BattleSetLoadTimToVram(g_Choco0Texture, 0, 0, 0);
    g_Choco0TargetMask = targetMask;
    BattleEntityGetCenter(targetMask, &center);
    g_Choco0SceneMatrix.t[0] = g_Choco0SceneMatrix.t[1] = 0;
    g_Choco0SceneMatrix.t[2] = center.vz;
    if (center.vz < g_BattleModels[callbackArg].rootTrans.vz) {
        g_Choco0SceneRot.vy = 0x800;
    }
    RotMatrixYXZ(&g_Choco0SceneRot, &g_Choco0SceneMatrix);
    BattleEffectRegister(Choco0AnimationUpdate);
    if (rand() & 0x100) {
        Choco0SpawnCamera(g_Choco0CameraScriptA, &g_Choco0SceneMatrix, callbackArg);
    } else {
        Choco0SpawnCamera(g_Choco0CameraScriptB, &g_Choco0SceneMatrix, callbackArg);
    }
}
