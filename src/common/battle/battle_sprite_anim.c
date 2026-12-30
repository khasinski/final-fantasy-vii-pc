#include "battle/battle_private.h"
#include <host/gte.h>

// Draws one frame of an animated sprite: a list of POLY_FT4 sprites. Bit 15 of the frame
// number turns on a clut offset.

typedef struct { u32 flags, pos, uv, clutTpage, size; } BattleSpriteAnimAddSprite;
void* BattleSpriteAnimAdd(SpriteRenderDesc* sprite, OT_TYPE* ot, s32 depth, void* buffer) {
    SpriteRenderDesc* desc = sprite;
    u8* prim = buffer;
    BattleSpriteAnimAddSprite* spr;
    u8* p;
    u32 a, b, c, d;
    u32 t;
    u32 flags;
    u32 color;
    s32 n;
    s32 trz;
    u32 clutAdd;

    color = *(u32*)&desc->color;
    clutAdd = 0;
    n = desc->frameIndex;
    if (n & 0x8000) {
        n &= 0x7FFF;
        clutAdd = (u16)desc->clutBias;
    }
    // Many effects ask for one picture after the last. The original found the start of the next animation there, which
    // draws nothing.
    if (n >= desc->frames->frameCount) return prim;
    p = (u8*)desc->frames + 8;
    while (--n >= 0) { // skip the frames before it: s16 pad, s16 count, sprites
        p += 4 + ((s16*)p)[1] * sizeof(BattleSpriteAnimAddSprite);
    }
    n = ((s16*)p)[1];
    spr = (BattleSpriteAnimAddSprite*)(p + 4);
    if (--n < 0) return prim;
    trz = Psyz_GteCtrlRead(7);
    if (trz <= 0 || trz > 0xFFFF) return prim; // the original writes past the table for what is further away
    ot += trz >> (16 - depth);
    do {
        a = (spr->pos & 0x1FFF1FFF) << 3;
        b = ((spr->size & 0xFF) << 3) + a;
        c = (spr->size & 0xFF0000) << 3;
        d = (b + c) & 0xFFF8FFF8;
        c = (c + a) & 0xFFF8FFF8;
        b &= 0xFFF8FFF8;
        Psyz_GteDataWrite(0, a);
        Psyz_GteDataWrite(1, 0);
        Psyz_GteDataWrite(2, b);
        Psyz_GteDataWrite(3, 0);
        Psyz_GteDataWrite(4, c);
        Psyz_GteDataWrite(5, 0);
        Psyz_GteCommand(0x0280030);
        setlen(prim, 9);
        addPrim(ot, prim);
        a = Psyz_GteDataRead(12);
        b = Psyz_GteDataRead(13);
        c = Psyz_GteDataRead(14);
        *(u32*)(PACKET_AT(prim, 0x08)) = a;
        *(u32*)(PACKET_AT(prim, 0x10)) = b;
        *(u32*)(PACKET_AT(prim, 0x18)) = c;
        Psyz_GteDataWrite(0, d);
        Psyz_GteDataWrite(1, 0);
        Psyz_GteCommand(0x0180001);
        GteSwc2(14, PACKET_AT(prim, 0x20));

        // a, b: left u and top v; c, d: right u and bottom v
        flags = spr->flags;
        a = spr->uv;
        c = spr->size;
        if (flags & 0x200) c >>= 8; // texture size apart from the size on screen
        c &= 0xFF00FF;
        c += a;
        b = a >> 16;
        d = c >> 16;
        if (flags & 1) { // mirrored in x
            t = a;
            a = c - 1;
            c = t;
        }
        if (flags & 2) { // mirrored in y
            t = b;
            b = d - 1;
            d = t;
        }
        *PACKET_AT(prim, 0x0C) = a;
        *PACKET_AT(prim, 0x1C) = a;
        *PACKET_AT(prim, 0x0D) = b;
        *PACKET_AT(prim, 0x15) = b;
        *PACKET_AT(prim, 0x14) = c;
        *PACKET_AT(prim, 0x24) = c;
        *PACKET_AT(prim, 0x1D) = d;
        *PACKET_AT(prim, 0x25) = d;
        t = color;
        if (flags & 0x100) t |= 0x02000000;
        *(u32*)(PACKET_AT(prim, 0x04)) = t;
        *(u16*)(PACKET_AT(prim, 0x16)) = spr->clutTpage;
        *(u16*)(PACKET_AT(prim, 0x0E)) = (spr->clutTpage >> 16) + clutAdd;
        spr++;
        prim += PACKET_SIZE(0x28);
    } while (n-- > 0);
    return prim;
}
