// Movies: the ring of sectors that libcd fills while a disc plays, and the first step of the decoder.
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <common.h>
#include <libcd.h>
#include <libetc.h>
#include <host/disc.h>
#include <host/sdk.h>

#define FRAME_MARK 0x0160
#define FRAME_TYPE 0x8001
#define FRAME_HEADER_SIZE 32
#define FRAME_SECTOR_BYTES 2016
#define MAX_FRAME_SECTORS 64
#define SECTORS_PER_SECOND 150
#define MAX_GAP 600 // sectors without a picture before the stream counts as over

extern CdlLOC CD_pos;

s32 StCdIntrFlag;

static struct {
    s32 active;
    s32 first;       // sector where the drive began
    s32 next;        // sector that comes next out of the ring
    s32 startVSync;
    s32 ringSectors;
    u8 header[FRAME_HEADER_SIZE];
    _Alignas(16) u8 data[MAX_FRAME_SECTORS * FRAME_SECTOR_BYTES + 16];
} s_Stream;

void HostStSetRing(u32* ring, u32 sectors) { s_Stream.ringSectors = sectors; }

void HostStUnSetRing(void) { s_Stream.active = 0; }

void HostStSetStream(u32 rgb24, u32 start, u32 end, void (*first)(), void (*second)()) {}

void HostStSetMask(u32 mask, u32 start, u32 end) {}

s32 HostStGetBackloc(CdlLOC* loc) {
    CdIntToPos(s_Stream.next, loc);
    return 0;
}

// Reads on from the last CdlSetloc. libcd plays the sound of the movie; the pictures are fetched here.
s32 HostCdRead2(s32 mode) {
    u8 param = mode & ~CdlModeStream;

    s_Stream.first = CdPosToInt(&CD_pos);
    s_Stream.next = s_Stream.first;
    s_Stream.startVSync = VSync(-1);
    s_Stream.active = 1;
    CdControl(CdlSetmode, &param, NULL);
    return CdControl(CdlReadS, NULL, NULL);
}

// How many sectors the drive has read, by the clock of the game.
static s32 GetReadCount(void) { return (VSync(-1) - s_Stream.startVSync) * SECTORS_PER_SECOND / 60; }

void StRingStatus(s16* free, s16* filled) {
    s32 count = s_Stream.active ? s_Stream.first + GetReadCount() - s_Stream.next : 0;

    if (count > s_Stream.ringSectors) {
        count = s_Stream.ringSectors;
    }
    *filled = count;
    *free = s_Stream.ringSectors - count;
}

static u16 Read16(const u8* p) { return p[0] | p[1] << 8; }

// Puts the next picture together. Returns the sector after it, or -1 when there is none.
static s32 ReadFrame(void) {
    u8 raw[DISC_SECTOR_SIZE];
    const u8* data = raw + DISC_DATA_OFFSET;
    s32 sector = s_Stream.next;
    s32 count = 0;
    s32 gap = 0;

    while (gap < MAX_GAP && HostDiscReadSector(sector++, raw)) {
        if (Read16(data) != FRAME_MARK || Read16(data + 2) != FRAME_TYPE || Read16(data + 4) != count) {
            if (Read16(data) != FRAME_MARK) {
                gap++;
                continue; // sound
            }
            count = 0; // the drive began in the middle of a picture
            if (Read16(data + 4) != 0) {
                continue;
            }
        }
        if (Read16(data + 6) > MAX_FRAME_SECTORS) {
            return -1;
        }
        if (count == 0) {
            memcpy(s_Stream.header, data, FRAME_HEADER_SIZE);
        }
        memcpy(s_Stream.data + count * FRAME_SECTOR_BYTES, data + FRAME_HEADER_SIZE, FRAME_SECTOR_BYTES);
        if (++count == Read16(data + 6)) {
            return sector;
        }
    }
    return -1;
}

// 0 = the next picture is complete. The game asks again and again; the time passes here meanwhile.
s32 HostStGetNext(u32** data, void** header) {
    s32 end;

    if (!s_Stream.active || (end = ReadFrame()) < 0) {
        VSync(0);
        return 1;
    }
    while (s_Stream.first + GetReadCount() < end) {
        VSync(0);
    }
    s_Stream.next = end;
    *data = (u32*)s_Stream.data;
    *header = s_Stream.header;
    return 0;
}

s32 HostStFreeRing(u32* data) { return 0; }

#define CODE_END 0xFE00
#define ESCAPE_LENGTH 6 // 000001, then 16 bits with run and level
#define MAX_CODE_LENGTH 17

// The codes of MPEG-1 for run and level, without the bit for the sign.
static const struct {
    u8 length;
    u8 code;
    u8 run;
    u8 level;
} s_Codes[] = {
    {2, 0x03, 0, 1}, {3, 0x03, 1, 1}, {4, 0x04, 0, 2}, {4, 0x05, 2, 1}, {5, 0x05, 0, 3}, {5, 0x06, 4, 1},
    {5, 0x07, 3, 1}, {6, 0x04, 7, 1}, {6, 0x05, 6, 1}, {6, 0x06, 1, 2}, {6, 0x07, 5, 1}, {7, 0x04, 2, 2},
    {7, 0x05, 9, 1}, {7, 0x06, 0, 4}, {7, 0x07, 8, 1}, {8, 0x20, 13, 1}, {8, 0x21, 0, 6}, {8, 0x22, 12, 1},
    {8, 0x23, 11, 1}, {8, 0x24, 3, 2}, {8, 0x25, 1, 3}, {8, 0x26, 0, 5}, {8, 0x27, 10, 1}, {10, 0x08, 16, 1},
    {10, 0x09, 5, 2}, {10, 0x0A, 0, 7}, {10, 0x0B, 2, 3}, {10, 0x0C, 1, 4}, {10, 0x0D, 15, 1}, {10, 0x0E, 14, 1},
    {10, 0x0F, 4, 2}, {12, 0x10, 0, 11}, {12, 0x11, 8, 2}, {12, 0x12, 4, 3}, {12, 0x13, 0, 10}, {12, 0x14, 2, 4},
    {12, 0x15, 7, 2}, {12, 0x16, 21, 1}, {12, 0x17, 20, 1}, {12, 0x18, 0, 9}, {12, 0x19, 19, 1}, {12, 0x1A, 18, 1},
    {12, 0x1B, 1, 5}, {12, 0x1C, 3, 3}, {12, 0x1D, 0, 8}, {12, 0x1E, 6, 2}, {12, 0x1F, 17, 1}, {13, 0x10, 10, 2},
    {13, 0x11, 9, 2}, {13, 0x12, 5, 3}, {13, 0x13, 3, 4}, {13, 0x14, 2, 5}, {13, 0x15, 1, 7}, {13, 0x16, 1, 6},
    {13, 0x17, 0, 15}, {13, 0x18, 0, 14}, {13, 0x19, 0, 13}, {13, 0x1A, 0, 12}, {13, 0x1B, 26, 1}, {13, 0x1C, 25, 1},
    {13, 0x1D, 24, 1}, {13, 0x1E, 23, 1}, {13, 0x1F, 22, 1}, {14, 0x10, 0, 31}, {14, 0x11, 0, 30}, {14, 0x12, 0, 29},
    {14, 0x13, 0, 28}, {14, 0x14, 0, 27}, {14, 0x15, 0, 26}, {14, 0x16, 0, 25}, {14, 0x17, 0, 24}, {14, 0x18, 0, 23},
    {14, 0x19, 0, 22}, {14, 0x1A, 0, 21}, {14, 0x1B, 0, 20}, {14, 0x1C, 0, 19}, {14, 0x1D, 0, 18}, {14, 0x1E, 0, 17},
    {14, 0x1F, 0, 16}, {15, 0x10, 0, 40}, {15, 0x11, 0, 39}, {15, 0x12, 0, 38}, {15, 0x13, 0, 37}, {15, 0x14, 0, 36},
    {15, 0x15, 0, 35}, {15, 0x16, 0, 34}, {15, 0x17, 0, 33}, {15, 0x18, 0, 32}, {15, 0x19, 1, 14}, {15, 0x1A, 1, 13},
    {15, 0x1B, 1, 12}, {15, 0x1C, 1, 11}, {15, 0x1D, 1, 10}, {15, 0x1E, 1, 9}, {15, 0x1F, 1, 8}, {16, 0x10, 1, 18},
    {16, 0x11, 1, 17}, {16, 0x12, 1, 16}, {16, 0x13, 1, 15}, {16, 0x14, 6, 3}, {16, 0x15, 16, 2}, {16, 0x16, 15, 2},
    {16, 0x17, 14, 2}, {16, 0x18, 13, 2}, {16, 0x19, 12, 2}, {16, 0x1A, 11, 2}, {16, 0x1B, 31, 1}, {16, 0x1C, 30, 1},
    {16, 0x1D, 29, 1}, {16, 0x1E, 28, 1}, {16, 0x1F, 27, 1},
};

static struct {
    u8 length; // 0 = no such code
    u16 value;
} s_CodeTable[1 << MAX_CODE_LENGTH];

static void AddCode(u32 code, s32 length, u16 value) {
    u32 first = code << (MAX_CODE_LENGTH - length);
    u32 i;

    for (i = 0; i < 1u << (MAX_CODE_LENGTH - length); i++) {
        s_CodeTable[first + i].length = length;
        s_CodeTable[first + i].value = value;
    }
}

static void BuildCodeTable(void) {
    u32 i;

    AddCode(2, 2, CODE_END);
    AddCode(1, ESCAPE_LENGTH, 0);
    for (i = 0; i < LEN(s_Codes); i++) {
        s32 run = s_Codes[i].run << 10;

        AddCode(s_Codes[i].code * 2, s_Codes[i].length + 1, run | s_Codes[i].level);
        AddCode(s_Codes[i].code * 2 + 1, s_Codes[i].length + 1, run | (-s_Codes[i].level & 0x3FF));
    }
}

typedef struct {
    const u8* data;
    uint64_t bits;
    s32 count;
} BitReader;

static u32 PeekBits(BitReader* reader, s32 count) {
    while (reader->count < count) {
        reader->bits = reader->bits << 16 | Read16(reader->data);
        reader->data += 2;
        reader->count += 16;
    }
    return reader->bits >> (reader->count - count) & ((1u << count) - 1);
}

static u32 GetBits(BitReader* reader, s32 count) {
    u32 value = PeekBits(reader, count);

    reader->count -= count;
    return value;
}

// Turns one picture (versions 1 and 2 of the format have the same layout) into the data for MDEC.
s32 HostDecDCTvlc(const void* picture, u32* output) {
    const u8* source = picture;
    BitReader reader = {source + 8, 0, 0};
    u32 words = Read16(source);
    u16* out = (u16*)output + 2;
    u16* end = out + words * 2;
    u16 scale = Read16(source + 4) << 10;

    if (s_CodeTable[0x1FFFF].length == 0) {
        BuildCodeTable();
    }
    if (Read16(source + 2) != 0x3800 || Read16(source + 6) - 1u > 1) {
        fprintf(stderr, "movie: picture of version %d with mark %04X\n", Read16(source + 6), Read16(source + 2));
        return -1;
    }
    output[0] = words | 0x3800u << 16;
    while (out < end && PeekBits(&reader, 10) != 0x1FF) {
        *out++ = scale | GetBits(&reader, 10);
        while (out < end) {
            u32 bits = PeekBits(&reader, MAX_CODE_LENGTH);
            s32 length = s_CodeTable[bits].length;

            if (length == 0) {
                return -1;
            }
            reader.count -= length;
            if (length == ESCAPE_LENGTH && bits >> (MAX_CODE_LENGTH - ESCAPE_LENGTH) == 1) {
                *out++ = GetBits(&reader, 16);
                continue;
            }
            *out++ = s_CodeTable[bits].value;
            if (s_CodeTable[bits].value == CODE_END) {
                break;
            }
        }
    }
    while (out < end) {
        *out++ = CODE_END;
    }
    return 0;
}
