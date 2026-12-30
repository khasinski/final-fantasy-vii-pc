//! PSYQ=3.3 CC1=2.6.3 COMM=true
#ifdef VERSION_SAMPLER
#include "battle/battle_menu.h"
#else
#include "battle/battle_private.h"
#endif

#ifndef BATTLE_MOVEMENT_SLOTS
#define BATTLE_MOVEMENT_SLOTS 10
#endif

void (*g_BattleCameraCallbacks[16])(void);
s16 g_BattleCameraCount;
void (*g_BattleEffectCallbacks[100])(void);
short g_BattleEffectCount;
void (*g_BattleMovementCallbacks[BATTLE_MOVEMENT_SLOTS])(void);
s16 g_BattleMovementCount;
void (*g_BattleDetachedCallbacks[60])(void);
s16 g_BattleDetachedCount;

// The callbacks that run every frame, each with a slot of its own for what it has
// to remember. A callback ends by setting the id of its slot to -1.
s32 BattleEffectRegister(void (*callback)(void)) {
    s16 i;

    for (i = 0; i < LEN(g_BattleEffectCallbacks); i++) {
        if (!g_BattleEffectCallbacks[i]) {
            if (i >= g_BattleEffectCursor) {
                g_BattleEffectCallbacks[i] = callback;
                g_BattleEffectSlots[i].base.id = g_BattleEffectCursor;
                g_BattleEffectCount++;
                return i;
            }
        }
    }

    PadStop();
    ResetGraph(1);
    StopCallback();
    SystemError('a', 1);
    return 0;
}

s32 BattleMovementRegister(void (*callback)(void)) {
    s16 i;

    for (i = 0; i < LEN(g_BattleMovementCallbacks); i++) {
        if (!g_BattleMovementCallbacks[i]) {
            if (i >= g_BattleMovementCursor) {
                g_BattleMovementCallbacks[i] = callback;
                g_BattleMovementSlots[i].base.id = g_BattleMovementCursor;
                g_BattleMovementCount++;
                return i;
            }
        }
    }

    PadStop();
    ResetGraph(1);
    StopCallback();
    SystemError('a', 2);
    return 0;
}

s32 BattleDetachedRegister(void (*callback)(void)) {
    s16 i;

    for (i = 0; i < LEN(g_BattleDetachedCallbacks); i++) {
        if (!g_BattleDetachedCallbacks[i]) {
            if (i >= g_BattleDetachedCursor) {
                g_BattleDetachedCallbacks[i] = callback;
                g_BattleDetachedSlots[i].base.id = g_BattleDetachedCursor;
                g_BattleDetachedCount++;
                return i;
            }
        }
    }

    PadStop();
    ResetGraph(1);
    StopCallback();
    SystemError('a', 4);
    return 0;
}

s32 BattleCameraRegister(void (*callback)(void)) {
    s16 i;

    for (i = 0; i < LEN(g_BattleCameraCallbacks); i++) {
        if (!g_BattleCameraCallbacks[i]) {
            g_BattleCameraCallbacks[i] = callback;
            g_BattleCameraSlots[i].base.id = g_BattleCameraCursor;
            g_BattleCameraCount++;
            return i;
        }
    }

    PadStop();
    ResetGraph(1);
    StopCallback();
    SystemError('a', 3);
    return 0;
}

void BattleCallbacksReset(void) {
    s32 i;

#ifdef VERSION_SAMPLER
    // BUG: g_BattleDetachedCount keeps its value
    g_BattleMovementCount = g_BattleEffectCount = 0;
#else
    g_BattleEffectCount = g_BattleMovementCount = g_BattleDetachedCount = 0;
#endif

    for (i = 0; i < LEN(g_BattleEffectCallbacks); i++) {
        g_BattleEffectCallbacks[i] = NULL;
        g_BattleEffectSlots[i].base.id = g_BattleEffectSlots[i].base.state = 0;
    }
    for (i = 0; i < LEN(g_BattleMovementCallbacks); i++) {
        g_BattleMovementCallbacks[i] = NULL;
        g_BattleMovementSlots[i].base.id = g_BattleMovementSlots[i].base.state = 0;
    }
    for (i = 0; i < LEN(g_BattleDetachedCallbacks); i++) {
        g_BattleDetachedCallbacks[i] = NULL;
        g_BattleDetachedSlots[i].base.id = g_BattleDetachedSlots[i].base.state = 0;
    }

    BattleCameraResetCallbacks();
}

void BattleCameraResetCallbacks(void) {
    s32 i;

    g_BattleCameraCount = 0;
    for (i = 0; i < LEN(g_BattleCameraCallbacks); i++) {
        g_BattleCameraCallbacks[i] = NULL;
        g_BattleCameraSlots[i].base.id = 0;
        g_BattleCameraSlots[i].base.state = 0;
    }
}

void BattleEffectUpdate(void) {
    void (*callback)(void);

    for (g_BattleEffectCursor = 0; g_BattleEffectCursor < LEN(g_BattleEffectCallbacks); g_BattleEffectCursor++) {
        callback = g_BattleEffectCallbacks[g_BattleEffectCursor];
        if (callback) {
            callback();
            if (g_BattleEffectSlots[g_BattleEffectCursor].base.id == -1) {
                g_BattleEffectSlots[g_BattleEffectCursor].base.id = 0;
                g_BattleEffectSlots[g_BattleEffectCursor].base.state = 0;
                g_BattleEffectCallbacks[g_BattleEffectCursor] = NULL;
                g_BattleEffectCount--;
            }
        }
    }
    g_BattleEffectCursor = 0;
}

void BattleMovementUpdate(void) {
    void (*callback)(void);

    for (g_BattleMovementCursor = 0; g_BattleMovementCursor < LEN(g_BattleMovementCallbacks);
         g_BattleMovementCursor++) {
        callback = g_BattleMovementCallbacks[g_BattleMovementCursor];
        if (callback) {
            callback();
            if (g_BattleMovementSlots[g_BattleMovementCursor].base.id == -1) {
                g_BattleMovementSlots[g_BattleMovementCursor].base.id = 0;
                g_BattleMovementSlots[g_BattleMovementCursor].base.state = 0;
                g_BattleMovementCallbacks[g_BattleMovementCursor] = NULL;
                g_BattleMovementCount--;
            }
        }
    }
    g_BattleMovementCursor = 0;
}

void BattleDetachedUpdate(void) {
    void (*callback)(void);

    for (g_BattleDetachedCursor = 0; g_BattleDetachedCursor < LEN(g_BattleDetachedCallbacks);
         g_BattleDetachedCursor++) {
        callback = g_BattleDetachedCallbacks[g_BattleDetachedCursor];
        if (callback) {
            callback();
            if (g_BattleDetachedSlots[g_BattleDetachedCursor].base.id == -1) {
                g_BattleDetachedSlots[g_BattleDetachedCursor].base.id = 0;
                g_BattleDetachedSlots[g_BattleDetachedCursor].base.state = 0;
                g_BattleDetachedCallbacks[g_BattleDetachedCursor] = NULL;
                g_BattleDetachedCount--;
            }
        }
    }
    g_BattleDetachedCursor = 0;
}

void BattleCameraUpdate(void) {
    void (*callback)(void);

    for (g_BattleCameraCursor = 0; g_BattleCameraCursor < LEN(g_BattleCameraCallbacks); g_BattleCameraCursor++) {
        callback = g_BattleCameraCallbacks[g_BattleCameraCursor];
        if (callback) {
            callback();
            if (g_BattleCameraSlots[g_BattleCameraCursor].base.id == -1) {
                g_BattleCameraSlots[g_BattleCameraCursor].base.id = 0;
                g_BattleCameraSlots[g_BattleCameraCursor].base.state = 0;
                g_BattleCameraCallbacks[g_BattleCameraCursor] = NULL;
                g_BattleCameraCount--;
            }
        }
    }
    g_BattleCameraCursor = 0;
}
