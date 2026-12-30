#include <game.h>

// Extracts LZSS data, a number of bytes at a time. The original is assembly that returns from the middle of its loop
// and goes on from there with the next call; here g_LzsStage remembers the place.
#define LZS_CHUNK_SIZE 0x4800

enum { LZS_STAGE_START, LZS_STAGE_TEST_FLAG, LZS_STAGE_READ_LENGTH, LZS_STAGE_SHIFT_FLAGS };

u8* g_LzsSrc; // the reader of the disc moves it back for every chunk
static u8* g_LzsDst;
static u32 g_LzsRemaining;
static u8* g_LzsDstStart;
static s32 g_LzsFlags;
static s32 g_LzsFlagBits;
static u32 g_LzsOffset;
static s32 g_LzsStage;
static s32 g_LzsStarted;

// Address of entry `index` of a pack: a table of byte offsets from its start.
void* SysCdromGetPackPointer(void* pack, s32 index) { return (u8*)pack + ((u32*)pack)[index]; }

// Prepares the extraction of `src` to `dst`. SysCdromContinueLzsExtract then does the work, chunk by chunk.
void SysCdromSetLzsExtract(void* src, void* dst) {
    g_LzsSrc = src;
    g_LzsDst = dst;
    g_LzsDstStart = dst;
    g_LzsStage = LZS_STAGE_START;
    g_LzsStarted = 0;
}

// Extracts one more chunk of LZS_CHUNK_SIZE compressed bytes. Returns 1 when there is more to do and 0 at the end.
s32 SysCdromContinueLzsExtract(void) {
    u8* src = g_LzsSrc;
    u8* dst = g_LzsDst;
    u32 remaining = g_LzsRemaining;
    u8* dstStart = g_LzsDstStart;
    s32 flags = g_LzsFlags;
    s32 flagBits = g_LzsFlagBits;
    u32 offset = g_LzsOffset;
    s32 chunk = LZS_CHUNK_SIZE;
    s32 stage = g_LzsStage;

    if (!g_LzsStarted) {
        g_LzsStarted = 1;
        remaining = *(u32*)src;
        src += 4;
        chunk -= 4;
        flagBits = 0;
    }

    for (;;) {
        if (stage == LZS_STAGE_START) {
            if (flagBits == 0) {
                flagBits = 8;
                flags = *src++;
                remaining--;
                chunk--;
                if (remaining == 0) {
                    return 0;
                }
                if (chunk == 0) {
                    g_LzsStage = LZS_STAGE_TEST_FLAG;
                    break;
                }
            }
            stage = LZS_STAGE_TEST_FLAG;
        }

        if (stage == LZS_STAGE_TEST_FLAG) {
            if (flags & 1) {
                *dst++ = *src++;
                remaining--;
                chunk--;
                if (remaining == 0) {
                    return 0;
                }
                if (chunk == 0) {
                    g_LzsStage = LZS_STAGE_SHIFT_FLAGS;
                    break;
                }
                stage = LZS_STAGE_SHIFT_FLAGS;
            } else {
                offset = *src++;
                chunk--;
                if (chunk == 0) {
                    g_LzsStage = LZS_STAGE_READ_LENGTH;
                    break;
                }
                stage = LZS_STAGE_READ_LENGTH;
            }
        }

        if (stage == LZS_STAGE_READ_LENGTH) {
            u32 lenByte = *src++;
            u8* end;
            u32 back;
            u8* ref;

            offset |= (lenByte & 0xF0) << 4;
            end = dst + (lenByte & 0xF) + 3;
            back = ((u32)(dst - dstStart) - (offset - 0xFEE)) & 0xFFF;
            ref = dst - back;
            while (ref < dstStart) {
                *dst++ = 0;
                ref++;
            }
            while (dst < end) {
                *dst++ = *ref++;
            }
            remaining -= 2;
            chunk--;
            if (remaining == 0) {
                return 0;
            }
            if (chunk <= 0) {
                g_LzsStage = LZS_STAGE_SHIFT_FLAGS;
                break;
            }
            stage = LZS_STAGE_SHIFT_FLAGS;
        }

        if (stage == LZS_STAGE_SHIFT_FLAGS) {
            flags >>= 1;
            flagBits--;
            stage = LZS_STAGE_START;
        }
    }

    g_LzsSrc = src;
    g_LzsDst = dst;
    g_LzsRemaining = remaining;
    g_LzsDstStart = dstStart;
    g_LzsFlags = flags;
    g_LzsFlagBits = flagBits;
    g_LzsOffset = offset;
    return 1;
}
