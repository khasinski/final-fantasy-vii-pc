#ifndef MAIN_OVERLAY_H
#define MAIN_OVERLAY_H

#include "main/yamada.h"

// WORLD passes zero when selecting a Yuffie encounter. MAIN always looks up Cloud.
s32 SysGetCloudLevel(s32 unused);

// Entering and leaving a battle (BATINI, BATRES and BROM).
u8 SysGetRandomByteFromTable(void);
u8 SysGetRandomByteRange(s32 upperBound);

void SysResetObtainedMateria(void);
void SysMenuInitBattleResult(void);
void SysResultsExpInit(s32 emptySlotMask);
void SysMenuTestLauncher(void);

#endif
