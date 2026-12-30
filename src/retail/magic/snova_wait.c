//! PSYQ=3.6
#include "snova.h"
#include "summon_camera.h"

typedef struct {
    s16 startFrame;
    u8 pad[30];
} HOST_SLOT SuperNovaWait;

extern SuperNovaWait g_BattleEffectSlots[];
extern s16 g_MagicCaster;
extern MATRIX g_MagicCameraMatrix;
extern s16 g_MagicCameraScript[];

// Compare the three stage bones around the Z axis. A full turn wraps at 4096.
#define RING(index) (g_BattleStageBones[index].rot.vz & 0xFFF)
#define CHECK_PAIR(first, second) \
    delta = RING(first) - RING(second) < 0 ? RING(second) - RING(first) : RING(first) - RING(second); \
    if (delta > 2048) { \
        delta = 4096 - delta; \
    } \
    if (delta > 256) { \
        separated++; \
    }

void MagicWaitForSuperNova(void) {
    SuperNovaWait* effect = CURRENT_EFFECT;
    s16 delta;
    s16 separated;
    if (!g_BattlePaused) {
        separated = 0;
        CHECK_PAIR(1, 2);
        CHECK_PAIR(1, 3);
        CHECK_PAIR(2, 3);
        if (separated) {
            MagicSpawnCamera(g_MagicCameraScript, &g_MagicCameraMatrix, g_MagicCaster);
            BattleEffectRegister(MagicRunSuperNova);
            effect->startFrame = EFFECT_DONE;
        }
    }
}
