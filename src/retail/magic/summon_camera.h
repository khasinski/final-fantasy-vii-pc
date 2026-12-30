#ifndef RETAIL_MAGIC_SUMMON_CAMERA_H
#define RETAIL_MAGIC_SUMMON_CAMERA_H

#include <common.h>
#include <libgte.h>

// The camera of a summon. The units camera*.c, script*.c, ease*.c and shake*.c exist in variants, of which an
// overlay has at most one each.

s16 g_MagicCameraVars[10]; // durations which a script leaves to the summon

// Starts a script for the camera. "scene" places its positions in the battle, "actor" is the one that the
// script calls actor 0, mostly the caster.
void MagicSpawnCamera(s16* script, MATRIX* scene, s32 actor);
// Reads a duration of the script and moves on (duration.c).
s32 MagicReadScriptValue(s16** script);

// Bends a linear progress of 0 to 4096. A positive strength makes a soft end, a negative one a soft start. The
// high byte is how often the curve is applied, the low byte how much of it is mixed in.
s32 MagicEaseCamera(s32 progress, s32 strength);

// Shakes the view: "rise", "hold" and "fall" are frames.
void MagicSpawnShake(s32 strength, s32 rise, s32 hold, s32 fall);

#endif
