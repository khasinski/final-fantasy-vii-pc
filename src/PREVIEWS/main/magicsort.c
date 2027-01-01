//! PSYQ=3.3 CC1=2.7.2 COMM=true

#include "main/main_private.h"

#define SORT_GROUPS 4 // healing, attack, indirect and other magic
#define SORT_GROUP_SIZE 24

#define MAGIC_ESCAPE 25
#define MAGIC_KNIGHTS (SUMMON_END - 1) // Knights of the Round

#define SORT_GROUP(place) ((place) >> 5)
#define SORT_POSITION(place) ((place) & 0x1F)

// Place of each group in the list, for each choice in the config menu
static const u8 g_MagicGroupOrders[][SORT_GROUPS] = {
    {0, 1, 2, 3}, {0, 2, 1, 3}, {2, 0, 1, 3}, {1, 0, 2, 3}, {1, 2, 0, 3}, {2, 1, 0, 3},
};

// Puts the magic list of a party member in the order picked in the config menu, three to
// a row. Rows without any magic are left out
void SysSortMagicInUnitStructure(s32 partyId) {
    u8 grid[SORT_GROUPS][SORT_GROUP_SIZE];
    u8 known[NUM_MAGICS];
    u8 index[NUM_MAGICS];
    MagicRecord copy[NUM_MAGICS];
    MagicRecord* magic;
    s32 i;
    s32 j;
    s32 dst;
    s32 order;
    u8 id;
    s32 n;
    u8* row;

    magic = g_ActiveCharacters[partyId].enabledMagic;
    order = CONFIG_MAGIC_ORDER(Savemap.config);
    for (i = 0; i < NUM_MAGICS; i++) {
        copy[i] = magic[i];
        if (magic[i].id != MAGIC_NONE) {
            index[magic[i].id] = i;
        }
        magic[i].id = MAGIC_NONE;
    }
    for (i = 0; i < SORT_GROUPS; i++) {
        for (j = SORT_GROUP_SIZE - 1; j >= 0; j--) {
            grid[i][j] = MAGIC_NONE;
        }
    }
#if defined(RETAIL_JP) && !defined(__psyz)
    for (i = 0; i < NUM_MAGICS; i++) {
#else
    for (i = 0; i < NUM_MAGICS - 2; i++) { // the last two are empty, their place is 0xFF
#endif
        grid[g_MagicGroupOrders[order][SORT_GROUP(g_MagicSortPlaces[i])]][SORT_POSITION(g_MagicSortPlaces[i])] = i;
    }
    for (i = NUM_MAGICS - 1; i >= 0; i--) {
        known[i] = MAGIC_NONE;
    }
    for (i = 0; i < NUM_MAGICS; i++) {
        id = copy[i].id;
        if (id != MAGIC_NONE) {
            known[id] = id;
        }
    }
    for (i = 0; i < SORT_GROUPS; i++) {
        for (j = 0; j < SORT_GROUP_SIZE; j++) {
            if (grid[i][j] != MAGIC_NONE) {
                grid[i][j] = known[grid[i][j]];
            }
        }
    }
    dst = 0;
    for (i = 0; i < SORT_GROUPS; i++) {
        for (j = 0; j < SORT_GROUP_SIZE; j += 3) {
            row = &grid[i][j];
            if ((row[0] & row[1] & row[2]) != MAGIC_NONE) {
                for (n = 0; n < 3; n++) {
                    if (row[n] != MAGIC_NONE) {
                        magic[dst] = copy[index[row[n]]];
                    }
                    dst++;
                }
            }
        }
    }
    for (i = 0; i < SUMMON_END; i++) {
        n = magic[i].id;
        if (n != MAGIC_NONE) {
            if (i >= NUM_MAGICS) {
                n += SUMMON_START;
            }
            if (n == MAGIC_ESCAPE || n == MAGIC_KNIGHTS) {
                magic[i].quadraAttacksLeft = 0;
            }
        }
    }
}

void SysNop(void) {}
