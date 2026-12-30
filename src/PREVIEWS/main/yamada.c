//! PSYQ=3.3 CC1=2.7.2 G=8 COMM=true

#include <libetc.h>
#include "main/main_private.h"
#include "main/yamada.h"
#include "unzip.h"
#include "main/main_calls.h"

#define TIM_HAS_CLUT 8

// Head of a TIM file and its first block: the CLUT if there is one, else the picture
typedef struct {
    u32 id;
    u32 mode;
    u32 blockSize; // in bytes, from this field on
    RECT rect;
    u32 data[1];
} TimFile;

u8 g_YamadaId[] = {'Y', 'A', 'M', 'A', '@', 'F', 'F', '7'}; // unused in the original
// Sectors and sizes of the INIT and BATTLE files, by YamadaFile. These are not the ones of this disc:
// SysLoadYamadaTable reads those
Yamada g_YamadaTable[YAMADA_FILE_NUM] = {
    {501, 2048},
    {502, 40960},
    {522, 16384},
    {10001, 2048},
    {10002, 14336},
    {10009, 90112},
    {10053, 4096},
    {10055, 139264},
    {10053, 4096},
    {0, 0},
};
// where each KERNEL.BIN section before the texts goes, by KernelID
void* g_KernelDataDst[9] = {
    g_BattleCommandTable, g_AttackTable, &g_KernelBattleData, Savemap.party, g_ItemTable, g_WeaponTable,
    g_ArmorTable, g_AccessoryTable, g_MateriaData,
};

static u8 g_FontWidthTable[1304];

// Sector of a YamadaFile
s32 SystemGetFileLBA(s32 fileNo) { return g_YamadaTable[fileNo].loc; }

static void SeekSector(s32 sectorNo) { SysCdromStartSeek(sectorNo, NULL); }

static void SeekYamadaFile(s32 fileNo) { SeekSector(g_YamadaTable[fileNo].loc); } // unused in the original

// Starts loading the module that runs after the battle, WORLD/WORLD.BIN or FIELD/FIELD.BIN
void SysLoadNextModule(void) { SystemLoadFileBySector(g_NextModuleLoc, g_NextModuleLen, g_NextModuleDst, NULL); }

void SysLoadYamadaFile(s32 fileNo, void* dst, void (*cb)(void)) {
    SystemLoadFileBySector(g_YamadaTable[fileNo].loc, g_YamadaTable[fileNo].len, dst, cb);
}

void SystemCdWaitCallback(void (*cb)(void)) {
    while (SystemCdromReadChain()) {
        if (cb) {
            cb();
        }
    }
}

static void SysYamadaNop(void) {} // unused in the original

// Reads the file table from INIT/YAMADA.BIN
void SysLoadYamadaTable(void) {
    u8 buf[2048];
    SystemLoadFileBySector(LBA_INIT_YAMADA, sizeof(buf), (u32*)&buf, NULL);
    SystemCdWaitCallback(NULL);
    SysMemCopy32(g_YamadaTable, &buf, sizeof(Yamada) * YAMADA_FILE_NUM);
}

static void SysRunYamadaModule(s32 fileNo, void (*entry)(void)) {
    SysLoadYamadaFile(fileNo, PACK_ADDR, NULL);
    SystemCdWaitCallback(NULL);
    SysGzipBinDecompress((GzHeader*)PACK_ADDR, MODULE_ADDR);
    entry();
}

// Runs the battle modules until one of them hands over to another part of the game
void SysRunBattleModules(void) {
    s32 running = -1;
    while (running) {
        switch (g_GameState) {
        case GAMESTATE_BROM:
            SystemCdWaitCallback(NULL);
            SysRunYamadaModule(BATTLE_BROM, BROM_Main);
            break;
        case GAMESTATE_BATTLE:
            SysBattleSwirlInit();
            SysRunYamadaModule(BATTLE_BATTLE, BATTLE_Main);
            break;
        default:
            running = 0;
            break;
        }
    }
}

// Unpacks KERNEL.BIN: the text sections go one after the other in the text buffer
void SysUnpackKernel(void) {
    s32 size;
    s32 kind;

    SysGzipSetDataBlock(PACK_ADDR);
    while (1) {
        kind = SysGzipGetType();
        if (kind == 0xFFFF) {
            break;
        }
        size = SysGzipGetSize();
        if (kind == KERNEL_TEXT) {
            SysGzipPackDecompressNextBlock(SysKernTextAlloc(size));
        } else if (g_KernelDataDst[kind]) {
            SysGzipPackDecompressNextBlock(g_KernelDataDst[kind]);
        }
    }
}

// Unpacks WINDOW.BIN: images go to VRAM, the font widths stay in RAM
void SysUnpackWindow(void) {
    u16 type;

    SysGzipSetDataBlock(PACK_ADDR);
    while (1) {
        type = SysGzipGetType();
        if (type == 0xFFFF) {
            break;
        }
        switch (type) {
        case 0:
            SysGzipPackDecompressNextBlock(IMAGE_ADDR);
            SysLoadDrawSync();
            SysLoadUncompressImg(IMAGE_ADDR);
            break;
        case 1:
            SysGzipPackDecompressNextBlock(g_FontWidthTable);
            break;
        }
    }
}

s32 g_BattleLoadFlags;
struct BattleCurrentAction* g_CurrentAction;

#ifndef RETAIL_JP
void SysBattleModeReset(void) {
    g_BattleLoadFlags = 0;
    g_BattleParams.mode = 0;
}
#endif

int SysLoadKernel(void) {
#ifdef RETAIL_JP
    g_CurrentAction = (struct BattleCurrentAction*)getScratchAddr(0);
    g_BattleLoadFlags = 0;
#else
    SysBattleModeReset();
    g_CurrentAction = (struct BattleCurrentAction*)getScratchAddr(0);
#endif
    g_FontWidths = g_FontWidthTable;
    SysLoadYamadaTable();
    SysKernTextInit();
    SysLoadYamadaFile(INIT_WINDOW, PACK_ADDR, SysUnpackWindow);
    SystemCdWaitCallback(NULL);
    SysLoadYamadaFile(INIT_KERNEL, PACK_ADDR, SysUnpackKernel);
    SystemCdWaitCallback(NULL);
    return 1;
}

// Loads the characters, items and materia a new game starts with
void SysLoadInitialSavemap(void) {
#ifdef RETAIL_JP
    g_BattleLoadFlags = 0;
#else
    SysBattleModeReset();
#endif
    SysLoadYamadaFile(INIT_KERNEL, PACK_ADDR, NULL);
    SystemCdWaitCallback(NULL);
    SysGzipPackDecompressById(PACK_ADDR, &Savemap.party, KERNEL_INIT);
}

#ifndef RETAIL_MAIN
// Stops drawing and waits for the GPU
static void SysStopDrawing(void) {
    while (BreakDraw() == BREAK_DRAW_BUSY) {
    }
    while (IsIdleGPU(1)) {
    }
}
#endif

// Sends a TIM to VRAM
void SysLoadUncompressImg(u8* tim) {
    TimFile* file = (TimFile*)tim;

    if (file->mode & TIM_HAS_CLUT) {
#ifndef RETAIL_MAIN
        SysStopDrawing();
#endif
        LoadImage(&file->rect, file->data);
        file = (TimFile*)((u32*)file + (file->blockSize >> 2)); // the fields are now those of the picture
    }
#ifndef RETAIL_MAIN
    SysStopDrawing();
#endif
    LoadImage(&file->rect, file->data);
}

void SysLoadDrawSync(void) { DrawSync(0); }

void SysMemCopy32(void* dst, const void* src, const s32 len) {
    s32 i;
    for (i = 0; i < len >> 2; i++) {
        ((s32*)dst)[i] = ((s32*)src)[i];
    }
}

// Number of the highest bit set, 0 also if there is none
s32 SysGetHighestBitNumber(u32 mask) {
    s32 i;
    for (i = 0;; i++) {
        mask >>= 1;
        if (!mask) {
            return i;
        }
    }
}

s32 SysCountActiveBits(u32 mask) {
    s32 count = 0;

    while (mask) {
        if (mask & 1) {
            count++;
        }
        mask >>= 1;
    }
    return count;
}

// This caller receives a full register. The u8 declaration in overlay.h would add a second mask.
s32 SysSelectRandomBit(u32 mask) {
    s32 bit = 0;
    s32 count = SysCountActiveBits(mask);

    if (count) {
        count = (SysGetRandomByteFromTable() * count) >> 8;
        for (bit = 1; bit != 0; bit <<= 1) {
            if ((mask & bit) && --count < 0) {
                break;
            }
        }
    }
    return bit;
}

u32 SysAddSubWithMaxMinBound(u32 value, u32 addend, u32 max, u32 isAdd) {
    u32 orig = value;

    if (isAdd) {
        value += addend;
        if (value < orig) {
            value = max;
        }
        if (max < value) {
            value = max;
        }
    } else {
        value -= addend;
        if (orig < value) {
            value = 0;
        }
    }
    return value;
}
