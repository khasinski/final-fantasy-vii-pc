//! PSYQ=3.3
#include "condor.h"

static inline void CondorInitChoiceBox(CondorBuffer* buf, s16 bufIdx) {
    u16 tp;
    CondorChoiceBox* box = &buf->choiceBox;
    POLY_F4* boxPoly = &box->poly[bufIdx];

    SetPolyF4(boxPoly);
    SetShadeTex(boxPoly, 0);
    SetSemiTrans(boxPoly, 1);
    boxPoly->r0 = 0x40;
    boxPoly->g0 = 0x40;
    boxPoly->b0 = 0x40;

    buf->choiceBox.verts[0].vx = -32;
    buf->choiceBox.verts[0].vy = -8;
    buf->choiceBox.verts[1].vx = 32;
    buf->choiceBox.verts[1].vy = -8;
    buf->choiceBox.verts[2].vx = -32;
    buf->choiceBox.verts[2].vy = 8;
    buf->choiceBox.verts[3].vx = 32;
    buf->choiceBox.verts[3].vy = 8;
    buf->choiceBox.verts[0].vz = g_CondorScreenDist;
    buf->choiceBox.verts[1].vz = g_CondorScreenDist;
    buf->choiceBox.verts[2].vz = g_CondorScreenDist;
    buf->choiceBox.verts[3].vz = g_CondorScreenDist;

    tp = GetTPage(0, 2, CONDOR_FX_VRAM_X + 0x10, 0x10);
    SetDrawMode(&box->drMode, 0, 0, tp, 0);
}

// The texture pages of the map from the top, in pairs of the left and the right one.
static inline void CondorInitMapModes(CondorBuffer* buf) {
    u16 tp;

    tp = GetTPage(1, 0, CONDOR_MAP_VRAM_X, 0);
    SetDrawMode(&buf->drModes[0], 0, 0, tp, 0);
    tp = GetTPage(1, 0, CONDOR_MAP_VRAM_X + 0x80, 0);
    SetDrawMode(&buf->drModes[1], 0, 0, tp, 0);
    tp = GetTPage(1, 0, CONDOR_MAP_VRAM_X, 0x100);
    SetDrawMode(&buf->drModes[2], 0, 0, tp, 0);
    tp = GetTPage(1, 0, CONDOR_MAP_VRAM_X + 0x80, 0x100);
    SetDrawMode(&buf->drModes[3], 0, 0, tp, 0);
    tp = GetTPage(1, 0, CONDOR_MAP_VRAM_X + 0x100, 0);
    SetDrawMode(&buf->drModes[4], 0, 0, tp, 0);
    tp = GetTPage(1, 0, CONDOR_MAP_VRAM_X + 0x180, 0);
    SetDrawMode(&buf->drModes[5], 0, 0, tp, 0);
    tp = GetTPage(1, 0, CONDOR_MAP_VRAM_X + 0x100, 0x100);
    SetDrawMode(&buf->drModes[6], 0, 0, tp, 0);
    tp = GetTPage(1, 0, CONDOR_MAP_VRAM_X + 0x180, 0x100);
    SetDrawMode(&buf->drModes[7], 0, 0, tp, 0);
}

// Sets up everything in a buffer that keeps its form from frame to frame, and the camera.
void CondorInitBufPrims(CondorBuffer* buf, u16 tpage, u16 clut, s16 bufIdx) {
    SPRT_16* sp;
    s32 i;
    s32 j;

    g_CondorCamX = 0x60;
    g_CondorCamY = 0;
    g_CondorMapLight = 0;

    CondorInitMapModes(buf);

    sp = buf->tiles;
    for (i = 0; i < CONDOR_TILE_ROWS; i++) {
        for (j = 0; j < CONDOR_TILES_IN_ROW; j++) {
            SetSprt16(sp);
            SetSemiTrans(sp, 0);
            sp->clut = GetClut(0, CONDOR_MAP_CLUT_Y);
            sp->u0 = 0;
            sp->v0 = 0;
            sp->r0 = 0;
            sp->g0 = 0;
            sp->b0 = 0;
            sp++;
        }
    }

    {
        CondorUnit* unit = g_CondorUnits;
        for (i = 0; i < CONDOR_UNITS; i++) {
            CondorUnitTri* tri = g_CondorUnitMeshes[i].tris;
            for (j = 0; j < CONDOR_MESH_TRIS; j++, tri++) {
                POLY_G3* p = &tri->polys[bufIdx];
                SetPolyG3(p);
                SetSemiTrans(p, 0);
            }
            unit->flags = 0;
            unit++;
        }
    }

    for (i = 0; i < CONDOR_FX_MESHES; i++) {
        CondorFxTri* tri = g_CondorFxMeshes[i].tris;
        for (j = 0; j < CONDOR_MESH_TRIS; j++, tri++) {
            POLY_GT3* p = &tri->polys[bufIdx];
            SetPolyGT3(p);
            SetSemiTrans(p, 1);
            p->u2 = 0x20;
            p->u1 = 0x20;
            p->u0 = 0x20;
            p->v2 = 0x10;
            p->v1 = 0x10;
            p->v0 = 0x10;
            p->tpage = GetTPage(0, 1, CONDOR_FX_VRAM_X, 0);
            p->clut = GetClut(CONDOR_FX_VRAM_X, CONDOR_UI_CLUT_Y + 1);
        }
    }

    sp = buf->sprites;
    for (j = 0; j < CONDOR_PANEL_TILES; j++) {
        SetSprt16(sp);
        SetShadeTex(sp, 1);
        sp->r0 = 0xFF;
        sp->g0 = 0xFF;
        sp->b0 = 0xFF;
        sp++;
    }

    {
        POLY_FT4* p = buf->explosionPolys;
        CondorExplosion* exp = g_CondorExplosions;
        for (j = 0; j < CONDOR_EXPLOSIONS; j++, exp++) {
            exp->step = CONDOR_NO_EXPLOSION;
            exp->timer = 0;
            SetPolyFT4(p);
            SetShadeTex(p, 0);
            SetSemiTrans(p, 0);
            p->r0 = 0x80;
            p->g0 = 0x80;
            p->b0 = 0x80;
            p->tpage = GetTPage(0, 0, CONDOR_FX_VRAM_X, 0);
            p->clut = GetClut(CONDOR_FX_VRAM_X, CONDOR_UI_CLUT_Y + 1);
            p->u0 = 0;
            p->v0 = 0;
            p->u1 = 0x3F;
            p->v1 = 0;
            p->u2 = 0;
            p->v2 = 0x20;
            p->u3 = 0x3F;
            p->v3 = 0x20;
            p++;
        }

        p = &buf->ringPoly;
        SetPolyFT4(p);
        SetShadeTex(p, 0);
        SetSemiTrans(p, 1);
        buf->ringPoly.r0 = 0x80;
        buf->ringPoly.g0 = 0x80;
        buf->ringPoly.b0 = 0x80;
        buf->ringPoly.tpage = GetTPage(0, 0, CONDOR_FRAMES_VRAM_X, 0);
        buf->ringPoly.clut = GetClut(CONDOR_FRAMES_VRAM_X, CONDOR_UI_CLUT_Y + 2);
        buf->ringPoly.u0 = 0;
        buf->ringPoly.v0 = 0x30;
        buf->ringPoly.u1 = 0x5F;
        buf->ringPoly.v1 = 0x30;
        buf->ringPoly.u2 = 0;
        buf->ringPoly.v2 = 0x70;
        buf->ringPoly.u3 = 0x5F;
        buf->ringPoly.v3 = 0x70;
    }

    CondorInitChoiceBox(buf, bufIdx);

    for (i = CONDOR_POPUPS - 1; i >= 0; i--) {
        g_CondorPopups[i].timer = 0;
    }

    SetLineF2(&buf->deployLine);
    SetShadeTex(&buf->deployLine, 0);
    SetSemiTrans(&buf->deployLine, 1);
    buf->deployLine.r0 = 0;
    buf->deployLine.g0 = 0;
    buf->deployLine.b0 = 0;
    buf->deployLine.x0 = 0;
    buf->deployLine.x1 = CONDOR_MAP_WIDTH;
    buf->deployLine.y1 = 0x200;
    buf->deployLine.y0 = 0x200;

    for (j = 0; j < 4; j++) {
        SetPolyF3(&buf->debugPolys[j]);
        SetShadeTex(&buf->debugPolys[j], 0);
        SetSemiTrans(&buf->debugPolys[j], 1);
        switch (j) {
        case 0:
            buf->debugPolys[0].r0 = 0xC0;
            buf->debugPolys[0].g0 = 0xC0;
            buf->debugPolys[0].b0 = 0xC0;
            break;
        case 1:
            buf->debugPolys[1].r0 = 0x60;
            buf->debugPolys[1].g0 = 0x10;
            buf->debugPolys[1].b0 = 0x10;
            break;
        case 2:
            buf->debugPolys[2].r0 = 0x10;
            buf->debugPolys[2].g0 = 0x60;
            buf->debugPolys[2].b0 = 0x10;
            break;
        case 3:
            buf->debugPolys[3].r0 = 0x10;
            buf->debugPolys[3].g0 = 0x60;
            buf->debugPolys[3].b0 = 0x60;
            break;
        }
    }
}
