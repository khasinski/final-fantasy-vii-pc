//! PSYQ=3.3

#include "highway_private.h"
#include <savevars.h>
#include "../mini_files.h"
#include <gtemac.h>

VECTOR g_HighwayCameraPos = {0, 0, 0, 0};
VECTOR g_HighwayCameraEye = {0, 0, 0, 0};
VECTOR g_HighwayCameraTarget = {0, 0, 0, 0};
VECTOR g_HighwayCameraTargetOffset = {0, 0, 0, 0};
VECTOR g_HighwayCameraEyeOffset = {0, 0, 0, 0};
s32 g_HighwayLeftWallOtBias = 0;
s32 g_HighwayRightWallOtBias = 0;
SVECTOR g_HighwayCameraBaseRotation = {0, 0, 0, 0};
VECTOR g_HighwayCameraBaseOffset = {0, 0, 0, 0};

Yamada g_HighwayAssetFiles[3] = {
    MINI_DISC_FILE(H_TEX_BIN),
    MINI_DISC_FILE(H_KAWAI_BIN),
    MINI_DISC_FILE(H_XBIN_BIN),
};

// Places inside H_XBIN.BIN (loaded at HIGHWAY_FILE_ADDR) and H_KAWAI.BIN (loaded at HIGHWAY_KAWAI_ADDR).
#define H_XBIN_ADDR(type, offset) ((type*)(HIGHWAY_FILE_ADDR + (offset)))
#define H_KAWAI_ADDR(type, offset) ((type*)(HIGHWAY_KAWAI_ADDR + (offset)))

uintptr_t g_HighwayMusicAddr = (uintptr_t)HIGHWAY_FILE_ADDR;
RideModelInfo* g_HighwayModelInfoAddr = H_XBIN_ADDR(RideModelInfo, 0x200C);
RideTriangle* g_HighwayTrianglesAddr = H_XBIN_ADDR(RideTriangle, 0x3104);
RideTexturedTriangle* g_HighwayTexturedTrisAddr = H_XBIN_ADDR(RideTexturedTriangle, 0x6D1CC);
HighwayCourse g_HighwayCourses[NUM_HIGHWAY_COURSES] = {
    {
        H_XBIN_ADDR(u8, 0x7023C),
        {
            H_XBIN_ADDR(HighwayPropScript, 0x71160),
            H_XBIN_ADDR(HighwayPropScript, 0x717A8),
            H_XBIN_ADDR(HighwayPropScript, 0x71C94),
            H_XBIN_ADDR(HighwayPropScript, 0x720D8),
            H_XBIN_ADDR(HighwayPropScript, 0x72468),
            H_XBIN_ADDR(HighwayPropScript, 0x727BC),
            H_XBIN_ADDR(HighwayPropScript, 0x729A8),
            H_XBIN_ADDR(HighwayPropScript, 0x72B28),
            H_XBIN_ADDR(HighwayPropScript, 0x72CF0),
            H_XBIN_ADDR(HighwayPropScript, 0x72E4C),
        },
        H_XBIN_ADDR(HighwayTrackCommand, 0x72F9C),
        H_XBIN_ADDR(u8, 0x732C0),
        H_XBIN_ADDR(HighwayEvent, 0x733D0),
    },
    {
        H_XBIN_ADDR(u8, 0x73460),
        {
            H_XBIN_ADDR(HighwayPropScript, 0x74384),
            H_XBIN_ADDR(HighwayPropScript, 0x74978),
            H_XBIN_ADDR(HighwayPropScript, 0x74D74),
            H_XBIN_ADDR(HighwayPropScript, 0x751A0),
            H_XBIN_ADDR(HighwayPropScript, 0x75548),
            H_XBIN_ADDR(HighwayPropScript, 0x757F4),
            H_XBIN_ADDR(HighwayPropScript, 0x7595C),
            H_XBIN_ADDR(HighwayPropScript, 0x75AF4),
            H_XBIN_ADDR(HighwayPropScript, 0x75CD4),
            H_XBIN_ADDR(HighwayPropScript, 0x75E48),
        },
        H_XBIN_ADDR(HighwayTrackCommand, 0x75FB0),
        H_XBIN_ADDR(u8, 0x762BC),
        H_XBIN_ADDR(HighwayEvent, 0x763CC),
    },
};
s32* g_HighwayPathLengths = H_XBIN_ADDR(s32, 0x76454);
s32* g_HighwayPathOffsets = H_XBIN_ADDR(s32, 0x7647C);
u8* g_HighwayPathData = H_XBIN_ADDR(u8, 0x764A4);
// No code reads these four.
u8* g_HighwayAssetAddresses[4] = {
    H_XBIN_ADDR(u8, 0x7B37C),
    H_XBIN_ADDR(u8, 0x0),
    H_XBIN_ADDR(u8, 0x75FA0),
    H_KAWAI_ADDR(u8, 0x1FA0),
};
// The pictures inside H_TEX.BIN, which is in the same memory before H_XBIN.BIN. HighwayTexturesInit loads all of them.
#define H_TEX_PICTURE(offset) (u32*)(HIGHWAY_FILE_ADDR + (offset))

u32* g_HighwayTimAddr[52] = {
    H_TEX_PICTURE(0x0), H_TEX_PICTURE(0x2040), H_TEX_PICTURE(0x4080), H_TEX_PICTURE(0x60C0),
    H_TEX_PICTURE(0x8100), H_TEX_PICTURE(0xC320), H_TEX_PICTURE(0xE360), H_TEX_PICTURE(0x103A0),
    H_TEX_PICTURE(0x123E0), H_TEX_PICTURE(0x14420), H_TEX_PICTURE(0x16460), H_TEX_PICTURE(0x184A0),
    H_TEX_PICTURE(0x188E0), H_TEX_PICTURE(0x18D20), H_TEX_PICTURE(0x19160), H_TEX_PICTURE(0x195A0),
    H_TEX_PICTURE(0x199E0), H_TEX_PICTURE(0x19E20), H_TEX_PICTURE(0x1A260), H_TEX_PICTURE(0x1A6A0),
    H_TEX_PICTURE(0x2A8C0), H_TEX_PICTURE(0x3AAE0), H_TEX_PICTURE(0x4AD00), H_TEX_PICTURE(0x5AF20),
    H_TEX_PICTURE(0x5B160), H_TEX_PICTURE(0x5BAA0), H_TEX_PICTURE(0x5BCE0), H_TEX_PICTURE(0x5C520),
    H_TEX_PICTURE(0x5C960), H_TEX_PICTURE(0x5CDA0), H_TEX_PICTURE(0x5D5E0), H_TEX_PICTURE(0x5DE20),
    H_TEX_PICTURE(0x5E660), H_TEX_PICTURE(0x66E00), H_TEX_PICTURE(0x67040), H_TEX_PICTURE(0x67280),
    H_TEX_PICTURE(0x674C0), H_TEX_PICTURE(0x67800), H_TEX_PICTURE(0x67B80), H_TEX_PICTURE(0x68840),
    H_TEX_PICTURE(0x69500), H_TEX_PICTURE(0x69D40), H_TEX_PICTURE(0x6A580), H_TEX_PICTURE(0x6A9C0),
    H_TEX_PICTURE(0x6AE00), H_TEX_PICTURE(0x6B240), H_TEX_PICTURE(0x6B680), H_TEX_PICTURE(0x6BAC0),
    H_TEX_PICTURE(0x6BF00), H_TEX_PICTURE(0x6C340), H_TEX_PICTURE(0x6C780), H_TEX_PICTURE(0x6CBC0),
};

// In the order of the characters: Cloud, Barret, Tifa, Aerith, Red XIII.
#define SAVE_GAUGE(i, gauge)                                                                                           \
    {                                                                                                                  \
        Savemap.memory_bank_1[i++] = g_HighwayGauges[gauge].hp;                                                        \
        Savemap.memory_bank_1[i++] = g_HighwayGauges[gauge].hp >> 8;                                                   \
    }

#define KAWAI_OT_BIAS 75 // of the models with bones

// Main loop: runs one frame per iteration and swaps the two buffers until the race ends.
void MINI_Highway(void) {
    // Only the size of the stack frame shows these 16 bytes. The 72 before them come from the running index of
    // SAVE_GAUGE, but the same index for the scores or another form of the macro does not give the rest.
    VECTOR unused;
    HighwayBuffer* next;
    s32 i;

    g_HighwayActive = 1;
    g_HighwayScore = 0;
    g_HighwayHighScore = 0;
    i = BANK1_HIGHWAY_HP;
    g_HighwayArcadeMode = Savemap.memory_bank_2[BANK2_HIGHWAY_ARCADE];
    g_HighwayHighScore = Savemap.memory_bank_3[BANK3_HIGHWAY_HIGH_SCORE + 1] << 8;
    g_HighwayHighScore += Savemap.memory_bank_3[BANK3_HIGHWAY_HIGH_SCORE];
    HighwayLoadAssets();
    HighwayBuffersInit();
    HighwayInit();
    HighwayAudioInit();
    HighwayPlaySfx(SFX_AMB_HIGHWAY_ENGINE, HIGHWAY_SFX_PLAYER_ENGINE, 0);
    HighwayPlaySfx(SFX_HIGHWAY_ENEMY_ENGINE, HIGHWAY_SFX_ENEMY_ENGINE, 0);
    while (!g_HighwayExit) {
        g_KawaiOt = &g_HighwayBufferPtr->ot[g_HighwayOtOffset + KAWAI_OT_BIAS];
        HighwayInputUpdate();
        HighwayEventsUpdate();
        HighwayTrackAdvance();
        HighwayRidersUpdate(g_HighwayTrackPos, g_HighwayBufferPtr);
        if (g_HighwayFadeMode) {
            g_HighwayFadeMode = HighwayDrawFade(g_HighwayBufferPtr, g_HighwayFadeMode);
        }
        HighwayDrawRoad(g_HighwayBufferPtr);
        HighwayBackdropsDraw(g_HighwayBufferPtr);
        HighwayObjectsUpdate(g_HighwayBufferPtr);
        if (g_HighwayArcadeMode == 1) {
            HighwayDrawScore(g_HighwayBufferPtr);
        } else {
            HighwayDrawGauges(g_HighwayBufferPtr);
        }
        HighwayCameraUpdate(g_HighwayTrackPos);
        DrawSync(0);
        VSync(2);
        ResetGraph(1);
        PutDrawEnv(&g_HighwayBufferPtr->draw);
        PutDispEnv(&g_HighwayBufferPtr->disp);
        ClearImage(&g_HighwayBufferPtr->draw.clip, 0, 0, 0);
        DrawOTag(&g_HighwayBufferPtr->bgOt[LEN(g_HighwayBufferPtr->bgOt) - 1]);
        DrawOTag(&g_HighwayBufferPtr->ot[LEN(g_HighwayBufferPtr->ot) - 1]);
        DrawOTag(&g_HighwayBufferPtr->hudOt[LEN(g_HighwayBufferPtr->hudOt) - 1]);
        next = g_HighwayBuffers;
        g_KawaiBufferIndex[0] ^= 1;
        if (g_HighwayBufferPtr == next) {
            next++;
        }
        g_HighwayBufferPtr = next;
        ClearOTagR(g_HighwayBufferPtr->ot, LEN(g_HighwayBufferPtr->ot));
        ClearOTagR(g_HighwayBufferPtr->bgOt, LEN(g_HighwayBufferPtr->bgOt));
        ClearOTagR(g_HighwayBufferPtr->hudOt, LEN(g_HighwayBufferPtr->hudOt));
        RidePrimCursorsReset(&g_HighwayBufferPtr->prims);
    }
    if (g_HighwayArcadeMode == 1) {
        if (g_HighwayScore > g_HighwayHighScore) {
            g_HighwayHighScore = g_HighwayScore;
        }
        Savemap.memory_bank_3[BANK3_HIGHWAY_SCORE + 1] = g_HighwayScore >> 8;
        Savemap.memory_bank_3[BANK3_HIGHWAY_HIGH_SCORE + 1] = (g_HighwayHighScore & 0xFF00) >> 8;
        Savemap.memory_bank_3[BANK3_HIGHWAY_HIGH_SCORE] = g_HighwayHighScore;
        Savemap.memory_bank_3[BANK3_HIGHWAY_SCORE] = g_HighwayScore;
    } else {
        SAVE_GAUGE(i, HIGHWAY_GAUGE_PLAYER);
        SAVE_GAUGE(i, HIGHWAY_GAUGE_LOWER_LEFT);
        SAVE_GAUGE(i, HIGHWAY_GAUGE_UPPER_LEFT);
        SAVE_GAUGE(i, HIGHWAY_GAUGE_UPPER_RIGHT);
        SAVE_GAUGE(i, HIGHWAY_GAUGE_LOWER_RIGHT);
    }
}

// Nothing calls it.
void HighwayRecordVSync(void) { g_HighwayLastVSync = VSync(1); }

// Texture coordinates with their CLUT and page, word by word.
#define COPY_QUAD_UV(poly, uv)                                                                                         \
    (*(u32*)&(poly)->u0 = *(u32*)&(uv)->u0, *(u32*)&(poly)->u1 = *(u32*)&(uv)->u1,                                     \
     *(u32*)&(poly)->u2 = *(u32*)&(uv)->u2, *(u32*)&(poly)->u3 = *(u32*)&(uv)->u3)

// Packed screen positions as the GTE stores them.
#define SET_QUAD_SXY(poly, sxy0, sxy1, sxy2, sxy3)                                                                     \
    (*(u32*)&(poly)->x0 = (sxy0), *(u32*)&(poly)->x1 = (sxy1), *(u32*)&(poly)->x2 = (sxy2),                            \
     *(u32*)&(poly)->x3 = (sxy3))

#define SET_MIDPOINT(out, a, b)                                                                                        \
    ((out)->vx = ((a)->vx + (b)->vx) >> 1, (out)->vy = ((a)->vy + (b)->vy) >> 1, (out)->vz = ((a)->vz + (b)->vz) >> 1)

#define ROAD_POLY_CODE (0x2C << 24) // of a POLY_FT4, above the colour
#define ROAD_OT_BIAS 85             // sorts the road behind what stands on it; pieces that are split get it twice
#define PROP_OT_BIAS 200
#define ROAD_HALVES_DEPTH 1000
#define ROAD_EIGHTHS_DEPTH 300
#define ROAD_NEAR_DEPTH 40 // nearer pieces are not drawn
#define WALL_NEAR_DEPTH 70
#define ROAD_ALWAYS_DRAWN_DISTANCE 1000 // nearer segments are drawn even if both edges are outside the picture

#define SET_MAX4(z, a, b, c, d)                                                                                        \
    {                                                                                                                  \
        z = a;                                                                                                         \
        if (z < b) {                                                                                                   \
            z = b;                                                                                                     \
        }                                                                                                              \
        if (z < c) {                                                                                                   \
            z = c;                                                                                                     \
        }                                                                                                              \
        if (z < d) {                                                                                                   \
            z = d;                                                                                                     \
        }                                                                                                              \
    }

// Cross section of the road: the walls lean outwards.
#define WALL_HEIGHT 90
#define WALL_LEAN 30
#define SET_ROAD_EDGES(edge, width)                                                                                    \
    {                                                                                                                  \
        edge[0].vx = -(width >> 1);                                                                                    \
        edge[1].vx = width >> 1;                                                                                       \
        edge[2].vx = -(width >> 1) - WALL_LEAN;                                                                        \
        edge[3].vx = (width >> 1) + WALL_LEAN;                                                                         \
    }

// Screen positions of the edges and of the points between them
#define PREVIOUS_SXY(i) g_HighwayScratchpad->previousEdge.sxy[i]
#define CURRENT_SXY(i) g_HighwayScratchpad->currentEdge.sxy[i]
#define MIDPOINT_SXY(i) *g_HighwaySubdivSxy[i]

// The next macros use the variables of HighwayDrawRoad.
#define PROJECT_ROAD_EDGES(out, field)                                                                                 \
    {                                                                                                                  \
        for (j = 0; j < 4; j++, edge++, vtx++) {                                                                       \
            out = &g_HighwayScratchpad->field;                                                                         \
            gte_ldv0(edge);                                                                                            \
            gte_rtps();                                                                                                \
            gte_stsxy(&out->sxy[j]);                                                                                   \
            gte_stszotz(&out->sz[j]);                                                                                  \
            gte_stsv(vtx);                                                                                             \
        }                                                                                                              \
    }

#define PROJECT_MIDPOINTS(count)                                                                                       \
    {                                                                                                                  \
        vtx = g_HighwayScratchpad->vertices;                                                                           \
        sxy = g_HighwayScratchpad->screenXY;                                                                           \
        for (j = 0; j < count; j++, sxy++, vtx++) {                                                                    \
            gte_ldv0(vtx);                                                                                             \
            gte_rtps();                                                                                                \
            gte_stsxy(sxy);                                                                                            \
        }                                                                                                              \
    }

#define ADD_ROAD_PIECE(uv, sxy0, sxy1, sxy2, sxy3)                                                                     \
    {                                                                                                                  \
        COPY_QUAD_UV(poly, uv);                                                                                        \
        SET_QUAD_SXY(poly, sxy0, sxy1, sxy2, sxy3);                                                                    \
        *(u32*)&poly->r0 = code;                                                                                       \
        addPrim(ot, poly);                                                                                             \
        poly++;                                                                                                        \
    }

#define ADD_WALL_PIECE(uv, otBias, sxy0, sxy1, sxy2, sxy3)                                                             \
    {                                                                                                                  \
        *(u32*)&poly->r0 = code;                                                                                       \
        COPY_QUAD_UV(poly, uv);                                                                                        \
        SET_QUAD_SXY(poly, sxy0, sxy1, sxy2, sxy3);                                                                    \
        addPrim(db->ot + z + otBias, poly);                                                                            \
        poly++;                                                                                                        \
    }

// Draw the road and its walls. Pieces near the camera are split against the distortion of the textures: the road into
// eight parts below ROAD_EIGHTHS_DEPTH and into halves below ROAD_HALVES_DEPTH, the walls only below ROAD_EIGHTHS_DEPTH
// into an upper and a lower half.
void HighwayDrawRoad(HighwayBuffer* db) {
    HighwayRoadSegment* seg;
    HighwayRoadSegment* rec;
    HighwayScratchpadProj* prev;
    HighwayScratchpadProj* cur;
    POLY_FT4* poly;
    SVECTOR* vtx;
    SVECTOR* prevVtx;
    SVECTOR* curVtx;
    SVECTOR* edge;
    s32* sxy;
    HighwayQuadUv* uv;
    HighwayQuadUv* wallUv;
    HighwayQuadUv* upperUv;
    HighwayQuadUv* lowerUv;
    OT_TYPE* farOt;
    OT_TYPE* ot;
    s32 i;
    s32 visLeft;
    s32 visRight;
    s32 last;
    s32 code;
    s32 idx;
    s32 prevIdx;
    s32 j;
    s32 k;
    s32 z;
    s32 avg;
    s32 adjacent;
    s32 n;
    // Only the stack frame shows these 128 bytes. They lie below the first variable for which GCC has no register,
    // where it puts declared locals. Their type is a guess.
    s32 unused[32];

    seg = &g_HighwayRoad[g_HighwayTrackSegment % LEN(g_HighwayRoad)];
    poly = db->prims.ft4Cursor;
    seg->m.t[0] = seg->pos.vx - g_HighwayCameraPos.vx;
    seg->m.t[1] = seg->pos.vy - g_HighwayCameraPos.vy;
    seg->m.t[2] = seg->pos.vz - g_HighwayCameraPos.vz;
    last = 0;
    gte_CompMatrix(&g_HighwayCameraMatrices->view, &seg->m, g_HighwayWorldMatrix);
    gte_SetRotMatrix(g_HighwayWorldMatrix);
    gte_SetTransMatrix(g_HighwayWorldMatrix);
    vtx = seg->vertices;
    edge = g_HighwayCameraMatrices->roadEdge;
    SET_ROAD_EDGES(edge, seg->width);
    PROJECT_ROAD_EDGES(prev, previousEdge);

    for (i = 1; i < LEN(g_HighwayRoad); i++) {
        idx = (g_HighwayTrackSegment + i) % LEN(g_HighwayRoad);
        seg = &g_HighwayRoad[idx];
        if (g_HighwayRoad[idx].attributes[HIGHWAY_ROAD_HIDDEN]) {
            continue;
        }
        seg->m.t[0] = seg->pos.vx - g_HighwayCameraPos.vx;
        seg->m.t[1] = seg->pos.vy - g_HighwayCameraPos.vy;
        seg->m.t[2] = seg->pos.vz - g_HighwayCameraPos.vz;
        gte_CompMatrix(&g_HighwayCameraMatrices->view, &seg->m, g_HighwayWorldMatrix);
        gte_SetRotMatrix(g_HighwayWorldMatrix);
        gte_SetTransMatrix(g_HighwayWorldMatrix);
        vtx = seg->vertices;
        edge = g_HighwayCameraMatrices->roadEdge;
        SET_ROAD_EDGES(edge, seg->width);
        PROJECT_ROAD_EDGES(cur, currentEdge);
        rec = &g_HighwayRoad[idx];
        code = 0x80 - (cur->sz[0] >> 5);
        code = code + (code << 8) + (code << 16) + ROAD_POLY_CODE;
        for (k = 0; k < rec->nodeCount; k++) {
            HighwayDrawNode(db, rec->nodes[k], PROP_OT_BIAS, 0);
        }
        visLeft = RideSVectorInsidePlanes(&rec->vertices[2]);
        visRight = RideSVectorInsidePlanes(&rec->vertices[3]);
        if (SquareRoot0(rec->vertices[0].vx * rec->vertices[0].vx + rec->vertices[0].vy * rec->vertices[0].vy +
                        rec->vertices[0].vz * rec->vertices[0].vz) < ROAD_ALWAYS_DRAWN_DISTANCE) {
            visRight = 1;
        }
        adjacent = i - 1 == last;
        if (visLeft | visRight | adjacent) {
            uv = &g_HighwayRoadUv[g_HighwayRoad[idx].attributes[HIGHWAY_ROAD_TEXTURE]];
            wallUv = &g_HighwayWallUv[g_HighwayRoad[idx].attributes[HIGHWAY_WALL_TEXTURE]];
            upperUv = &g_HighwayWallUvUpper[g_HighwayRoad[idx].attributes[HIGHWAY_WALL_TEXTURE]];
            lowerUv = &g_HighwayWallUvLower[g_HighwayRoad[idx].attributes[HIGHWAY_WALL_TEXTURE]];
            avg = (cur->sz[0] + cur->sz[1]) >> 1;
            if (avg > ROAD_HALVES_DEPTH) {
                SET_MAX4(z, prev->sz[0], prev->sz[1], cur->sz[0], cur->sz[1]);
                farOt = &db->ot[z];
                if (z < LEN(db->ot) - ROAD_OT_BIAS) {
                    *(u32*)&poly->r0 = code;
                    COPY_QUAD_UV(poly, uv);
                    SET_QUAD_SXY(poly, PREVIOUS_SXY(0), PREVIOUS_SXY(1), CURRENT_SXY(0), CURRENT_SXY(1));
                    addPrim(&farOt[ROAD_OT_BIAS], poly);
                    poly++;
                }
                SET_MAX4(z, prev->sz[2], prev->sz[0], cur->sz[2], cur->sz[0]);
                if (z < LEN(db->ot) - g_HighwayLeftWallOtBias) {
                    ADD_WALL_PIECE(wallUv, g_HighwayLeftWallOtBias, PREVIOUS_SXY(2), CURRENT_SXY(2), PREVIOUS_SXY(0),
                                   CURRENT_SXY(0));
                }
                SET_MAX4(z, prev->sz[3], prev->sz[1], cur->sz[3], cur->sz[1]);
                if (z < LEN(db->ot) - g_HighwayRightWallOtBias) {
                    ADD_WALL_PIECE(wallUv, g_HighwayRightWallOtBias, PREVIOUS_SXY(3), CURRENT_SXY(3), PREVIOUS_SXY(1),
                                   CURRENT_SXY(1));
                }
            } else if (avg < ROAD_EIGHTHS_DEPTH) {
                gte_SetRotMatrix(&g_HighwayCameraSpaceMatrix);
                gte_SetTransMatrix(&g_HighwayCameraSpaceMatrix);
                prevIdx = idx - 1;
                if (prevIdx < 0) {
                    prevIdx += LEN(g_HighwayRoad);
                }
                SET_MAX4(z, prev->sz[0], prev->sz[1], cur->sz[0], cur->sz[1]);
                z += ROAD_OT_BIAS;
                ot = db->ot + z + ROAD_OT_BIAS;
                if (z - ROAD_OT_BIAS > ROAD_NEAR_DEPTH) {
                    prevVtx = g_HighwayRoad[prevIdx].vertices;
                    curVtx = g_HighwayRoad[idx].vertices;
                    SET_MIDPOINT(g_HighwaySubdivVerts[0], &prevVtx[1], &prevVtx[0]);
                    SET_MIDPOINT(g_HighwaySubdivVerts[1], &prevVtx[0], &curVtx[0]);
                    SET_MIDPOINT(g_HighwaySubdivVerts[2], &prevVtx[1], &curVtx[1]);
                    SET_MIDPOINT(g_HighwaySubdivVerts[3], g_HighwaySubdivVerts[1], g_HighwaySubdivVerts[2]);
                    SET_MIDPOINT(g_HighwaySubdivVerts[4], g_HighwaySubdivVerts[0], &prevVtx[0]);
                    SET_MIDPOINT(g_HighwaySubdivVerts[5], g_HighwaySubdivVerts[0], &prevVtx[1]);
                    SET_MIDPOINT(g_HighwaySubdivVerts[6], g_HighwaySubdivVerts[1], g_HighwaySubdivVerts[3]);
                    SET_MIDPOINT(g_HighwaySubdivVerts[7], g_HighwaySubdivVerts[2], g_HighwaySubdivVerts[3]);
                    SET_MIDPOINT(g_HighwaySubdivVerts[8], &curVtx[1], &curVtx[0]);
                    SET_MIDPOINT(g_HighwaySubdivVerts[9], &curVtx[1], g_HighwaySubdivVerts[8]);
                    SET_MIDPOINT(g_HighwaySubdivVerts[10], &curVtx[0], g_HighwaySubdivVerts[8]);
                    PROJECT_MIDPOINTS(11);
                    n = rec->attributes[HIGHWAY_ROAD_TEXTURE] * 8;
                    uv = &g_HighwayRoadUvEighths[n++];
                    ADD_ROAD_PIECE(uv, PREVIOUS_SXY(0), MIDPOINT_SXY(4), MIDPOINT_SXY(1), MIDPOINT_SXY(6));
                    uv = &g_HighwayRoadUvEighths[n++];
                    ADD_ROAD_PIECE(uv, MIDPOINT_SXY(4), MIDPOINT_SXY(0), MIDPOINT_SXY(6), MIDPOINT_SXY(3));
                    uv = &g_HighwayRoadUvEighths[n++];
                    ADD_ROAD_PIECE(uv, MIDPOINT_SXY(0), MIDPOINT_SXY(5), MIDPOINT_SXY(3), MIDPOINT_SXY(7));
                    uv = &g_HighwayRoadUvEighths[n++];
                    // ADD_ROAD_PIECE, with the colour after the positions, gives other code here.
                    COPY_QUAD_UV(poly, uv);
                    *(u32*)&poly->r0 = code;
                    SET_QUAD_SXY(poly, MIDPOINT_SXY(5), PREVIOUS_SXY(1), MIDPOINT_SXY(7), MIDPOINT_SXY(2));
                    addPrim(ot, poly);
                    poly++;
                    uv = &g_HighwayRoadUvEighths[n++];
                    ADD_ROAD_PIECE(uv, MIDPOINT_SXY(1), MIDPOINT_SXY(6), CURRENT_SXY(0), MIDPOINT_SXY(10));
                    uv = &g_HighwayRoadUvEighths[n++];
                    ADD_ROAD_PIECE(uv, MIDPOINT_SXY(6), MIDPOINT_SXY(3), MIDPOINT_SXY(10), MIDPOINT_SXY(8));
                    uv = &g_HighwayRoadUvEighths[n++];
                    ADD_ROAD_PIECE(uv, MIDPOINT_SXY(3), MIDPOINT_SXY(7), MIDPOINT_SXY(8), MIDPOINT_SXY(9));
                    uv = &g_HighwayRoadUvEighths[n++];
                    ADD_ROAD_PIECE(uv, MIDPOINT_SXY(7), MIDPOINT_SXY(2), MIDPOINT_SXY(9), CURRENT_SXY(1));
                }
                SET_MAX4(z, prev->sz[2], prev->sz[0], cur->sz[2], cur->sz[0]);
                if (z > WALL_NEAR_DEPTH) {
                    prevVtx = g_HighwayRoad[prevIdx].vertices;
                    curVtx = g_HighwayRoad[idx].vertices;
                    SET_MIDPOINT(g_HighwaySubdivVerts[0], &prevVtx[0], &prevVtx[2]);
                    SET_MIDPOINT(g_HighwaySubdivVerts[1], &curVtx[0], &curVtx[2]);
                    PROJECT_MIDPOINTS(2);
                    ADD_WALL_PIECE(upperUv, g_HighwayLeftWallOtBias, PREVIOUS_SXY(2), CURRENT_SXY(2), MIDPOINT_SXY(0),
                                   MIDPOINT_SXY(1));
                    ADD_WALL_PIECE(lowerUv, g_HighwayLeftWallOtBias, MIDPOINT_SXY(0), MIDPOINT_SXY(1), PREVIOUS_SXY(0),
                                   CURRENT_SXY(0));
                }
                // The comparisons are those of the left wall, an error of the original.
                z = prev->sz[3];
                if (z < prev->sz[0]) {
                    z = prev->sz[1];
                }
                if (z < cur->sz[2]) {
                    z = cur->sz[3];
                }
                if (z < cur->sz[0]) {
                    z = cur->sz[1];
                }
                if (z > WALL_NEAR_DEPTH) {
                    SVECTOR* pv;
                    SVECTOR* cv;

                    pv = g_HighwayRoad[prevIdx].vertices;
                    cv = g_HighwayRoad[idx].vertices;
                    SET_MIDPOINT(g_HighwaySubdivVerts[0], &pv[1], &pv[3]);
                    SET_MIDPOINT(g_HighwaySubdivVerts[1], &cv[1], &cv[3]);
                    PROJECT_MIDPOINTS(2);
                    ADD_WALL_PIECE(upperUv, g_HighwayRightWallOtBias, PREVIOUS_SXY(3), CURRENT_SXY(3), MIDPOINT_SXY(0),
                                   MIDPOINT_SXY(1));
                    ADD_WALL_PIECE(lowerUv, g_HighwayRightWallOtBias, MIDPOINT_SXY(0), MIDPOINT_SXY(1), PREVIOUS_SXY(1),
                                   CURRENT_SXY(1));
                }
            } else {
                gte_SetRotMatrix(&g_HighwayCameraSpaceMatrix);
                gte_SetTransMatrix(&g_HighwayCameraSpaceMatrix);
                prevIdx = idx - 1;
                if (prevIdx < 0) {
                    prevIdx += LEN(g_HighwayRoad);
                }
                SET_MAX4(z, prev->sz[0], prev->sz[1], cur->sz[0], cur->sz[1]);
                ot = db->ot + z + 2 * ROAD_OT_BIAS;
                prevVtx = g_HighwayRoad[prevIdx].vertices;
                curVtx = g_HighwayRoad[idx].vertices;
                SET_MIDPOINT(g_HighwaySubdivVerts[0], &prevVtx[1], &prevVtx[0]);
                SET_MIDPOINT(g_HighwaySubdivVerts[1], &curVtx[0], &curVtx[1]);
                PROJECT_MIDPOINTS(2);
                n = rec->attributes[HIGHWAY_ROAD_TEXTURE] * 2;
                uv = &g_HighwayRoadUvHalves[n++];
                ADD_ROAD_PIECE(uv, PREVIOUS_SXY(0), MIDPOINT_SXY(0), CURRENT_SXY(0), MIDPOINT_SXY(1));
                uv = &g_HighwayRoadUvHalves[n++];
                ADD_ROAD_PIECE(uv, MIDPOINT_SXY(0), PREVIOUS_SXY(1), MIDPOINT_SXY(1), CURRENT_SXY(1));
                SET_MAX4(z, prev->sz[2], prev->sz[0], cur->sz[2], cur->sz[0]);
                if (z < LEN(db->ot) - g_HighwayLeftWallOtBias) {
                    ADD_WALL_PIECE(wallUv, g_HighwayLeftWallOtBias, PREVIOUS_SXY(2), CURRENT_SXY(2), PREVIOUS_SXY(0),
                                   CURRENT_SXY(0));
                }
                SET_MAX4(z, prev->sz[3], prev->sz[1], cur->sz[3], cur->sz[1]);
                if (z < LEN(db->ot) - g_HighwayRightWallOtBias) {
                    ADD_WALL_PIECE(wallUv, g_HighwayRightWallOtBias, PREVIOUS_SXY(3), CURRENT_SXY(3), PREVIOUS_SXY(1),
                                   CURRENT_SXY(1));
                }
            }
        }
        if (visLeft | visRight) {
            last = i;
        }
        prev->sxy[0] = cur->sxy[0];
        prev->sxy[1] = cur->sxy[1];
        prev->sxy[2] = cur->sxy[2];
        prev->sxy[3] = cur->sxy[3];
        prev->sz[0] = cur->sz[0];
        prev->sz[1] = cur->sz[1];
        prev->sz[2] = cur->sz[2];
        prev->sz[3] = cur->sz[3];
    }
    db->prims.ft4Cursor = poly;
}

// The callers pass 0 for the unused parameter.
void HighwayDrawNode(HighwayBuffer* db, RideNode* node, s32 otIndex, s32 unused) {
    RideModelDrawArgs args;
    POLY_FT3* prim;
    RideTexturedTriangle* triangle;
    MATRIX* m;
    s32 visible;
    s32 i;

    m = g_HighwayWorldMatrix;
    COPY_MATRIX(m, &node->m);
    if (node->parent != &g_RideRootNode) {
        CompMatrix(&node->parent->m, m, m);
    }
    g_HighwayWorldMatrix->t[0] -= g_HighwayCameraPos.vx;
    g_HighwayWorldMatrix->t[1] -= g_HighwayCameraPos.vy;
    g_HighwayWorldMatrix->t[2] -= g_HighwayCameraPos.vz;
    gte_CompMatrix(&g_HighwayCameraMatrices->view, g_HighwayWorldMatrix, g_HighwayWorldMatrix);
    gte_SetRotMatrix(g_HighwayWorldMatrix);
    gte_SetTransMatrix(g_HighwayWorldMatrix);
    visible = RideSphereInsidePlanes((VECTOR*)g_HighwayWorldMatrix->t, node->model->radius);
    visible = g_HighwayWorldMatrix->t[2] < g_HighwayFogFar + 1000 ? visible & 1 : 0;
    if (!visible) {
        return;
    }
    if (node->model->texturedTriCount) {
        triangle = node->model->texturedTris;
        prim = db->prims.ft3Cursor;
        for (i = 0; i < node->model->texturedTriCount; i++) {
            prim = HighwayDrawDepthFT3(triangle, prim, &db->ot[(s16)otIndex]);
            triangle++;
        }
        db->prims.ft3Cursor = prim;
    } else {
        args.tris = node->model->tris;
        args.prim = db->prims.g3Cursor;
        args.ot = &db->ot[(s16)otIndex];
        args.model = node->model;
        db->prims.g3Cursor = HighwayDrawModelTris(&args);
    }
}

void HighwayDrawTexturedBackdrop(HighwayBuffer* db, RideNode* node, s16 height) {
    POLY_FT3* prim;
    RideTexturedTriangle* triangle;
    s32 i;

    g_HighwayWorldMatrix->t[0] = 0;
    g_HighwayWorldMatrix->t[1] = height;
    g_HighwayWorldMatrix->t[2] = 0;
    if (!g_HighwayCameraRolled) {
        gte_SetRotMatrix(&g_HighwayCameraMatrices->levelView);
    } else {
        gte_SetRotMatrix(&g_HighwayCameraMatrices->view);
    }
    gte_SetTransMatrix(g_HighwayWorldMatrix);
    prim = db->prims.ft3Cursor;
    triangle = node->model->texturedTris;
    for (i = 0; i < node->model->texturedTriCount; i++) {
        prim = HighwayDrawBackdropFT3(triangle, prim, db->bgOt);
        triangle++;
    }
    db->prims.ft3Cursor = prim;
}

void HighwayDrawShadedBackdrop(HighwayBuffer* db, RideNode* node, s16 height) {
    RideModelDrawArgs args;

    g_HighwayWorldMatrix->t[0] = 0;
    g_HighwayWorldMatrix->t[1] = height;
    g_HighwayWorldMatrix->t[2] = 0;
    if (!g_HighwayCameraRolled) {
        gte_SetRotMatrix(&g_HighwayCameraMatrices->levelView);
    } else {
        gte_SetRotMatrix(&g_HighwayCameraMatrices->view);
    }
    gte_SetTransMatrix(g_HighwayWorldMatrix);
    args.tris = node->model->tris;
    args.prim = db->prims.g3Cursor;
    args.ot = db->bgOt;
    args.model = node->model;
    db->prims.g3Cursor = HighwayDrawBackdropTris(&args);
}

// The original passes `db`, but the function does not use it.
MATRIX* HighwayNodeViewMatrix(HighwayBuffer* db, RideNode* node, MATRIX* m) {
    COPY_MATRIX(m, &node->m);
    if (node->parent != &g_RideRootNode) {
        CompMatrix(&node->parent->m, m, m);
    }
    m->t[0] -= g_HighwayCameraPos.vx;
    m->t[1] -= g_HighwayCameraPos.vy;
    m->t[2] -= g_HighwayCameraPos.vz;
    gte_CompMatrix(&g_HighwayCameraMatrices->view, m, m);
    gte_SetRotMatrix(m);
    gte_SetTransMatrix(m);
    if (RideVectorInsidePlanes((VECTOR*)m->t)) {
        return m;
    }
    return NULL;
}

void HighwayDrawScore(HighwayBuffer* db) {
    HighwayDrawNumberSmall(db, g_HighwayHighScore, 0x55, 0x18, 1);
    HighwayDrawSprite(db, 2, 0x12, 0x14, 0x6C, 0x14, 0, 0x20, 0x6C, 0x14, 0);
    HighwayDrawNumber(db, g_HighwayScore, 0xF8, 0x1A, 1);
    HighwayDrawSprite(db, 1, 0xC8, 0x14, 0x6D, 0x1B, 0, 0, 0x6D, 0x1B, 0);
    if (g_HighwayBanner == HIGHWAY_BANNER_READY) {
        HighwayDrawSprite(db, 1, 0x64, 0x50, 0x76, 0x3A, 0, 0x3C, 0x76, 0x3A, 0);
    }
    if (g_HighwayBanner == HIGHWAY_BANNER_GOAL) {
        HighwayDrawSprite(db, 1, 0x64, 0x50, 0x75, 0x38, 0x82, 0x3C, 0x75, 0x38, 0);
    }
    if (g_HighwayBanner == HIGHWAY_BANNER_GO) {
        HighwayDrawSprite(db, 1, 0x64, 0x50, 0x73, 0x3E, 0, 0x81, 0x73, 0x3E, 0);
    }
}

void HighwayInit(void) {
    s32 i;

    SetDrawMode(&g_HighwayTextureMode300, 0, 1, GetTPage(1, 1, 0x300, 0), NULL);
    RideNodesInit();
    HighwayScratchpadInit();
    RideModelsReset();
    for (i = 0; i < LEN(g_RideModelTable); i++) {
        g_RideModelTable[i] = RideModelBuild(i);
    }
    HighwayInputReset();
    HighwayRidersInit();
    HighwayTrackReset();
    RideFrustumInit();
    HighwayCameraInit();
    HighwayRaceInit();
    HighwayBackdropsInit();
    HighwayKawaiModelsInit();
    HighwayObjectsInit();
    g_HighwayCameraMatrices->roadEdge[0].vy = 0;
    g_HighwayCameraMatrices->roadEdge[0].vz = 0;
    g_HighwayCameraMatrices->roadEdge[1].vy = 0;
    g_HighwayCameraMatrices->roadEdge[1].vz = 0;
    g_HighwayCameraMatrices->roadEdge[2].vy = -WALL_HEIGHT;
    g_HighwayCameraMatrices->roadEdge[2].vz = 0;
    g_HighwayCameraMatrices->roadEdge[3].vy = -WALL_HEIGHT;
    g_HighwayCameraMatrices->roadEdge[3].vz = 0;
    for (i = 0; i < LEN(g_HighwayRoad); i++) {
        g_HighwayRoad[i].attributes[HIGHWAY_WALL_TEXTURE] = i % LEN(g_HighwayWallTPage);
        HighwayTrackGenerateSegment();
        g_HighwayTrackSegment++;
    }
}
