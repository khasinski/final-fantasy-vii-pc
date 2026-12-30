//! PSYQ=3.3 CC1=2.7.2 G=8 COMM=true

#include <game.h>

// Pad state shared by the whole game, updated in input.c. The battle keys do not change while the
// battle is waiting for a frame.
u16 g_Pad0Keys = 0;
u16 g_Pad0KeysPrev = 0;
u16 g_Pad0KeysPressed = 0;
u16 g_Pad0KeysRepeat = 0;

u16 g_Pad1Keys = 0;
u16 g_Pad1KeysPrev = 0;
u16 g_Pad1KeysPressed = 0;
u16 g_Pad1KeysRepeat = 0;

u16 g_Pad0BattleKeys = 0;
u16 g_Pad0BattleKeysPrev = 0;
u16 g_Pad0BattleKeysPressed = 0;
u16 g_Pad0BattleKeysRepeat = 0;

u16 g_Pad1BattleKeys = 0;
u16 g_Pad1BattleKeysPrev = 0;
u16 g_Pad1BattleKeysPressed = 0;
u16 g_Pad1BattleKeysRepeat = 0;

volatile u8 g_BattlePaused = 0;
volatile u8 g_SavemapBusy = 0;
s32 g_MateriaMenuOpen = 0;
