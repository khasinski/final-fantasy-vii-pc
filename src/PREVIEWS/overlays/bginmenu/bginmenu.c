//! PSYQ=3.3 CC1=2.7.2
#include "menu/menu.h"

// 16-bit value at any byte of a field script memory bank.
typedef struct {
    u8 lo;
    u8 hi;
} BankU16;

s32 g_BginMenuState = -1; // index of the active table
MenuRect g_BginWindows[2] = {
    {0, 5, 364, 24},
    {0, 29, 364, 195},
};
u8 g_BginUnderConstruction[8] = {0x53, 0x69, 0x17, 0x61, 0xA1, 0x69, 0xFF} /* "こうじちゅう" */;     // "under construction"
s32 g_BginStateOrder[8] = {4, 3, 2, 1, -1, -1, -1, -1}; // unused in the original
u8 g_MagicMateriaIds[21] = {MASTER_MAGIC_MATERIA};
u8 g_SummonMateriaIds[16] = {MASTER_SUMMON_MATERIA};
u8 g_CommandMateriaIds[7] = {MASTER_COMMAND_MATERIA};
u8 g_BahamutMateriaIds[2] = {MASTER_BAHAMUT_MATERIA};
MenuTable g_BginMenuTables[3];

// Operand of the two master materia commands of the field scripts
enum { MASTER_KIND_MAGIC, MASTER_KIND_SUMMON, MASTER_KIND_COMMAND, MASTER_KIND_BAHAMUT_ZERO };

void BGINMENU_Init(void) {
    s32 unused[2]; // unused, but the original has room for it on the stack

    SysMenuSetCursorMovement(&g_BginMenuTables[0], 0, 0, 1, 3, 0, 0, 1, 3, 0, 0, WRAP_NONE, WRAP_SAME, SCROLL_NONE);
    SysMenuSetCursorMovement(&g_BginMenuTables[1], 0, 0, 1, 3, 0, 0, 1, 9, 0, 0, WRAP_NONE, WRAP_NONE, SCROLL_NONE);
    g_BginMenuState = 0;
}

// Placeholder screen: only the cursor moves, Cross goes back to the main menu.
void BGINMENU_Main(void) {
    s32 unused[4]; // unused, but the original has room for it on the stack
    s32 i;

    SysMenuDrawMenuList(g_MenuRenderBufferIndex);
    if (g_BginMenuState == 0) {
        SysMenuDrawCursor(0, g_BginWindows[1].y + g_BginMenuTables[0].row * 64 + 32);
    }
    SysMenuDrawString(16, 11, g_BginUnderConstruction, TEXT_WHITE);
    for (i = 0; i < LEN(g_BginWindows); i++) {
        SysMenuDrawWindow(&g_BginWindows[i]);
    }
    SysMenuHandleButtons(&g_BginMenuTables[g_BginMenuState]);
    if (g_Pad0KeysRepeat & PAD_CROSS) {
        SysMenuSetMenuListAnimation(MENU_LIST_LEAVING_MENU, YAMA_NONE);
        SysMenuLoadMenuFileById(YAMA_NONE);
    }
}

void BGINMENU_Exit(void) {}

// Nothing calls this.
static s32 CountEquippedMateria(s32 charId) {
    s32 i;
    s32 count;

    for (i = 0, count = 0; i < NUM_MATERIA_ROW; i++) {
        if (Savemap.party[charId].materia_weapon[i] != MATERIA_EMPTY) {
            count++;
        }
    }

    for (i = 0; i < NUM_MATERIA_ROW; i++) {
        if (Savemap.party[charId].materia_armor[i] != MATERIA_EMPTY) {
            count++;
        }
    }

    return count;
}

static s32 BankRead16(BankU16* p) { return p->lo | (p->hi << 8); }

// Nothing calls this.
static void BankWrite16(BankU16* p, u16 value) {
    p->lo = value;
    p->hi = value >> 8;
}

// Scales the current HP of the first five characters, Cloud to Red XIII, each by its own ratio out of 65535 in the
// place of the gauges of the motorcycle chase. The result is at least 1.
void BGINMENU_ScalePartyHp(void) {
    s32 i;
    s32 scaled;

    for (i = 0; i < 5; i++) {
        scaled = Savemap.party[i].curHP * BankRead16((BankU16*)&Savemap.memory_bank_1[BANK1_HIGHWAY_HP] + i) / 65535;
        if (scaled <= 0) {
            scaled = 1;
        }
        Savemap.party[i].curHP = scaled;
    }
}

// Removes one mastered copy of the materia from the equipment of the characters in the PHS or the inventory.
static void RemoveMasteredMateria(s32 materiaId) {
    s32 i, j;

    materiaId |= MATERIA_AP_MASTER << 8;

    for (i = 0; i < NUM_CHARACTERS; i++) {
        if ((Savemap.phs_visibility_mask >> i) & 1) {
            for (j = 0; j < NUM_MATERIA_ROW; j++) {
                if (Savemap.party[i].materia_weapon[j] == materiaId) {
                    Savemap.party[i].materia_weapon[j] = MATERIA_EMPTY;
                    return;
                }
            }
            for (j = 0; j < NUM_MATERIA_ROW; j++) {
                if (Savemap.party[i].materia_armor[j] == materiaId) {
                    Savemap.party[i].materia_armor[j] = MATERIA_EMPTY;
                    return;
                }
            }
        }
    }

    for (j = 0; j < MAX_MATERIA_COUNT; j++) {
        if (Savemap.materia[j] == materiaId) {
            Savemap.materia[j] = MATERIA_EMPTY;
            return;
        }
    }
}

// Looks through the equipment of every character in the PHS and the inventory.
// Materia is stored as id | (ap << 8), an AP of 0xFFFFFF marks a mastered one.
static s32 PartyHasMasteredMateria(s32 materiaId) {
    s32 i, j;
    u32 materia;
    u32 ap;

    for (i = 0; i < NUM_CHARACTERS; i++) {
        if ((Savemap.phs_visibility_mask >> i) & 1) {
            for (j = 0; j < NUM_MATERIA_ROW; j++) {
                materia = Savemap.party[i].materia_weapon[j];
                ap = MATERIA_AP(materia);
                if (ap == MATERIA_AP_MASTER && MATERIA_ID(materia) == materiaId) {
                    return 1;
                }
            }
            for (j = 0; j < NUM_MATERIA_ROW; j++) {
                materia = Savemap.party[i].materia_armor[j];
                ap = MATERIA_AP(materia);
                if (ap == MATERIA_AP_MASTER && MATERIA_ID(materia) == materiaId) {
                    return 1;
                }
            }
        }
    }

    for (j = 0; j < MAX_MATERIA_COUNT; j++) {
        materia = Savemap.materia[j];
        ap = MATERIA_AP(materia);
        if (ap == MATERIA_AP_MASTER && MATERIA_ID(materia) == materiaId) {
            return 1;
        }
    }

    return 0;
}

// Same search, mastered or not.
static s32 PartyHasMateria(s32 materiaId) {
    s32 i, j;

    for (i = 0; i < NUM_CHARACTERS; i++) {
        if ((Savemap.phs_visibility_mask >> i) & 1) {
            for (j = 0; j < NUM_MATERIA_ROW; j++) {
                if (MATERIA_ID(Savemap.party[i].materia_weapon[j]) == materiaId) {
                    return 1;
                }
            }
            for (j = 0; j < NUM_MATERIA_ROW; j++) {
                if (MATERIA_ID(Savemap.party[i].materia_armor[j]) == materiaId) {
                    return 1;
                }
            }
        }
    }

    for (j = 0; j < MAX_MATERIA_COUNT; j++) {
        if (MATERIA_ID(Savemap.materia[j]) == materiaId) {
            return 1;
        }
    }

    return 0;
}

// Tells the field script, whether the party has every materia a master materia or Bahamut ZERO is given for:
// the ones for a master materia mastered.
void BGINMENU_CheckMasterMateria(s32 kind) {
    s32 i;

    Savemap.memory_bank_5[BANK5_MASTER_MATERIA_READY] = 0;
    switch (kind) {
    case MASTER_KIND_MAGIC:
        for (i = 0; i < LEN(g_MagicMateriaIds); i++) {
            if (!PartyHasMasteredMateria(g_MagicMateriaIds[i])) {
                return;
            }
        }
        break;
    case MASTER_KIND_SUMMON:
        for (i = 0; i < LEN(g_SummonMateriaIds); i++) {
            if (!PartyHasMasteredMateria(g_SummonMateriaIds[i])) {
                return;
            }
        }
        break;
    case MASTER_KIND_COMMAND:
        for (i = 0; i < LEN(g_CommandMateriaIds); i++) {
            if (!PartyHasMasteredMateria(g_CommandMateriaIds[i])) {
                return;
            }
        }
        break;
    case MASTER_KIND_BAHAMUT_ZERO:
        for (i = 0; i < LEN(g_BahamutMateriaIds); i++) {
            if (!PartyHasMateria(g_BahamutMateriaIds[i])) {
                return;
            }
        }
        break;
    }
    Savemap.memory_bank_5[BANK5_MASTER_MATERIA_READY] = 1;
}

// Trades the mastered materia for the master materia. Bahamut ZERO is given for nothing in return.
void BGINMENU_AddMasterMateria(s32 kind) {
    s32 i;

    switch (kind) {
    case MASTER_KIND_MAGIC:
        for (i = 0; i < LEN(g_MagicMateriaIds); i++) {
            RemoveMasteredMateria(g_MagicMateriaIds[i]);
        }
        SysMenuAddMateria(MATERIA_MASTER_MAGIC);
        break;
    case MASTER_KIND_SUMMON:
        for (i = 0; i < LEN(g_SummonMateriaIds); i++) {
            RemoveMasteredMateria(g_SummonMateriaIds[i]);
        }
        SysMenuAddMateria(MATERIA_MASTER_SUMMON);
        break;
    case MASTER_KIND_COMMAND:
        for (i = 0; i < LEN(g_CommandMateriaIds); i++) {
            RemoveMasteredMateria(g_CommandMateriaIds[i]);
        }
        SysMenuAddMateria(MATERIA_MASTER_COMMAND);
        break;
    case MASTER_KIND_BAHAMUT_ZERO:
        SysMenuAddMateria(MATERIA_BAHAMUT_ZERO);
        break;
    }
}
