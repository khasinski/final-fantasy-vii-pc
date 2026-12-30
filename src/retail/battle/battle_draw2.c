#include "battle/battle_private.h"
#include <host/enhancements.h>
#include <host/gte.h>

// Draws an animated model: like BattleModelAddPrims without the shaded faces and the mirroring,
// but every face is moved by its own offset ((u32*)desc->faceOffsets).

// The clip helpers of the original (reached with jal, they leave through `jr $at` into
// the loop tail when the face is off screen): true when every x or every y is past the
// same screen edge (320 x 166).
static inline s32 MovedClipTri(s32 a, s32 b, s32 c) {
    s32 minX = HostWidescreen() ? -120 : 0;
    s32 maxX = HostWidescreen() ? 440 : 320;
    s16 ax = (s16)a, bx = (s16)b, cx = (s16)c;

    if (ax < minX) {
        if (bx < minX && cx < minX) return 1;
    } else if (ax >= maxX && bx >= maxX && cx >= maxX) {
        return 1;
    }
    if (a < 0) {
        if (b < 0 && c < 0) return 1;
    } else if (a >= (166 << 16) && b >= (166 << 16) && c >= (166 << 16)) {
        return 1;
    }
    return 0;
}

static inline s32 MovedClipQuad(s32 a, s32 b, s32 c, s32 d) {
    s32 minX = HostWidescreen() ? -120 : 0;
    s32 maxX = HostWidescreen() ? 440 : 320;
    s16 ax = (s16)a, bx = (s16)b, cx = (s16)c, dx = (s16)d;

    if (ax < minX) {
        if (bx < minX && cx < minX && dx < minX) return 1;
    } else if (ax >= maxX && bx >= maxX && cx >= maxX && dx >= maxX) {
        return 1;
    }
    if (a < 0) {
        if (b < 0 && c < 0 && d < 0) return 1;
    } else if (a >= (166 << 16) && b >= (166 << 16) && c >= (166 << 16) && d >= (166 << 16)) {
        return 1;
    }
    return 0;
}

// Puts a primitive of `words` words at the head of its ordering table entry.
static inline void MovedLink(OT_TYPE* ot, s32 shift, u8* prim, u32 words) {
    ot += (s32)Psyz_GteDataRead(7) >> shift;
    setlen(prim, words);
    addPrim(ot, prim);
}

// Every face has its own offset, added to its vertices as two packed words.
static inline void MovedLoad3(u8* vtx, s16* face, u32 xy, u32 z) {
    u32* p;

    p = (u32*)(vtx + face[0]);
    Psyz_GteDataWrite(0, p[0] + xy);
    Psyz_GteDataWrite(1, p[1] + z);
    p = (u32*)(vtx + face[1]);
    Psyz_GteDataWrite(2, p[0] + xy);
    Psyz_GteDataWrite(3, p[1] + z);
    p = (u32*)(vtx + face[2]);
    Psyz_GteDataWrite(4, p[0] + xy);
    Psyz_GteDataWrite(5, p[1] + z);
}

static inline void MovedLoad1(u8* vtx, s32 ofs, u32 xy, u32 z) {
    u32* p;

    p = (u32*)(vtx + ofs);
    Psyz_GteDataWrite(0, p[0] + xy);
    Psyz_GteDataWrite(1, p[1] + z);
}


// Texture page and colour of a flat face. attr is its last (triangle: fourth) halfword:
// grey level in the low byte, page/blend bits in the high one.
static inline void MovedShade(u8* prim, s32 flags, u32 color, u32 tpage, s32 attr, u32 code) {
    u32 c;
    u32 grey;
    u32 fog;
    u32 blend;

    blend = 0;
    if (flags & 0x40) {
        *(u16*)(PACKET_AT(prim, 0x16)) = (((u32)attr >> 8) & 0x19F) + tpage;
    } else {
        *(u16*)(PACKET_AT(prim, 0x16)) = tpage;
        if (flags & 0x100) blend = (attr & 0xFF00) << 16;
    }
    if (flags & 0x80) {
        grey = attr & 0xFF;
        c = (color & 0xFF000000) | code | grey | (grey << 8) | (grey << 16);
        fog = color & 0xFFFF;
        if (!(flags & 0x10) && fog != 0) {
            Psyz_GteDataWrite(8, fog);
            Psyz_GteDataWrite(6, c);
            Psyz_GteCommand(0x0780010);
            c = Psyz_GteDataRead(22);
            // The original also ORs the high half of color in (the quads' copy reads the
            // wrong register, s1); the bits are already in the code byte dpcs passes on.
        }
    } else {
        c = code | color;
    }
    *(u32*)(PACKET_AT(prim, 0x04)) = c | blend;
}

void* BattleModelAddPrimsMoved(MovedModelRenderDesc* desc, OT_TYPE* ot, s32 depth, u8* prim) {
    s32 a, b, c, d;
    s32 n;
    s32 gte;
    u8* vtx;
    u8* face;
    s32 flags;
    u32 color;
    u32 uvAdd;
    u32 clutAdd;
    u32 tpage;
    u32 uv;
    u32 t;
    u32* offsets;
    u32 xy;
    u32 z;

    flags = desc->base.flags;
    uvAdd = desc->base.uvOffset;
    color = (u16)desc->base.color;
    tpage = (u16)desc->base.tpage;
    clutAdd = (u32)(u16)desc->base.clut << 16;
    offsets = (u32*)desc->faceOffsets;
    if (!(flags & 0x80)) color |= (color << 8) | (color << 16);
    if (flags & 8) color |= 0x02000000; // semi-transparent
    depth = 14 - depth;
    vtx = (u8*)(desc->base.model + 1);
    face = vtx + *desc->base.model;
    if (!(flags & 0x40)) tpage += ((s16*)face)[1] & 0x19F;

    // textured triangles (POLY_FT3)
    n = ((s16*)face)[0];
    face += 4;
    if (n != 0) {
        n--;
        do {
            xy = offsets[0];
            z = offsets[1];
            offsets += 2;
            MovedLoad3(vtx, (s16*)face, xy, z);
            face += 0x10;
            Psyz_GteCommand(0x0280030);
            gte = Psyz_GteCtrlRead(31);
            Psyz_GteCommand(0x1400006);
            if (gte & 0x60000) continue; // depth saturated or division overflow
            if (!(flags & 0x20)) {
                gte = Psyz_GteDataRead(24);
                if (gte <= 0) continue;
            }
            a = Psyz_GteDataRead(12);
            b = Psyz_GteDataRead(13);
            c = Psyz_GteDataRead(14);
            if (MovedClipTri(a, b, c)) continue;
            *(u32*)(PACKET_AT(prim, 0x08)) = a;
            *(u32*)(PACKET_AT(prim, 0x10)) = b;
            *(u32*)(PACKET_AT(prim, 0x18)) = c;
            Psyz_GteCommand(0x158002D);
            MovedLink(ot, depth, prim, 7);
            uv = *(u32*)(face - 0x8) + clutAdd + uvAdd;
            t = (flags & 0x200) ? 0xFF00 : 0; // turned upside down
            *(u32*)(PACKET_AT(prim, 0x0C)) = uv ^ t;
            *(u16*)(PACKET_AT(prim, 0x14)) = (*(s16*)(face - 0x4) + uvAdd) ^ t;
            *(u16*)(PACKET_AT(prim, 0x1C)) = (*(s16*)(face - 0x2) + uvAdd) ^ t;
            MovedShade(prim, flags, color, tpage, *(s16*)(face - 0xA), 0x24000000);
            prim += PACKET_SIZE(0x20);
        } while (n-- != 0);
    }

    // textured quads (POLY_FT4)
    n = *(s32*)face;
    face += 4;
    if (n != 0) {
        n--;
        do {
            xy = offsets[0];
            z = offsets[1];
            offsets += 2;
            MovedLoad3(vtx, (s16*)face, xy, z);
            face += 0x14;
            Psyz_GteCommand(0x0280030);
            gte = Psyz_GteCtrlRead(31);
            Psyz_GteCommand(0x1400006);
            if (gte & 0x60000) continue; // depth saturated or division overflow
            if (!(flags & 0x20)) {
                gte = Psyz_GteDataRead(24);
                if (gte < 0) continue;
            }
            a = Psyz_GteDataRead(12);
            b = Psyz_GteDataRead(13);
            c = Psyz_GteDataRead(14);
            MovedLoad1(vtx, *(s16*)(face - 0xE), xy, z);
            Psyz_GteCommand(0x0180001);
            d = Psyz_GteDataRead(14);
            if (MovedClipQuad(a, b, c, d)) continue;
            *(u32*)(PACKET_AT(prim, 0x08)) = a;
            *(u32*)(PACKET_AT(prim, 0x10)) = b;
            *(u32*)(PACKET_AT(prim, 0x18)) = c;
            *(u32*)(PACKET_AT(prim, 0x20)) = d;
            Psyz_GteCommand(0x168002E);
            MovedLink(ot, depth, prim, 9);
            uv = *(u32*)(face - 0xC) + clutAdd + uvAdd;
            t = (flags & 0x200) ? 0xFF00 : 0; // turned upside down
            *(u32*)(PACKET_AT(prim, 0x0C)) = uv ^ t;
            *(u16*)(PACKET_AT(prim, 0x14)) = (*(s16*)(face - 0x8) + uvAdd) ^ t;
            *(u16*)(PACKET_AT(prim, 0x1C)) = (*(s16*)(face - 0x6) + uvAdd) ^ t;
            *(u16*)(PACKET_AT(prim, 0x24)) = (*(s16*)(face - 0x4) + uvAdd) ^ t;
            MovedShade(prim, flags, color, tpage, *(s16*)(face - 0x2), 0x2C000000);
            prim += PACKET_SIZE(0x28);
        } while (n-- != 0);
    }
    return prim;
}
