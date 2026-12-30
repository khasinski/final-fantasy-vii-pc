#ifndef MENU_OVERLAYS_H
#define MENU_OVERLAYS_H

#include <common.h>

// Entry points of the menu overlays, which all load at 0x801D0000
void ITEMMENU_Init(void);
void MGICMENU_Init(void);
void MATERIA_Init(void);
void EQIPMENU_Init(void);
void STATMENU_Init(void);
void CHNGMENU_Init(void);
void LIMTMENU_Init(void);
void CNFGMENU_Init(void);
void FORMMENU_Init(s32 standalone);
void SAVEMENU_Init(u8 standalone);
void PATYMENU_Init(void);
void BGINMENU_Init(void);
s32 ITEMMENU_Update(s32 frame);
s32 MGICMENU_Main(s32 frame);
s32 MATERIA_Update(s32 frame);
s32 EQIPMENU_Update(s32 frame);
void STATMENU_Main(s32 frame);
void CHNGMENU_Main(void);
s32 LIMTMENU_Update(s32 frame);
void CNFGMENU_Main(s32 frame);
void FORMMENU_Update(s32 frame);
int SAVEMENU_HandleSave(s32 frame);
void PATYMENU_Main(void);
void BGINMENU_Main(void);
void NAMEMENU_Main(s32 charId);
void FORMMENU_Main(s32 request);
void SHOPMENU_Main(s32 shopId);
void LIMTMENU_SetPartyLimits(void);
void ITEMMENU_StealBestMateria(void);
void ITEMMENU_ReturnStolenMateria(void);
void ITEMMENU_UnequipMateriaAndAccessory(s32 charId);
void ITEMMENU_RestoreCharacterEquipment(s32 charId);
void ITEMMENU_BackupCharacterEquipment(s32 charId);
void ITEMMENU_LoadCoinTexture(void);

#endif
