#include <common.h>
#include <string.h>
#include <host/sdk.h>

// Reading TMD models, from the library of the game.

typedef struct {
    u32 vert, nvert;
    u32 norm, nnorm;
    u32 prim, nprim;
    s32 scale;
} TmdObj;

typedef struct {
    s32 id;
    s32 flags;
    s32 nobj;
    TmdObj obj[1];
} TMD;

static u32* v_ofs;
static u32* n_ofs;
static u32* t_prim;
static int n_prim;

static int get_tmd_addr(TMD* tmd, int obj_no, u32** t_prim, u32** v_ofs, u32** n_ofs);
static int unpack_packet(u32* prim, TMD_PRIM* tmdprim);

static int get_tmd_addr(TMD* tmd, int objid, u32** t_prim_out, u32** v_ofs_out, u32** n_ofs_out) {
    TmdObj* obj = tmd->obj;
    *v_ofs_out = (u32*)((unsigned char*)obj + obj[objid].vert);
    *n_ofs_out = (u32*)((unsigned char*)obj + obj[objid].norm);
    *t_prim_out = (u32*)((unsigned char*)obj + obj[objid].prim);
    return obj[objid].nprim;
}

static int unpack_packet(u32* prim, TMD_PRIM* p) {
    u_char* s = (u_char*)prim;
    memset(p, 0, 4);
    p->id = *prim;
    switch (p->id & 0xFDFFFFFF) {
    case 0x20000304:
        p->r0 = s[4];
        p->g0 = s[5];
        p->b0 = s[6];
        p->r1 = s[4];
        p->g1 = s[5];
        p->b1 = s[6];
        p->r2 = s[4];
        p->g2 = s[5];
        p->b2 = s[6];
        p->vert0 = *(u_short*)(s + 10);
        p->vert1 = *(u_short*)(s + 12);
        p->vert2 = *(u_short*)(s + 14);
        p->norm0 = *(u_short*)(s + 8);
        p->norm1 = *(u_short*)(s + 8);
        p->norm2 = *(u_short*)(s + 8);
        return 0x10;
    case 0x30000406:
        p->r0 = s[4];
        p->g0 = s[5];
        p->b0 = s[6];
        p->r1 = s[4];
        p->g1 = s[5];
        p->b1 = s[6];
        p->r2 = s[4];
        p->g2 = s[5];
        p->b2 = s[6];
        p->vert0 = *(u_short*)(s + 10);
        p->vert1 = *(u_short*)(s + 14);
        p->vert2 = *(u_short*)(s + 18);
        p->norm0 = *(u_short*)(s + 8);
        p->norm1 = *(u_short*)(s + 12);
        p->norm2 = *(u_short*)(s + 16);
        return 0x14;
    case 0x24000507:
        p->tpage = *(u_short*)(s + 10);
        p->clut = *(u_short*)(s + 6);
        p->u0 = s[4];
        p->v0 = s[5];
        p->u1 = s[8];
        p->v1 = s[9];
        p->u2 = s[12];
        p->v2 = s[13];
        p->vert0 = *(u_short*)(s + 18);
        p->vert1 = *(u_short*)(s + 20);
        p->vert2 = *(u_short*)(s + 22);
        p->norm0 = *(u_short*)(s + 16);
        p->norm1 = *(u_short*)(s + 16);
        p->norm2 = *(u_short*)(s + 16);
        return 0x18;
    case 0x34000609:
        p->tpage = *(u_short*)(s + 10);
        p->clut = *(u_short*)(s + 6);
        p->u0 = s[4];
        p->v0 = s[5];
        p->u1 = s[8];
        p->v1 = s[9];
        p->u2 = s[12];
        p->v2 = s[13];
        p->vert0 = *(u_short*)(s + 18);
        p->vert1 = *(u_short*)(s + 22);
        p->vert2 = *(u_short*)(s + 26);
        p->norm0 = *(u_short*)(s + 16);
        p->norm1 = *(u_short*)(s + 20);
        p->norm2 = *(u_short*)(s + 24);
        return 0x1c;
    case 0x21010304:
        p->r0 = s[4];
        p->g0 = s[5];
        p->b0 = s[6];
        p->r1 = s[4];
        p->g1 = s[5];
        p->b1 = s[6];
        p->r2 = s[4];
        p->g2 = s[5];
        p->b2 = s[6];
        p->vert0 = *(u_short*)(s + 8);
        p->vert1 = *(u_short*)(s + 10);
        p->vert2 = *(u_short*)(s + 12);
        return 0x10;
    case 0x31010506:
        p->r0 = s[4];
        p->g0 = s[5];
        p->b0 = s[6];
        p->r1 = s[8];
        p->g1 = s[9];
        p->b1 = s[10];
        p->r2 = s[12];
        p->g2 = s[13];
        p->b2 = s[14];
        p->vert0 = *(u_short*)(s + 16);
        p->vert1 = *(u_short*)(s + 18);
        p->vert2 = *(u_short*)(s + 20);
        return 0x18;
    case 0x25010607:
        p->tpage = *(u_short*)(s + 10);
        p->clut = *(u_short*)(s + 6);
        p->u0 = s[4];
        p->v0 = s[5];
        p->u1 = s[8];
        p->v1 = s[9];
        p->u2 = s[12];
        p->v2 = s[13];
        p->r0 = s[16];
        p->g0 = s[17];
        p->b0 = s[18];
        p->r1 = s[16];
        p->g1 = s[17];
        p->b1 = s[18];
        p->r2 = s[16];
        p->g2 = s[17];
        p->b2 = s[18];
        p->vert0 = *(u_short*)(s + 20);
        p->vert1 = *(u_short*)(s + 22);
        p->vert2 = *(u_short*)(s + 24);
        return 0x1c;
    case 0x35010809:
        p->tpage = *(u_short*)(s + 10);
        p->clut = *(u_short*)(s + 6);
        p->u0 = s[4];
        p->v0 = s[5];
        p->u1 = s[8];
        p->v1 = s[9];
        p->u2 = s[12];
        p->v2 = s[13];
        p->vert0 = *(u_short*)(s + 28);
        p->vert1 = *(u_short*)(s + 30);
        p->vert2 = *(u_short*)(s + 32);
        p->r0 = s[16];
        p->g0 = s[17];
        p->b0 = s[18];
        p->r1 = s[20];
        p->g1 = s[21];
        p->b1 = s[22];
        p->r2 = s[24];
        p->g2 = s[25];
        p->b2 = s[26];
        return 0x24;
    case 0x28000405:
        p->r0 = s[4];
        p->g0 = s[5];
        p->b0 = s[6];
        p->r1 = s[4];
        p->g1 = s[5];
        p->b1 = s[6];
        p->r2 = s[4];
        p->g2 = s[5];
        p->b2 = s[6];
        p->r3 = s[4];
        p->g3 = s[5];
        p->b3 = s[6];
        p->vert0 = *(u_short*)(s + 10);
        p->vert1 = *(u_short*)(s + 12);
        p->vert2 = *(u_short*)(s + 14);
        p->vert3 = *(u_short*)(s + 16);
        p->norm0 = *(u_short*)(s + 8);
        p->norm1 = *(u_short*)(s + 8);
        p->norm2 = *(u_short*)(s + 8);
        p->norm3 = *(u_short*)(s + 8);
        return 0x14;
    case 0x38000508:
        p->r0 = s[4];
        p->g0 = s[5];
        p->b0 = s[6];
        p->r1 = s[4];
        p->g1 = s[5];
        p->b1 = s[6];
        p->r2 = s[4];
        p->g2 = s[5];
        p->b2 = s[6];
        p->r3 = s[4];
        p->g3 = s[5];
        p->b3 = s[6];
        p->vert0 = *(u_short*)(s + 10);
        p->vert1 = *(u_short*)(s + 14);
        p->vert2 = *(u_short*)(s + 18);
        p->vert3 = *(u_short*)(s + 22);
        p->norm0 = *(u_short*)(s + 8);
        p->norm1 = *(u_short*)(s + 12);
        p->norm2 = *(u_short*)(s + 16);
        p->norm3 = *(u_short*)(s + 20);
        return 0x18;
    case 0x2C000709:
        p->tpage = *(u_short*)(s + 10);
        p->clut = *(u_short*)(s + 6);
        p->u0 = s[4];
        p->v0 = s[5];
        p->u1 = s[8];
        p->v1 = s[9];
        p->u2 = s[12];
        p->v2 = s[13];
        p->u3 = s[16];
        p->v3 = s[17];
        p->vert0 = *(u_short*)(s + 22);
        p->vert1 = *(u_short*)(s + 24);
        p->vert2 = *(u_short*)(s + 26);
        p->vert3 = *(u_short*)(s + 28);
        p->norm0 = *(u_short*)(s + 20);
        p->norm1 = *(u_short*)(s + 20);
        p->norm2 = *(u_short*)(s + 20);
        p->norm3 = *(u_short*)(s + 20);
        return 0x20;
    case 0x3C00080C:
        p->tpage = *(u_short*)(s + 10);
        p->clut = *(u_short*)(s + 6);
        p->u0 = s[4];
        p->v0 = s[5];
        p->u1 = s[8];
        p->v1 = s[9];
        p->u2 = s[12];
        p->v2 = s[13];
        p->u3 = s[16];
        p->v3 = s[17];
        p->vert0 = *(u_short*)(s + 22);
        p->vert1 = *(u_short*)(s + 26);
        p->vert2 = *(u_short*)(s + 30);
        p->vert3 = *(u_short*)(s + 34);
        p->norm0 = *(u_short*)(s + 20);
        p->norm1 = *(u_short*)(s + 24);
        p->norm2 = *(u_short*)(s + 28);
        p->norm3 = *(u_short*)(s + 32);
        return 0x24;
    case 0x29010305:
        p->r0 = s[4];
        p->g0 = s[5];
        p->b0 = s[6];
        p->r1 = s[4];
        p->g1 = s[5];
        p->b1 = s[6];
        p->r2 = s[4];
        p->g2 = s[5];
        p->b2 = s[6];
        p->r3 = s[4];
        p->g3 = s[5];
        p->b3 = s[6];
        p->vert0 = *(u_short*)(s + 8);
        p->vert1 = *(u_short*)(s + 10);
        p->vert2 = *(u_short*)(s + 12);
        p->vert3 = *(u_short*)(s + 14);
        return 0x10;
    case 0x39010608:
        p->r0 = s[4];
        p->g0 = s[5];
        p->b0 = s[6];
        p->r1 = s[8];
        p->g1 = s[9];
        p->b1 = s[10];
        p->r2 = s[12];
        p->g2 = s[13];
        p->b2 = s[14];
        p->r3 = s[16];
        p->g3 = s[17];
        p->b3 = s[18];
        p->vert0 = *(u_short*)(s + 20);
        p->vert1 = *(u_short*)(s + 22);
        p->vert2 = *(u_short*)(s + 24);
        p->vert3 = *(u_short*)(s + 26);
        return 0x1c;
    case 0x2D010709:
        p->tpage = *(u_short*)(s + 10);
        p->clut = *(u_short*)(s + 6);
        p->u0 = s[4];
        p->v0 = s[5];
        p->u1 = s[8];
        p->v1 = s[9];
        p->u2 = s[12];
        p->v2 = s[13];
        p->u3 = s[16];
        p->v3 = s[17];
        p->r0 = s[20];
        p->g0 = s[21];
        p->b0 = s[22];
        p->r1 = s[20];
        p->g1 = s[21];
        p->b1 = s[22];
        p->r2 = s[20];
        p->g2 = s[21];
        p->b2 = s[22];
        p->r3 = s[20];
        p->g3 = s[21];
        p->b3 = s[22];
        p->vert0 = *(u_short*)(s + 24);
        p->vert1 = *(u_short*)(s + 26);
        p->vert2 = *(u_short*)(s + 28);
        p->vert3 = *(u_short*)(s + 30);
        return 0x20;
    case 0x3D010A0C:
        p->tpage = *(u_short*)(s + 10);
        p->clut = *(u_short*)(s + 6);
        p->u0 = s[4];
        p->v0 = s[5];
        p->u1 = s[8];
        p->v1 = s[9];
        p->u2 = s[12];
        p->v2 = s[13];
        p->u3 = s[16];
        p->v3 = s[17];
        p->vert0 = *(u_short*)(s + 36);
        p->vert1 = *(u_short*)(s + 38);
        p->vert2 = *(u_short*)(s + 40);
        p->vert3 = *(u_short*)(s + 42);
        p->r0 = s[20];
        p->g0 = s[21];
        p->b0 = s[22];
        p->r1 = s[24];
        p->g1 = s[25];
        p->b1 = s[26];
        p->r2 = s[28];
        p->g2 = s[29];
        p->b2 = s[30];
        p->r3 = s[32];
        p->g3 = s[33];
        p->b3 = s[34];
        return 0x2c;
    default:
        printf("unsupported type (%08x)\n", p->id & 0xFDFFFFFF);
        return -1;
    }
}
