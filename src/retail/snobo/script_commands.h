#ifndef RETAIL_SNOW_SCRIPT_COMMANDS_H
#define RETAIL_SNOW_SCRIPT_COMMANDS_H

#include <game.h>
#include <akao.h>
#include "script.h"

// The commands as the tables of the scripts write them.
#define STOP {SNOW_SCRIPT_STOP}
#define POSE(pose, frames, curve) {SNOW_SCRIPT_SET_POSE, pose, frames, SNOW_CURVE_##curve}
#define LOOP(count) {SNOW_SCRIPT_LOOP, count} // runs the commands up to REPEAT once more than the count
#define REPEAT {SNOW_SCRIPT_REPEAT}
#define GOTO(target) {SNOW_SCRIPT_GOTO, target}
#define ON_LANDED(target) {SNOW_SCRIPT_ARM_TRIGGER, SNOW_TRIGGER_LANDED, target}
#define ON_STRAIGHT(target) {SNOW_SCRIPT_ARM_TRIGGER, SNOW_TRIGGER_STRAIGHT, target}
#define YIELD {SNOW_SCRIPT_YIELD}
#define SET_STATE(state) {SNOW_SCRIPT_SET_STATE, state}
#define JUMP(strength, frames) {SNOW_SCRIPT_JUMP, strength, frames}              // nothing reads the frames
#define WAIT_RELEASED(button) {SNOW_SCRIPT_WAIT_BUTTON, SNOW_BUTTON_##button, 1} // 0 waits for the button instead
#define BRANCH(first, second, third) {SNOW_SCRIPT_BRANCH, first, second, third}  // by g_SnowBranch, on for 0
#define SET_FLAG(value) {SNOW_SCRIPT_SET_FLAG, value}
#define SOUND(channel, sound) {SNOW_SCRIPT_SOUND, channel, sound, AKAO_PAN_CENTER} // sound: index in g_SnowSounds

#endif
