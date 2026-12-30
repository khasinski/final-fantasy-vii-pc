#ifndef MAIN_PRIVATE_H
#define MAIN_PRIVATE_H

#include <game.h>
#include "main/sysmenu.h"

#define MODULE_ADDR ((void*)PSX_RAM(0x800A0000)) // one of the modules at a time
#define PACK_ADDR ((u8*)PSX_RAM(0x801B0000))     // packed files of the BATTLE directory
#define IMAGE_ADDR ((u8*)PSX_RAM(0x801C0000))    // unpacked images of WINDOW.BIN and TITLE.BIN

// Types of the sections of KERNEL.BIN
typedef enum {
    KERNEL_COMMAND,
    KERNEL_ATTACK,
    KERNEL_GROWTH,
    KERNEL_INIT,
    KERNEL_ITEM,
    KERNEL_WEAPON,
    KERNEL_ARMOR,
    KERNEL_ACCESSORY,
    KERNEL_MATERIA,
    KERNEL_TEXT, // all the text sections, in the order of KernelTextBlockID
} KernelID;

typedef enum {
    KERNEL_TEXT_DESC_COMMAND,
    KERNEL_TEXT_DESC_MAGIC,
    KERNEL_TEXT_DESC_ITEM,
    KERNEL_TEXT_DESC_WEAPON,
    KERNEL_TEXT_DESC_ARMOR,
    KERNEL_TEXT_DESC_ACCESSORY,
    KERNEL_TEXT_DESC_MATERIA,
    KERNEL_TEXT_DESC_KEY_ITEM,
    KERNEL_TEXT_NAME_COMMAND,
    KERNEL_TEXT_NAME_MAGIC,
    KERNEL_TEXT_NAME_ITEM,
    KERNEL_TEXT_NAME_WEAPON,
    KERNEL_TEXT_NAME_ARMOR,
    KERNEL_TEXT_NAME_ACCESSORY,
    KERNEL_TEXT_NAME_MATERIA,
    KERNEL_TEXT_NAME_KEY_ITEM,
    KERNEL_TEXT_BATTLE_MESSAGES,
    KERNEL_TEXT_NAME_SUMMON,
    KERNEL_TEXT_INVALID = 0xFF
} KernelTextBlockID;

extern u16 g_Pad0KeysPrev;
extern u16 g_Pad1KeysPrev;
extern u16 g_Pad1KeysPressed;
extern u16 g_Pad1KeysRepeat;
extern u16 g_Pad0BattleKeys;
extern u16 g_Pad0BattleKeysPrev;
extern u16 g_Pad0BattleKeysPressed;
extern u16 g_Pad0BattleKeysRepeat;
extern u16 g_Pad1BattleKeys;
extern u16 g_Pad1BattleKeysPrev;
extern u16 g_Pad1BattleKeysPressed;
extern u16 g_Pad1BattleKeysRepeat;

extern s32 g_MenuFiles[34];
extern s32 g_AvatarFiles[30];
extern s32 g_ClockUnits[6];           // seconds in ten hours, an hour, ten minutes ... a second
extern u8 g_MateriaRanks[92];         // value of each materia, the lowest is thrown away first
extern s32 g_LevelSnapshotCharIds[8]; // characters SnapshotPartyLevels looks at
extern u8 g_MateriaColors[];          // CLUT rows
extern u8 g_MateriaColorIndexes[];    // into g_MateriaColors, by materia type
// Kinds of SysGetPlayerBaseAttackDefense
enum { EQUIP_ATTACK, EQUIP_DEFENCE, EQUIP_MAGIC_ATTACK, EQUIP_MAGIC_DEFENCE };

extern MenuListState g_PartyMenuListState;
extern s32 g_PartyMenuPreviousMenuId;
extern s32 g_PartyMenuListTransitionFactor;
extern s32 g_PartyMenuSelectedMenuId;

u16 g_MateriaLevelUpMasks[3];

s32 g_TutorialActive;

DISPENV g_MenuDispEnvs[2]; // active display environments (double-buffered)
s32 g_NextModuleLoc;       // LBA loc for SysLoadNextModule
u32* g_NextModuleDst;   // RAM address for SysLoadNextModule
s32 g_NextModuleLen;       // byte length for SysLoadNextModule
s32 g_WorldMapExitAction;  // WorldMapExitAction
#ifdef RETAIL_GAME
s32 g_WorldFieldId;
#endif
s32 g_WorldBattleParams; // battle asked for by the world map: scene id and WORLD_BATTLE_ flags

// Entry points of the modules loaded over each other
void BROM_Main(void);
void BATTLE_Main(void);
void PartyFromSaveToBank2(void);
void FIELD_Main(void);
void MINI_Highway(void);
void MINI_Chocobo(void);
void MINI_Snobo(void);
void MINI_Snobo2(void);
void MINI_Condor(void);
u16 MINI_Submar(s32 stage);
void ENDING_Loop(s32 isEndCredits);
s32 DSCHANGE_WaitDiskLoop(s32 diskNo);
void DSCHANGE_GameOver(void);

void BattleActionQueueReset(void);

void SysFadeBgUpdate(void);
void SysBattleSwirlInit(void);
void SysBattleSwirlRender(void);
void SysMenuDrawBattleResult(void);
int SysLoadKernel(void);
void SysBattleModeReset(void);
void InputInit(void);
void SysLoadInitialSavemap(void);
void SysRunBattleModules(void);
void SysKernTextInit(void);
void SysLoadYamadaTable(void);
void SysUnpackKernel(void);
void SysUnpackWindow(void);
void SysMenuInit(void);
void SysMenuLoadPartyLimits(void);
#include <libapi.h> // SetMem
#ifdef RETAIL_GAME
int HandleTitle(void);
void ENDING_SceaLoop(void);
s32 WORLD_Main(s32* source, s32* entrance, s32* battle, u8* preloadedTextures);
#endif
void HandleNameMenu(s32 charId);
void HandlePartySelectMenu(s32 mode);
void HandleShopMenu(s32 shopId);
void HandleSaveMenu(void);
void HandleBackupCharacterMateria(s32 charId);
void HandleRestoreCharacterMateria(s32 charId);
void HandleStealBestMateria(void);
void HandleReturnStolenMateria(void);
void HandleUnequipCharacterMateria(s32 charId);
void HandleScalePartyHp(void);
void HandleMasterMateriaCheck(s32 kind);
void HandleAddMasterMateria(s32 kind);
void HandleLoadCoinTexture(void);
void SnapshotPartyLevels(void);
s32 SysMenuShow(u8* tutorial);

u16 SysGzipGetSize(void);
s32 SysGzipPackDecompressById(u8* src, void* dst, s32 type);
void SysLoadDrawSync(void);

ArmorRecord* SysGetArmorAddressById(s32 armorId);
void SysMenuSetPosAddWindow(s16 enabled, s16 x, s16 y); // PC: menu_setNotificationWindowPosition
u8* SysKernTextAlloc(s32 size);

void TutorialInit(u8* script);
void SysAddBattleEarnedItems(void);
s32 SysResultsExpUpdate(s32 finishAll);
#ifndef BATTLE_MENU_H // which declares it with other types
void SysMenuDrawTexturedRect(s16 x, s16 y, u8 u, u8 v, s16 w, s16 h, s16 clutY, s16 semiTrans);
#endif
s32 g_FFTextLetterOffset;
s32 g_FFTextNumberOffset;
s32 BattleCopyMessageWithArgs(u8* dst, const u8* src, const u16* args);
#endif
