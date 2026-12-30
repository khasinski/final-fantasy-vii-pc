#include <string.h>
#include <game.h>

// The original copies 16 bytes at a time from the front, so an overlap with the destination in front is fine.
void SysMemCopy(void* dst, const void* src, u32 size) {
    u8* d = dst;
    const u8* s = src;

    for (; size >= 16; size -= 16, d += 16, s += 16) {
        u8 block[16];

        memcpy(block, s, sizeof(block));
        memcpy(d, block, sizeof(block));
    }
    for (; size != 0; size--) {
        *d++ = *s++;
    }
}
