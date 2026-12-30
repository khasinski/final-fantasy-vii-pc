#ifndef RETAIL_SNOW_SCRIPT_H
#define RETAIL_SNOW_SCRIPT_H

#include "snow.h"

// Every state of the rider has a script of up to 64 commands. The targets in commands are numbers of commands. Half of
// the scripts are empty, because there are only SNOW_STATE_COUNT states.
#define SNOW_SCRIPT_STATES 64
#define SNOW_SCRIPT_LENGTH 64

enum {
    SNOW_SCRIPT_STOP,
    SNOW_SCRIPT_SET_POSE,
    SNOW_SCRIPT_LOOP,
    SNOW_SCRIPT_REPEAT,
    SNOW_SCRIPT_GOTO,
    SNOW_SCRIPT_ARM_TRIGGER,
    SNOW_SCRIPT_YIELD,
    SNOW_SCRIPT_SET_STATE,
    SNOW_SCRIPT_JUMP,
    SNOW_SCRIPT_WAIT_BUTTON,
    SNOW_SCRIPT_BRANCH,
    SNOW_SCRIPT_DISARM_TRIGGER,
    SNOW_SCRIPT_SET_FLAG,
    SNOW_SCRIPT_SOUND,
    SNOW_SCRIPT_COMMANDS
};

// How a pose turns into the next one.
enum { SNOW_CURVE_LINEAR, SNOW_CURVE_EASE_IN_OUT, SNOW_CURVE_EASE_IN, SNOW_CURVE_EASE_OUT, SNOW_CURVE_COUNT };

// What interrupts a script: the rider touches the ground, or has stopped spinning.
enum { SNOW_TRIGGER_LANDED, SNOW_TRIGGER_STRAIGHT };

// The buttons a script can wait for.
enum {
    SNOW_BUTTON_TRIANGLE,
    SNOW_BUTTON_CROSS,
    SNOW_BUTTON_SQUARE,
    SNOW_BUTTON_CIRCLE,
    SNOW_BUTTON_L1,
    SNOW_BUTTON_L2,
    SNOW_BUTTON_R1,
    SNOW_BUTTON_R2,
    SNOW_BUTTON_COUNT
};

#define SNOW_SCRIPT_SOUNDS 8

// Handlers return zero to keep interpreting commands and one to yield.
typedef s32 (*SnowHandler)(const u8* cmd);

u8 g_SnowLoopStart[4];
u8 g_SnowLoopCount[4];
u8 g_SnowTriggerTarget[4];
extern SnowCurve g_SnowCurves[SNOW_CURVE_COUNT];
extern SnowHandler g_SnowScriptHandlers[SNOW_SCRIPT_COMMANDS];
extern u16 g_SnowButtonMasks[SNOW_BUTTON_COUNT];
extern u16 g_SnowSounds[SNOW_SCRIPT_SOUNDS];
extern SnowCommand g_SnowScripts[SNOW_SCRIPT_STATES][SNOW_SCRIPT_LENGTH]; // of Cloud

// Commands indexed by the SNOW_SCRIPT_* opcodes.
s32 SnowScriptStop(const u8* cmd);
s32 SnowScriptSetPose(const u8* cmd);
s32 SnowScriptLoop(const u8* cmd);
s32 SnowScriptRepeat(const u8* cmd);
s32 SnowScriptGoto(const u8* cmd);
s32 SnowScriptArmTrigger(const u8* cmd);
s32 SnowScriptYield(const u8* cmd);
s32 SnowScriptSetState(const u8* cmd);
s32 SnowScriptJump(const u8* cmd);
s32 SnowScriptWaitButton(const u8* cmd);
s32 SnowScriptBranch(const u8* cmd);
s32 SnowScriptDisarmTrigger(const u8* cmd);
s32 SnowScriptSetFlag(const u8* cmd);
s32 SnowScriptSound(const u8* cmd);

// Curves indexed by SNOW_CURVE_*.
s32 SnowLinear(s32 t);
s32 SnowEaseInOut(s32 t);
s32 SnowEaseIn(s32 t);
s32 SnowEaseOut(s32 t);

void SnowUpdatePose(void);
#ifdef SNOW_VARIABLE_POSE
void SnowBeginPose(s32 frames, s32 curve);
#else
void SnowBeginPose(s32 step, s32 frames, s32 curve);
#endif

#endif
