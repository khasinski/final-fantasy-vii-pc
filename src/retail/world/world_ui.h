#ifndef WORLD_UI_H
#define WORLD_UI_H

#include "world_private.h"

s32 g_WorldUiMode;
s32 g_WorldUiModeSaved;
s32 g_WorldUiScale; // 8 for the small map, 24 for the large one

s16 g_WorldQuestionFirst; // lines which can be chosen
s16 g_WorldQuestionLast;
s16 g_WorldQuestionAnswer;

extern POLY_FT4 g_WorldUiLargeMaps[2];
extern SPRT g_WorldUiSmallMaps[2];
extern POLY_G3 g_WorldUiArrows[2];
extern s32 g_WorldUiMarkerColors[NUM_MARKERS];
extern u8 g_WorldUiMarkerModels[NUM_MARKERS]; // the first is the player
SPRT_8 g_WorldUiMarkers[2][NUM_MARKERS];
DR_MODE g_WorldUiMapModes[2];
DR_MODE g_WorldUiMarkerModes[2];
DR_MODE g_WorldUiArrowModes[2];

// world_windows.c
void WorldDialogInit(FieldScriptHeader* messages);
void WorldDialogShowMessage(s16 message);
void WorldDialogShowQuestion(s16 message, s16 first, s16 last);
s32 WorldDialogIsOpen(void);
s32 WorldDialogClose(void);
void WorldDialogUpdate(void);
s16 WorldDialogGetAnswer(void);
void WorldDialogSetPosAndSize(RECT* window);
void WorldDialogSetStyle(s32 mode, s32 permanent);

// world_ui_map.c
void WorldUiMapCreate(void);
void WorldUiMapUpdate(s16 angle);
void WorldUiMapSetMode(s16 mode);
s16 WorldUiMapGetMode(void);
void WorldUiMapRestoreMode(void);

#endif
