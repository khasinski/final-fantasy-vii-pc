#include "battle/battle_private.h"
#include <host/enhancements.h>
#include <host/gte.h>

// Negates the first column of the GTE rotation matrix (R11, R21, R31).
static void BattleModelFlipR11R21R31(void) {
    u32 packed;

    packed = Psyz_GteCtrlRead(0);
    if (packed & 0xFFFF) {
        packed ^= 0xFFFF;
        packed += 1;
        Psyz_GteCtrlWrite(0, packed);
    }
    packed = Psyz_GteCtrlRead(1);
    packed ^= 0xFFFF0000;
    packed += 0x10000;
    Psyz_GteCtrlWrite(1, packed);
    packed = Psyz_GteCtrlRead(3);
    if (packed & 0xFFFF) {
        packed ^= 0xFFFF;
        packed += 1;
        Psyz_GteCtrlWrite(3, packed);
    }
}

// Negates column 2 of the GTE rotation matrix (R12, R22, R32); the halves are
// packed two to a control register.
static void BattleModelFlipR12R22R32(void) {
    u32 v;

    v = Psyz_GteCtrlRead(0);
    v ^= 0xFFFF0000;
    v += 0x10000;
    Psyz_GteCtrlWrite(0, v);
    v = Psyz_GteCtrlRead(2);
    if (v & 0xFFFF) {
        v ^= 0xFFFF;
        v += 1;
        Psyz_GteCtrlWrite(2, v);
    }
    v = Psyz_GteCtrlRead(3);
    v ^= 0xFFFF0000;
    v += 0x10000;
    Psyz_GteCtrlWrite(3, v);
}

// Negates column 3 of the GTE rotation matrix (R13, R23, R33); the halves are
// packed two to a control register.
static void BattleModelFlipR13R23R33(void) {
    u32 v;

    v = Psyz_GteCtrlRead(1);
    if (v & 0xFFFF) {
        v ^= 0xFFFF;
        v += 1;
        Psyz_GteCtrlWrite(1, v);
    }
    v = Psyz_GteCtrlRead(2);
    v ^= 0xFFFF0000;
    v += 0x10000;
    Psyz_GteCtrlWrite(2, v);
    v = Psyz_GteCtrlRead(4);
    if (v & 0xFFFF) {
        v ^= 0xFFFF;
        v += 1;
        Psyz_GteCtrlWrite(4, v);
    }
}

// Draws a model: textured then shaded triangles and quads, with mirroring (flags 1/2/4),
// screen clipping and depth cueing.

// The clip helpers of the original (reached with jal, they leave through `jr $at` into
// the loop tail when the face is off screen): true when every x or every y is past the
// same screen edge (320 x 166).
static inline s32 ModelClipTri(s32 a, s32 b, s32 c) {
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

static inline s32 ModelClipQuad(s32 a, s32 b, s32 c, s32 d) {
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
static inline void ModelLink(OT_TYPE* ot, s32 shift, u8* prim, u32 words) {
    ot += (s32)Psyz_GteDataRead(7) >> shift;
    setlen(prim, words);
    addPrim(ot, prim);
}

static inline void ModelLoad3(u8* vtx, s16* face) {
    u8* p;

    p = vtx + face[0];
    GteLwc2(0, p);
    GteLwc2(1, p + 4);
    p = vtx + face[1];
    GteLwc2(2, p);
    GteLwc2(3, p + 4);
    p = vtx + face[2];
    GteLwc2(4, p);
    GteLwc2(5, p + 4);
}

static inline void ModelLoad1(u8* vtx, s32 ofs) {
    u8* p;

    p = vtx + ofs;
    GteLwc2(0, p);
    GteLwc2(1, p + 4);
}


// Texture page and colour of a flat face. attr is its last (triangle: fourth) halfword:
// grey level in the low byte, page/blend bits in the high one.
static inline void ModelShade(u8* prim, s32 flags, u32 color, u32 tpage, s32 attr, u32 code) {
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

void* BattleModelAddPrims(ModelRenderDesc* desc, OT_TYPE* ot, s32 depth, u8* prim) {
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
    s32 mirror;
    s32 seen;
    s32 drawn;
    u32 fog;
    u32 rgb;

    seen = g_BattleTrianglesTested;
    drawn = g_BattleTrianglesDrawn;
    flags = desc->flags;
    uvAdd = desc->uvOffset;
    color = (u16)desc->color;
    tpage = (u16)desc->tpage;
    clutAdd = (u32)(u16)desc->clut << 16;
    if (!(flags & 0x80)) color |= (color << 8) | (color << 16);
    if (flags & 8) color |= 0x02000000; // semi-transparent
    depth = 14 - depth;
    vtx = (u8*)(desc->model + 1);
    face = vtx + *desc->model;
    mirror = 0;
    if (flags & 1) {
        BattleModelFlipR11R21R31();
        mirror = ~mirror;
    }
    if (flags & 2) {
        BattleModelFlipR12R22R32();
        mirror = ~mirror;
    }
    if (flags & 4) {
        BattleModelFlipR13R23R33();
        mirror = ~mirror;
    }
    if (!(flags & 0x40)) tpage += ((s16*)face)[1] & 0x19F;

    // textured triangles (POLY_FT3)
    n = ((s16*)face)[0];
    face += 4;
    seen += n;
    if (n != 0) {
        n--;
        do {
            ModelLoad3(vtx, (s16*)face);
            face += 0x10;
            Psyz_GteCommand(0x0280030);
            gte = Psyz_GteCtrlRead(31);
            Psyz_GteCommand(0x1400006);
            if (gte & 0x60000) continue; // depth saturated or division overflow
            if (!(flags & 0x20)) {
                gte = Psyz_GteDataRead(24);
                if (gte == 0 || (gte ^ mirror) < 0) continue;
            }
            a = Psyz_GteDataRead(12);
            b = Psyz_GteDataRead(13);
            c = Psyz_GteDataRead(14);
            if (ModelClipTri(a, b, c)) continue;
            *(u32*)(PACKET_AT(prim, 0x08)) = a;
            *(u32*)(PACKET_AT(prim, 0x10)) = b;
            *(u32*)(PACKET_AT(prim, 0x18)) = c;
            Psyz_GteCommand(0x158002D);
            ModelLink(ot, depth, prim, 7);
            uv = *(u32*)(face - 0x8) + clutAdd + uvAdd;
            *(u32*)(PACKET_AT(prim, 0x0C)) = uv;
            *(u16*)(PACKET_AT(prim, 0x14)) = *(s16*)(face - 0x4) + uvAdd;
            *(u16*)(PACKET_AT(prim, 0x1C)) = *(s16*)(face - 0x2) + uvAdd;
            ModelShade(prim, flags, color, tpage, *(s16*)(face - 0xA), 0x24000000);
            prim += PACKET_SIZE(0x20);
            drawn += 1;
        } while (n-- != 0);
    }

    // textured quads (POLY_FT4)
    n = *(s32*)face;
    face += 4;
    seen += n * 2;
    if (n != 0) {
        n--;
        do {
            ModelLoad3(vtx, (s16*)face);
            face += 0x14;
            Psyz_GteCommand(0x0280030);
            gte = Psyz_GteCtrlRead(31);
            Psyz_GteCommand(0x1400006);
            if (gte & 0x60000) continue; // depth saturated or division overflow
            if (!(flags & 0x20)) {
                gte = Psyz_GteDataRead(24);
                if (gte != 0 && (gte ^ mirror) < 0) continue;
            }
            a = Psyz_GteDataRead(12);
            b = Psyz_GteDataRead(13);
            c = Psyz_GteDataRead(14);
            ModelLoad1(vtx, *(s16*)(face - 0xE));
            Psyz_GteCommand(0x0180001);
            d = Psyz_GteDataRead(14);
            if (ModelClipQuad(a, b, c, d)) continue;
            *(u32*)(PACKET_AT(prim, 0x08)) = a;
            *(u32*)(PACKET_AT(prim, 0x10)) = b;
            *(u32*)(PACKET_AT(prim, 0x18)) = c;
            *(u32*)(PACKET_AT(prim, 0x20)) = d;
            Psyz_GteCommand(0x168002E);
            ModelLink(ot, depth, prim, 9);
            uv = *(u32*)(face - 0xC) + clutAdd + uvAdd;
            *(u32*)(PACKET_AT(prim, 0x0C)) = uv;
            *(u16*)(PACKET_AT(prim, 0x14)) = *(s16*)(face - 0x8) + uvAdd;
            *(u16*)(PACKET_AT(prim, 0x1C)) = *(s16*)(face - 0x6) + uvAdd;
            *(u16*)(PACKET_AT(prim, 0x24)) = *(s16*)(face - 0x4) + uvAdd;
            ModelShade(prim, flags, color, tpage, *(s16*)(face - 0x2), 0x2C000000);
            prim += PACKET_SIZE(0x28);
            drawn += 2;
        } while (n-- != 0);
    }

    // shaded triangles (POLY_G3)
    n = ((s16*)face)[0];
    face += 4;
    seen += n;
    if (n != 0) {
        n--;
        do {
            ModelLoad3(vtx, (s16*)face);
            face += 0x14;
            Psyz_GteCommand(0x0280030);
            gte = Psyz_GteCtrlRead(31);
            Psyz_GteCommand(0x1400006);
            if (gte & 0x60000) continue; // depth saturated or division overflow
            if (!(flags & 0x20)) {
                gte = Psyz_GteDataRead(24);
                if (gte == 0 || (gte ^ mirror) < 0) continue;
            }
            a = Psyz_GteDataRead(12);
            b = Psyz_GteDataRead(13);
            c = Psyz_GteDataRead(14);
            if (ModelClipTri(a, b, c)) continue;
            *(u32*)(PACKET_AT(prim, 0x08)) = a;
            *(u32*)(PACKET_AT(prim, 0x10)) = b;
            *(u32*)(PACKET_AT(prim, 0x18)) = c;
            Psyz_GteCommand(0x158002D);
            ModelLink(ot, depth, prim, 6);
            fog = color & 0xFFFF;
            if (fog != 0) {
                rgb = *(u32*)(face - 0xC);
                GteLwc2(21, face - 0x8);
                GteLwc2(20, face - 0x4);
                Psyz_GteDataWrite(22, rgb);
                Psyz_GteDataWrite(6, rgb);
                Psyz_GteDataWrite(8, fog);
                Psyz_GteCommand(0x0F8002A);
                rgb = Psyz_GteDataRead(22);
                GteSwc2(20, PACKET_AT(prim, 0x14));
                GteSwc2(21, PACKET_AT(prim, 0x0C));
                *(u32*)(PACKET_AT(prim, 0x04)) = rgb | ((color >> 16) << 16);
            } else {
                *(u32*)(PACKET_AT(prim, 0x04)) = *(u32*)(face - 0xC) | color;
                *(u32*)(PACKET_AT(prim, 0x0C)) = *(u32*)(face - 0x8);
                *(u32*)(PACKET_AT(prim, 0x14)) = *(u32*)(face - 0x4);
            }
            prim += PACKET_SIZE(0x1C);
            drawn += 1;
        } while (n-- != 0);
    }

    // shaded quads (POLY_G4)
    n = *(s32*)face;
    face += 4;
    seen += n * 2;
    if (n != 0) {
        n--;
        do {
            ModelLoad3(vtx, (s16*)face);
            face += 0x18;
            Psyz_GteCommand(0x0280030);
            gte = Psyz_GteCtrlRead(31);
            Psyz_GteCommand(0x1400006);
            if (gte & 0x60000) continue; // depth saturated or division overflow
            if (!(flags & 0x20)) {
                gte = Psyz_GteDataRead(24);
                if (gte != 0 && (gte ^ mirror) < 0) continue;
            }
            a = Psyz_GteDataRead(12);
            b = Psyz_GteDataRead(13);
            c = Psyz_GteDataRead(14);
            ModelLoad1(vtx, *(s16*)(face - 0x12));
            Psyz_GteCommand(0x0180001);
            d = Psyz_GteDataRead(14);
            if (ModelClipQuad(a, b, c, d)) continue;
            *(u32*)(PACKET_AT(prim, 0x08)) = a;
            *(u32*)(PACKET_AT(prim, 0x10)) = b;
            *(u32*)(PACKET_AT(prim, 0x18)) = c;
            *(u32*)(PACKET_AT(prim, 0x20)) = d;
            Psyz_GteCommand(0x168002E);
            ModelLink(ot, depth, prim, 8);
            fog = color & 0xFFFF;
            if (fog != 0) {
                rgb = *(u32*)(face - 0x10);
                GteLwc2(21, face - 0xC);
                GteLwc2(20, face - 0x8);
                Psyz_GteDataWrite(22, rgb);
                Psyz_GteDataWrite(6, rgb);
                Psyz_GteDataWrite(8, fog);
                Psyz_GteCommand(0x0F8002A);
                rgb = Psyz_GteDataRead(22);
                GteSwc2(20, PACKET_AT(prim, 0x14));
                GteSwc2(21, PACKET_AT(prim, 0x0C));
                *(u32*)(PACKET_AT(prim, 0x04)) = rgb | ((color >> 16) << 16);
                GteLwc2(6, face - 0x4);
                Psyz_GteDataWrite(8, fog);
                Psyz_GteCommand(0x0780010);
                GteSwc2(22, PACKET_AT(prim, 0x1C));
            } else {
                *(u32*)(PACKET_AT(prim, 0x04)) = *(u32*)(face - 0x10) | color;
                *(u32*)(PACKET_AT(prim, 0x0C)) = *(u32*)(face - 0xC);
                *(u32*)(PACKET_AT(prim, 0x14)) = *(u32*)(face - 0x8);
                *(u32*)(PACKET_AT(prim, 0x1C)) = *(u32*)(face - 0x4);
            }
            prim += PACKET_SIZE(0x24);
            drawn += 2;
        } while (n-- != 0);
    }

    g_BattleTrianglesTested = seen;
    g_BattleTrianglesDrawn = drawn;
    return prim;
}

// The mesh begins with the byte length of the vertices. The texture page
// follows the triangle count. Store the low halfword and return the full sum.
s32 BattleModelAddTexturePage(BattleModelMesh* model, s32 page) {
    u8* vertices = model->vertices;
    BattleModelPrimHeader* header = (BattleModelPrimHeader*)(vertices + model->vertexBytes);
    s32 result = page + header->tpage;

    header->tpage = result;
    return result;
}

// The original pushes the last effect out of the instruction cache here.
void BattleFlushInstructionCache(void) {}
