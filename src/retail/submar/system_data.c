//! PSYQ=3.3 CC1=2.7.2 COMM=true

#include "submar.h"
#include "../mini_files.h"

// The files of the game. The discs in other languages have their own textures.
#define SUB_LEVEL(number) MINI_LBA(INITDAT##number##_BIN), MINI_SIZE(INITDAT##number##_BIN)

SubFile g_SubMusicFiles[2] = {MINI_DISC_FILE(ASERI2_SND), MINI_DISC_FILE(SENSUI_SND)};
#if defined(RETAIL_JP)
SubFile g_SubTextTim = MINI_DISC_FILE(SEN011_TIZ);
SubFile g_SubGaugeTim = MINI_DISC_FILE(SEN003_TIZ);
#elif defined(RETAIL_PAL_FR)
SubFile g_SubTextTim = MINI_DISC_FILE(SEN013F_TIZ);
SubFile g_SubGaugeTim = MINI_DISC_FILE(SEN003F_TIZ);
#elif defined(RETAIL_PAL_DE)
SubFile g_SubTextTim = MINI_DISC_FILE(SEN013G_TIZ);
SubFile g_SubGaugeTim = MINI_DISC_FILE(SEN003G_TIZ);
#elif defined(SUB_SPANISH)
SubFile g_SubTextTim = MINI_DISC_FILE(SEN013S_TIZ);
SubFile g_SubGaugeTim = MINI_DISC_FILE(SEN003S_TIZ);
#else
SubFile g_SubTextTim = MINI_DISC_FILE(SEN013E_TIZ);
SubFile g_SubGaugeTim = MINI_DISC_FILE(SEN003E_TIZ);
#endif
s32 g_SubLevelFiles[SUB_MISSIONS * 2] = {
    SUB_LEVEL(0), SUB_LEVEL(1), SUB_LEVEL(2), SUB_LEVEL(3), SUB_LEVEL(4), SUB_LEVEL(5),
};

u8 g_SubMission = 0;
s16 g_SubResult = 0;
s32 g_SubEnd = 0;
#ifdef RETAIL_JP
s32 g_SubRunning = 1;
#endif
s32 g_SubPause = 0;
SubTimer g_SubTimer = {
    0, 0, 0, 0,   // start, last, now, delta
    0, 0, 0, 0,   // seconds, minutes, elapsed, left
    10 * 60 * 60, // limit: ten minutes for the battle
    15 * 60,      // endLeft: 15 seconds for the messages
};
s32 g_SubTimeBonus = 0;

s16 g_SubBuffer = 0;
s16 g_SubOtFar = SUB_OT_LENGTH - 1;
s16 g_SubOtNear = 0;
SubScreen g_SubScreen = {{SUB_CENTER_X, SUB_CENTER_X}, {SUB_SCREEN_H + SUB_CENTER_Y, SUB_CENTER_Y}, 0, 0};
MATRIX g_SubUnitMatrix = {{{SUB_ONE, 0, 0}, {0, SUB_ONE, 0}, {0, 0, SUB_ONE}}, {0, 0, 0}}; // not used
MATRIX g_SubZeroMatrix = {{{0, 0, 0}, {0, 0, 0}, {0, 0, 0}}, {0, 0, 0}};
s32 g_SubFov = 128;
VECTOR g_SubAxisX = {-SUB_ONE, 0, 0};
VECTOR g_SubAxisY = {0, -SUB_ONE, 0};
VECTOR g_SubAxisZ = {0, 0, -SUB_ONE};

u16 g_SubRepeatTimers[SUB_REPEAT_BUTTONS + 1] = {
    SUB_REPEAT_DELAY, SUB_REPEAT_DELAY, SUB_REPEAT_DELAY, SUB_REPEAT_DELAY, SUB_REPEAT_DELAY,
};
u16 g_SubRepeatButtons[SUB_REPEAT_BUTTONS + 1] = {PADRup, PADRdown, PADRleft, PADR1, PADR2};
u16 g_SubPadHeld = 0;
u16 g_SubPadLast = 0;
u16 g_SubPadPressed = 0;
u16 g_SubPadRepeated = 0;
u16 g_SubPad2Held = 0;
u16 g_SubPad2Last = 0;
u16 g_SubPad2Pressed = 0;
u16 g_SubPad2Repeated = 0;

s16 g_SubWindowX[2] = {-8, 8};
s16 g_SubWindowZ[2] = {-8, 8};

SubLight g_SubLight = {{0, 0, 0}, {0, 0, 0}};
CVECTOR g_SubLightColor = {255, 255, 255};
s32 g_SubLightFar = 896;
s32 g_SubLightMinCos = 1156;
