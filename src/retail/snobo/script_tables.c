//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "script_commands.h"
#include "poses.h"

// The rider and what the commands of the scripts use.

SnowRider g_SnowRider = {
    0, 0, 0, 0, 0, {0}, 0, 0, 0, 0, 0, 0, 0, 0, // up to pad20
    {0}, {0, 0, 0, 4096}, {0, 0, 0, 4096}, {0}, // the movement
    {0}, {0}, {0}, 0, 0, 0, {0, 0, 0, 3072}, {0}, {0}, {{{0}}},
};

SnowHandler g_SnowScriptHandlers[SNOW_SCRIPT_COMMANDS] = {
    [SNOW_SCRIPT_STOP] = SnowScriptStop,
    [SNOW_SCRIPT_SET_POSE] = SnowScriptSetPose,
    [SNOW_SCRIPT_LOOP] = SnowScriptLoop,
    [SNOW_SCRIPT_REPEAT] = SnowScriptRepeat,
    [SNOW_SCRIPT_GOTO] = SnowScriptGoto,
    [SNOW_SCRIPT_ARM_TRIGGER] = SnowScriptArmTrigger,
    [SNOW_SCRIPT_YIELD] = SnowScriptYield,
    [SNOW_SCRIPT_SET_STATE] = SnowScriptSetState,
    [SNOW_SCRIPT_JUMP] = SnowScriptJump,
    [SNOW_SCRIPT_WAIT_BUTTON] = SnowScriptWaitButton,
    [SNOW_SCRIPT_BRANCH] = SnowScriptBranch,
    [SNOW_SCRIPT_DISARM_TRIGGER] = SnowScriptDisarmTrigger,
    [SNOW_SCRIPT_SET_FLAG] = SnowScriptSetFlag,
    [SNOW_SCRIPT_SOUND] = SnowScriptSound,
};

u16 g_SnowButtonMasks[SNOW_BUTTON_COUNT] = {
    [SNOW_BUTTON_TRIANGLE] = SNOW_PAD_TRIANGLE,
    [SNOW_BUTTON_CROSS] = SNOW_PAD_CROSS,
    [SNOW_BUTTON_SQUARE] = SNOW_PAD_SQUARE,
    [SNOW_BUTTON_CIRCLE] = SNOW_PAD_CIRCLE,
    [SNOW_BUTTON_L1] = SNOW_PAD_L1,
    [SNOW_BUTTON_L2] = SNOW_PAD_L2,
    [SNOW_BUTTON_R1] = SNOW_PAD_R1,
    [SNOW_BUTTON_R2] = SNOW_PAD_R2,
};

u16 g_SnowSounds[SNOW_SCRIPT_SOUNDS] = {
    SNOW_SFX_SLIDE,   SNOW_SFX_JUMP,       SNOW_SFX_CRASH,      SNOW_SFX_PROP_HIT,
    SNOW_SFX_BALLOON, SNOW_SFX_SLIDE_BARE, SNOW_SFX_KNOCK_AWAY, SNOW_SFX_SLIDE_FALL,
};
