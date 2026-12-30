#ifndef MAIN_CALLS_H
#define MAIN_CALLS_H

// Functions that the files of MAIN call in each other, which the original did without a declaration.

#include <game.h>
#include "main/overlay.h"

void AkaoLoadInstr2(u32* instrAll, u32* instrDat);
void AkaoStart(u32* instrAll, u32* instrDat);
void AkaoLoadEffect(u32* effectAll);
void AkaoDeinit(void);

u16 InputReadPad0Raw(void);

void SysSortMagicInUnitStructure(s32 partyId);
void SysParseMateriaEquip(u32 materia);
s32 SysGetPlayerBaseAttackDefense(s32 partyId, s32 kind);
AccessoryRecord* SysGetAccessoryAddressById(s32 accessoryId);

void SysMenuFinishBattleResult(void);
void SysMenuRequestAddWindow(const char* text, s32 palette);
void SysMenuDraw8widthFont(s32 x, s32 y, const char* text, s32 color);
void SysMenuDrawSingleFontLetter(s32 x, s32 y, s32 ch, s32 color);
void SysMenuDrawDigitsWithLeadingZeroes(s32 x, s32 y, u32 value, s32 digits, s32 clutY);

s32 SAVEMENU_Title(void);
s32 SAVEMENU_Main(void);
void BGINMENU_ScalePartyHp(void);
void BGINMENU_CheckMasterMateria(s32 kind);
void BGINMENU_AddMasterMateria(s32 kind);

#endif
