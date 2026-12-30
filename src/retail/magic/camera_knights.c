//! PSYQ=3.3 CC1=2.6.3

#include "camera.h"

// KNIGHTS assigns the last slot directly instead of searching for a free one.
void MagicSpawnCamera(s16* script, MATRIX* scene, s32 actor) {
    g_BattleEffectCallbacks[99] = MagicUpdateCamera;
    g_BattleEffectSlots[99].startFrame = 0;
    g_BattleEffectSlots[99].script = script;
    g_BattleEffectSlots[99].scene = scene;
    g_BattleEffectSlots[99].actor = actor;
    g_BattleEffectCount++;
}
