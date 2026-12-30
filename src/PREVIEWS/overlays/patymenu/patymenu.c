//! PSYQ=3.3 CC1=2.7.2
#include "menu/menu.h"

// The portraits on the developers' drive, no longer used
char* g_PatyPortraitFiles[14] = {
    "x:\\master\\menu\\data\\cloud.tim",  "x:\\master\\menu\\data\\barre.tim", "x:\\master\\menu\\data\\tifa.tim",
    "x:\\master\\menu\\data\\earith.tim", "x:\\master\\menu\\data\\red.tim",   "x:\\master\\menu\\data\\yufi.tim",
    "x:\\master\\menu\\data\\ketc.tim",   "x:\\master\\menu\\data\\bins.tim",  "x:\\master\\menu\\data\\cido.tim",
    "x:\\master\\menu\\data\\pcloud.tim", "x:\\master\\menu\\data\\pcefi.tim", "x:\\master\\menu\\data\\aya.tim",
    "x:\\master\\menu\\data\\aya.tim",    "x:\\master\\menu\\data\\choco.tim",
};
s32 g_PatyCursor;      // selected party slot
u8 g_PatyBuffer[4916]; // unused in the original
u32 g_PatyAvatarClutVramBackup[AVATAR_CLUT_BACKUP_WORDS];
u32 g_PatyFontVramBackup[FONT_BACKUP_WORDS + CLUT_BACKUP_WORDS];

// The portraits of all characters go over a part of the font, which is kept with the place of their CLUTs.
void PATYMENU_Init(void) {
    s32 unused[2]; // unused, but the original has room for it on the stack

    SysMenuStoreFontPageVram(g_PatyFontVramBackup);
    DrawSync(0);
    SysMenuStoreAvatarClutVram(g_PatyAvatarClutVramBackup);
    DrawSync(0);
    SysMenuLoadAvatars();
    DrawSync(0);
}

static void RestoreVram(void) {
    SysMenuLoadCharacterClutFromRam(g_PartyPortraitClut);
    DrawSync(0);
    SysMenuRestoreFontPageVram(g_PatyFontVramBackup);
    DrawSync(0);
    SysMenuRestoreAvatarClutVram(g_PatyAvatarClutVramBackup);
    DrawSync(0);
}

// Debug party editor. Up/Down pick a slot, Left/Right cycle through the
// characters and "empty", Circle swaps front and back row, Cross leaves.
// Young Cloud, Sephiroth and an empty slot have no name and portrait here: the id is shown instead.
void PATYMENU_Main(void) {
    MenuRect win;
    RECT tw;
    s32 i;

    SysMenuDrawMenuList(g_MenuRenderBufferIndex);
    SysMenuDrawCursor(16, g_PatyCursor * 56 + 52);
    for (i = 0; i < NUM_PARTY; i++) {
        // The casts are needed by the compiler
        if ((s8)Savemap.partyID[i] != (s8)CHAR_EMPTY && Savemap.partyID[i] < NUM_CHARACTERS) {
            SysMenuDrawString(160, i * 56 + 56, Savemap.party[Savemap.partyID[i]].name, TEXT_WHITE);
        } else {
            SysMenuDrawDigitsWithoutLeadingZeroes(160, i * 56 + 56, Savemap.partyID[i], 5, TEXT_WHITE);
        }
        if ((s8)Savemap.partyID[i] != (s8)CHAR_EMPTY && Savemap.partyID[i] < NUM_CHARACTERS) {
            SysMenuDrawAvatar2(!(Savemap.party[Savemap.partyID[i]].order & 1) * 24 + 80, i * 56 + 36, 48, 48,
                               Savemap.partyID[i] < 5 ? 0 : 48, Savemap.partyID[i] % 5 * 48, 48, 48, Savemap.partyID[i],
                               0);
        }
        setRECT(&tw, 0, 0, 256, 256);
        SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &tw);
        SysMenuSetWindowRect(&win, 0, i * 56 + 32, 364, 56);
        SysMenuDrawWindow(&win);
    }
    if (g_Pad0KeysRepeat & PAD_DOWN) {
        g_PatyCursor = (g_PatyCursor + 1) % NUM_PARTY;
    }
    if (g_Pad0KeysRepeat & PAD_UP) {
        if (--g_PatyCursor < 0) {
            g_PatyCursor = NUM_PARTY - 1;
        }
    }
    if (g_Pad0KeysRepeat & PAD_RIGHT) {
        Savemap.partyID[g_PatyCursor]++;
        if (Savemap.partyID[g_PatyCursor] == CHAR_SEPHIROTH + 1) {
            Savemap.partyID[g_PatyCursor] = CHAR_EMPTY;
        }
    }
    if (g_Pad0KeysRepeat & PAD_LEFT) {
        Savemap.partyID[g_PatyCursor]--;
        if ((s8)Savemap.partyID[g_PatyCursor] == (s8)CHAR_EMPTY - 1) {
            Savemap.partyID[g_PatyCursor] = CHAR_SEPHIROTH;
        }
    }
    if (g_Pad0KeysRepeat & PAD_CIRCLE) {
        // Original debug-menu bug: indexes party[9] without checking CHAR_EMPTY, 9, or 10.
        Savemap.party[Savemap.partyID[g_PatyCursor]].order ^= 1;
    }
    if (g_Pad0KeysRepeat & PAD_CROSS) {
        SysMenuSetMenuListAnimation(MENU_LIST_LEAVING_MENU, YAMA_NONE);
        SysMenuLoadMenuFileById(YAMA_NONE);
        SysMenuLoadParty();
        g_PartyLimitsPending = 1;
        RestoreVram();
    }
}
