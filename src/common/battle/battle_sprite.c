#include "battle/battle_private.h"
#include <host/gte.h>

// Projects one flat sprite (POLY_FT4) described by a BattleSpriteDesc and links it.

typedef struct {
    u32 pos, size, color, clutTpage;
} SpriteWords;

void* BattleEffectSpriteAdd(BattleSpriteDesc* sprite, OT_TYPE* ot, s32 depth, void* buffer) {
    SpriteWords* desc = (SpriteWords*)sprite;
    u8* prim = buffer;
    u32 a, b, c, d;
    u32 size;
    u32 uv;
    s32 trz;

    size = desc->size;
    a = (desc->pos & 0x1FFF1FFF) << 3;
    b = ((size & 0xFF0000) >> 13) + a;
    c = (size & 0xFF000000) >> 5;
    d = b + c;
    c += a;
    Psyz_GteDataWrite(0, a);
    Psyz_GteDataWrite(1, 0);
    Psyz_GteDataWrite(2, b);
    Psyz_GteDataWrite(3, 0);
    Psyz_GteDataWrite(4, c);
    Psyz_GteDataWrite(5, 0);
    Psyz_GteCommand(0x0280030);
    trz = Psyz_GteCtrlRead(7); // the whole sprite is sorted by the matrix translation
    if (trz > 0) {
        ot += trz >> (16 - depth);
        setlen(prim, 9);
        addPrim(ot, prim);
        a = Psyz_GteDataRead(12);
        b = Psyz_GteDataRead(13);
        c = Psyz_GteDataRead(14);
        if (a == b) b += 1; // never thinner than one pixel
        if (a == c) c += 0x10000;
        *(u32*)(PACKET_AT(prim, 0x08)) = a;
        *(u32*)(PACKET_AT(prim, 0x10)) = b;
        *(u32*)(PACKET_AT(prim, 0x18)) = c;
        Psyz_GteDataWrite(0, d);
        Psyz_GteDataWrite(1, 0);
        Psyz_GteCommand(0x0180001);
        GteSwc2(14, PACKET_AT(prim, 0x20));
        uv = size >> 16;
        *(u16*)(PACKET_AT(prim, 0x0C)) = size;
        *(u16*)(PACKET_AT(prim, 0x14)) = size + (uv & 0xFF);
        *(u16*)(PACKET_AT(prim, 0x1C)) = size + (uv & 0xFF00);
        *(u16*)(PACKET_AT(prim, 0x24)) = size + uv;
        *(u32*)(PACKET_AT(prim, 0x04)) = desc->color;
        *(u16*)(PACKET_AT(prim, 0x16)) = desc->clutTpage;
        *(u16*)(PACKET_AT(prim, 0x0E)) = desc->clutTpage >> 16;
        prim += PACKET_SIZE(0x28);
    }
    return prim;
}
