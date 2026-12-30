//! G=8 COMM=true

#include <host/overlay.h>
#include "main/main_private.h"
#ifndef VERSION_SAMPLER
#include "unzip.h"
#endif

// Archives of gzip blocks, each after a header of three u16: packed size, unpacked size
// and type. A packed size of 0 ends the archive
#define BIN_HDR_SIZE 6

static u8* s_Bin;

void SysGzipSetDataBlock(u8* bin) { s_Bin = bin; }

u16 SysGzipGetType(void) {
    u16 zippedSize;
    u16 type;

    zippedSize = s_Bin[0] | (s_Bin[1] << 8);
    type = 0xFFFF;
    if (zippedSize != 0) {
        type = s_Bin[4] | (s_Bin[5] << 8);
    }
    return type;
}

u16 SysGzipGetSize(void) {
    u16 zippedSize;
    u16 size;

    zippedSize = s_Bin[0] | (s_Bin[1] << 8);
    size = 0;
    if (zippedSize != 0) {
        size = s_Bin[2] | (s_Bin[3] << 8);
    }
    return size;
}

u32 SysGzipPackDecompressNextBlock(u8* dst) {
    u16 zippedSize;
    s32 size;

    size = -1;
    if (zippedSize = s_Bin[0] | (s_Bin[1] << 8)) {
        size = Unzip(s_Bin + BIN_HDR_SIZE, dst);
        if (size == (s_Bin[2] | (s_Bin[3] << 8))) {
            s_Bin += zippedSize + BIN_HDR_SIZE;
        }
    }
    return size;
}

#ifndef VERSION_SAMPLER
// Unpacks the first block of the type and returns its size, -1 if there is none.
// https://wiki.ffrtt.ru/index.php/FF7/Kernel/Low_level_libraries#BIN-GZIP_Type_Archives
s32 SysGzipPackDecompressById(u8* src, void* dst, s32 type) {
    u16 zippedSize;
    s32 size;

    size = -1;
    while (zippedSize = (src[0] | (src[1] << 8))) {
        if ((src[4] | (src[5] << 8)) == type) {
            size = Unzip(src + BIN_HDR_SIZE, dst);
            break;
        }
        src += zippedSize + BIN_HDR_SIZE;
    }
    return size;
}

// Unpacks a program module and clears its bss, which comes right after
void SysGzipBinDecompress(GzHeader* src, u8* dst) {
    s32 i;
    s32* bss;
    u32 len;
    s32 bssLen;

    bssLen = src->bssLen;
    len = src->len;
    Unzip((u8*)(src + 1), dst);
    HostOverlayLoaded(dst, len, 0);
    bss = (s32*)&dst[(len >> 2) << 2];
    bssLen = (u32)bssLen >> 2;
    for (i = 0; i < bssLen; i++) {
        bss[i] = 0;
    }
}
#endif
