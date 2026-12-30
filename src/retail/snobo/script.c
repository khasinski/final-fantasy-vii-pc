//! PSYQ=3.6 CC1=2.6.3 COMM=true

#include <game.h>
#include <akao.h>
#include "rider.h"
#include "script.h"

// Runs the script of the state while no pose is on its way, and moves the pose. The first armed trigger with a pending
// signal interrupts the pose and lets the script go on at its target.
void SnowRunScript(void) {
    s32 i;
    const u8* cmd;

    // The original jumps over the trigger block to the scan: of all forms tried only a goto and a loop with a flag put
    // the block there, and the flag leaves instructions that the original does not have.
    // A plain loop with break gives the same bytes only behind a dead block that has a loop itself, such as
    // if (0) { while (1) {} }: perhaps the original had debugging code switched off here.
    goto search;
trigger:
    g_SnowScriptIndex = g_SnowTriggerTarget[i];
    g_SnowTriggerPending[i] = 0;
    g_SnowTriggerEnabled[i] = 0;
    g_SnowPoseFramesLeft = 0;
    goto interpret;
search:
    for (i = 0; i < LEN(g_SnowTriggerEnabled); i++) {
        if (g_SnowTriggerEnabled[i] && g_SnowTriggerPending[i]) {
            goto trigger;
        }
    }
interpret:
    if (!g_SnowPoseFramesLeft) {
        while (1) {
#ifdef SNOW_VARIABLE_POSE
            cmd = g_SnowScriptData->commands[g_SnowRider.state.bytes[0] * SNOW_SCRIPT_LENGTH + g_SnowScriptIndex];
#else
            cmd = g_SnowScripts[g_SnowRider.state.bytes[0]][g_SnowScriptIndex];
#endif
            if (cmd[0] >= LEN(g_SnowScriptHandlers) || g_SnowScriptHandlers[cmd[0]](cmd)) {
                break;
            }
        }
    }
    SnowUpdatePose();
}

s32 SnowScriptStop(const u8* cmd) { return 1; }

s32 SnowScriptSetPose(const u8* cmd) {
    g_SnowPoseId = cmd[1];
#ifdef SNOW_VARIABLE_POSE
    SnowBeginPose(cmd[2], cmd[3]);
#else
    SnowBeginPose(0, cmd[2], cmd[3]);
#endif
    g_SnowScriptIndex++;
    return 1;
}

s32 SnowScriptLoop(const u8* cmd) {
    if (g_SnowLoopDepth >= LEN(g_SnowLoopStart) - 1) {
        return 1;
    }
    g_SnowLoopDepth++;
    g_SnowLoopStart[g_SnowLoopDepth] = g_SnowScriptIndex + 1;
    g_SnowLoopCount[g_SnowLoopDepth] = cmd[1];
    g_SnowScriptIndex++;
    return 0;
}

s32 SnowScriptRepeat(const u8* cmd) {
    if (g_SnowLoopDepth <= 0) {
        return 1;
    }
    if (g_SnowLoopCount[g_SnowLoopDepth]) {
        g_SnowLoopCount[g_SnowLoopDepth]--;
        g_SnowScriptIndex = g_SnowLoopStart[g_SnowLoopDepth];
    } else {
        g_SnowLoopDepth--;
        g_SnowScriptIndex++;
    }
    return 0;
}

s32 SnowScriptGoto(const u8* cmd) {
    g_SnowScriptIndex = cmd[1];
    return 0;
}

s32 SnowScriptArmTrigger(const u8* cmd) {
    g_SnowTriggerEnabled[cmd[1]] = 1;
    g_SnowTriggerPending[cmd[1]] = 0;
    g_SnowTriggerTarget[cmd[1]] = cmd[2];
    g_SnowScriptIndex++;
    return 0;
}

s32 SnowScriptYield(const u8* cmd) { return 1; }

s32 SnowScriptSetState(const u8* cmd) {
    g_SnowRider.state.value = cmd[1];
    return 1;
}

s32 SnowScriptJump(const u8* cmd) {
    s32 strength = cmd[1];

    SNOW_RIDER_GRAVITY(&g_SnowRider) = 4096;
    g_SnowRider.airborneTicks = 1;
    // The scripts of the later releases mostly have half the numbers of the first one. Only the second game makes up
    // for it here, so the jumps of the first game are half as strong there.
#ifdef SNOW_VARIABLE_POSE
    g_SnowRider.velocity.vy = -strength * 512;
#else
    g_SnowRider.velocity.vy = -strength * 256;
#endif
    g_SnowScriptIndex++;
    return 0;
}

s32 SnowScriptWaitButton(const u8* cmd) {
    u16 buttons = g_SnowButtons;
    if (cmd[2]) {
        buttons = ~buttons;
    }
    if (buttons & g_SnowButtonMasks[cmd[1]]) {
        g_SnowScriptIndex++;
        return 0;
    }
    return 1;
}

s32 SnowScriptBranch(const u8* cmd) {
    if (g_SnowBranch) {
        g_SnowScriptIndex = cmd[g_SnowBranch];
    } else {
        g_SnowScriptIndex++;
    }
    return 0;
}

s32 SnowScriptDisarmTrigger(const u8* cmd) {
    g_SnowTriggerEnabled[cmd[1]] = 0;
    g_SnowScriptIndex++;
    return 0;
}

s32 SnowScriptSetFlag(const u8* cmd) {
    g_SnowScriptFlag = cmd[1];
    g_SnowScriptIndex++;
    return 0;
}

s32 SnowScriptSound(const u8* cmd) {
    // The channels count from 1.
    g_AkaoCmd.opcode = AKAO_PLAY_SLOT2 - 1 + cmd[1];
    g_AkaoCmd.params[0] = cmd[3];
    g_AkaoCmd.params[1] = g_SnowSounds[cmd[2]];
    AkaoExec();
    g_SnowScriptIndex++;
    return 0;
}
