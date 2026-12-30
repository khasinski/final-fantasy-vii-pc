//! PSYQ=3.3 CC1=2.6.3

#include "camera.h"
#include "summon_camera.h"

// Reads a duration of a camera script: the number of frames, or CAM_VAR(n) for a variable that holds it.
s32 MagicReadScriptValue(s16** script) {
    s16* cursor = *script;
    s32 word;

    *script = cursor + 1;
    word = *cursor;
    if (word < 0) {
        word = g_MagicCameraVars[-word - 1];
    }
    return word;
}
