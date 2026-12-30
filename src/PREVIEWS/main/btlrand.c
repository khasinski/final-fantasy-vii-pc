//! PSYQ=3.3 CC1=2.7.2 G=8 COMM=true

#include "main/main_private.h"
#include "main/overlay.h"


u32 g_KernRndCallCount = 0;

static u8 g_KernRndTablePos[8];
static s32 g_KernRndPosIndex;

// Goes on with the next of the eight positions in the table.
void SysNextRndTablePos(void) {
    g_KernRndPosIndex++;
    g_KernRndPosIndex &= 7;
}

u8 SysGetRandomByteFromTable(void) { return g_KernRndTable[g_KernRndTablePos[g_KernRndPosIndex]++]; }

u8 SysGetRandomByteRange(s32 upperBound) { return (SysGetRandomByteFromTable() * upperBound) >> 8; }

// Seven calls out of eight take the high byte from the next position.
u16 SysRandomTwoBytes(void) {
    u8 lo;

    lo = SysGetRandomByteFromTable();
    if (g_KernRndCallCount++ & 7) {
        SysNextRndTablePos();
    }
    return (SysGetRandomByteFromTable() << 8) | lo;
}

void SysInitRndTablePos(s32 seed) {
    s32 i;

    for (i = 0; i < 8; i++) {
        g_KernRndTablePos[i] = seed;
        seed >>= 1;
    }
    g_KernRndPosIndex = 0;
}
