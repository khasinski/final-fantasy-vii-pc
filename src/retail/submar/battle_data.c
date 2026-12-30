//! PSYQ=3.3 CC1=2.7.2 COMM=true

#include "submar.h"

// The state of the battle and the numbers of the instruments, as they are before SubMain sets them.

s32 g_SubAheadCos = 2560; // 51 degrees
s32 g_SubAimCos = 2896;   // 45 degrees
s32 g_SubEnemyTotal = 0;
s32 g_SubEnemySunk = 0;
s32 g_SubEnemySinking = 0;
s32 g_SubTotalEnemyHp = 0;
s32 g_SubUnusedWord0 = 0; // no code reads it
s32 g_SubEnemiesFire = 1;
#ifndef RETAIL_JP
s16 g_SubMarkerSizes[SUB_MARKER_SIZES] = {12, 8, 7, 6, 5, 4, 3, 2}; // by the distance
#endif

SubTimInfo g_SubGaugeTimInfo = {0};
SubTimInfo g_SubTextTimInfo = {0};
s32 g_SubTubeTime = 96;   // frames to load a tube of the player
s32 g_SubUnusedWord1 = 1; // no code reads it
s32 g_SubAlertVolume = 1;
s32 g_SubUnusedWord2 = 0; // no code reads it

s32 g_SubWaveFrame = 0;
SubRadar g_SubRadar = {0};
s32 g_SubLampFrame = 0;
s32 g_SubRightSignalFrame = 0;
s32 g_SubLeftSignalFrame = 0;
SubShake g_SubShake = {
    0,          // request
    1024, 1000, // startX, startY
    512,        // startSize
    -128,       // sizeStep
    1651, 0,    // speedX, angleX
    1571, 0,    // speedY, angleY
    0, 0, 0,    // size, x, y
};
