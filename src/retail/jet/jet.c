//! PSYQ=3.3 FORCE_MEM=true FORCE_ADDR=true COMM=true

#include "jet_private.h"
#include "../mini_files.h"
#include <gtemac.h>
#include <libc.h>

#define JET_ASSET_ADDR ((u32*)PSX_RAM(0x800F0000))

#define JET_LIST_END 0xFFFF

// A segment of the track has four points of its paths. Positions are 16.16 numbers of points.
#define JET_SEGMENT_POINTS 4
#define JET_TRACK_SEGMENT(position) ((position) / (JET_SEGMENT_POINTS << 16))

// prev and next index the array the draw list orders.
typedef struct {
    /* 0x0 */ u16 prev;
    /* 0x2 */ u16 next;
} JetListLink; // size: 0x4

u8 g_JetSfxChannel;
volatile s32 g_JetInitMarker;
void* g_JetScratch60;
void* g_JetScratch64;
s32 g_JetTrackSegmentsCrossed;
// The third corners of the triangles in JET_MODEL_BEAM_ORIGINS; no code reads them.
s16 g_JetBeam0Vertex2X;
s16 g_JetBeam0Vertex2Y;
s16 g_JetBeam1Vertex2X;
s16 g_JetBeam1Vertex2Y;
SVECTOR* g_JetTrackPath;
s32 g_JetFogNear;
s32 g_JetFogFar;
u16 g_JetTrackListHead;
s32 g_JetLaserPitch;
u32 g_JetTexAdr[2048 / sizeof(u32)]; // TEXADR.BIN, one sector: addresses of the pictures in TEX.BIN
u16 g_JetTriangleListHead;
s32 g_JetPadDir; // RIDE_SET_PAD_DIR; no code reads it
s32 g_JetInputReset;
s32 g_JetStartHeldFrames;
RideNode* g_JetPopupNode[1]; // The code reads it like an array.
s32* g_JetTrackPathOffsets;
u32 g_JetTrackListsPrevPos;
u8 g_JetPaused;
void* g_JetScratchBase;
s32 g_JetTrackPathLength;
u32 g_JetTrackListsPos;
u8 g_JetAimMode;
u16* g_JetTrackAddCursor;
void* g_JetScratch50;
void* g_JetScratch58;
MATRIX* g_JetViewMatrix;
MATRIX* g_JetWorldMatrix;
u16 g_JetTrackListCount;
SVECTOR* g_JetTrackLeft;
u16* g_JetTriangleAddCursor;
u16 g_JetTriangleListCount;
u16 g_JetTrackListTail;
u16 g_JetTriangleListTail;
DR_MODE g_JetDrawMode;
JetListLink g_JetTrackLinks[9000];
u8 g_JetInitialTrackSegmentPending;
volatile s32 g_JetFrameReset;
s32* g_JetTrackPathLengths;
JetListLink g_JetTriangleLinks[12000];
u16* g_JetTrackRemoveCursor;
SVECTOR* g_JetTrackRight;
MATRIX g_JetCameraRot;
SVECTOR* g_JetTrackRot;
u16* g_JetTriangleRemoveCursor;
s16 g_JetBeam0OriginX;
s16 g_JetBeam0OriginY;
s16 g_JetBeam1OriginX;
s16 g_JetBeam1OriginY;
s32 g_JetSpeed;
u16 g_JetSpriteTPage[12];
u16 g_JetFadeClut;
s16 g_JetPopupTimer;
s16 g_JetPopupModelId;
u16 g_JetFadeTPage;
s32 g_JetScore;
s32 g_JetTrackSegment;
u8 g_JetBeamScroll;
JetXbinAdr g_JetXbinAdr;
u8 g_JetFiring;
s32 g_JetCameraPathPos;
s16 g_JetShotPower;
u8 g_JetShotRepeatCounter;
s16 g_JetCursorX;
s16 g_JetCursorY;
u8 g_JetPopupVisible;
u8 g_JetDrawEnabled;
u8 g_JetExit;
SVECTOR g_JetPopupRot;
u16 g_JetSpriteClut[12];
void* g_JetScratchpad;

static void JetInputUpdate(void);

static Yamada g_JetAssetFiles[4] = {
    MINI_DISC_FILE(TEXADR_BIN),
    MINI_DISC_FILE(TEX_BIN),
    MINI_DISC_FILE(XBINADR_BIN),
    MINI_DISC_FILE(XBIN2_BIN),
};
// The first two are set again at the start of the game, but no code reads them.
static s32 g_JetInitialVolume0 = AKAO_VOL_MAX;
static s32 g_JetInitialVolume1 = AKAO_VOL_MAX;
static s32 g_JetTrackVolume = 0; // of the wheels on the track, silent below JET_START_SPEED
static s32 g_JetLaserVolume = 0;
// No code reads the first two.
static MATRIX g_JetUnusedIdentity0 = {{{0x1000, 0, 0}, {0, 0x1000, 0}, {0, 0, 0x1000}}, {0, 0, 0}};
static MATRIX g_JetUnusedIdentity1 = {{{0x1000, 0, 0}, {0, 0x1000, 0}, {0, 0, 0x1000}}, {0, 0, 0}};
static MATRIX g_JetCameraRollMatrix = {{{0x1000, 0, 0}, {0, 0x1000, 0}, {0, 0, 0x1000}}, {0, 0, 0}};
static SVECTOR g_JetCameraRoll = {0, 0, 0, 0};
static VECTOR g_JetCameraPos = {0, 0, 0, 0};
VECTOR g_JetCameraPosCopy = {0, 0, 0, 0};
// Set by the game, but no code reads these two.
static VECTOR g_JetInitialOffset = {0, 0, 0, 0};
static VECTOR g_JetDebugOffset = {0, 0, 0, 0};
static s32 g_JetUnusedPair[2] = {0, 0}; // No code reads these eight bytes; the type is a guess.

// HUD and score popups
static void JetDrawEnergyGauge(void);
static void JetDrawNumber(s32 value, s32 x, s32 y, s16 zeroPad, u16 textureV);
static void JetDrawScorePopup(JetBuffer* db, s16 modelId, s32 rotationX, s32 rotationY, s32 rotationZ);
static void JetDrawSprite(s16 spriteId, s16 x, s16 y, s16 w, s16 h, u8 u, u8 v, u8 textureWidth, u8 textureHeight,
                          u8 semiTrans);

// Track geometry and draw queues
static void JetDrawTrack(void);
static void JetDrawTriangleList(void);
static void JetSetWorldMatrix(void);
static void JetQueueTPageResets(void);

// Initialization and per-frame updates
static void JetInitialize(void);
static void JetAudioInit(void);
static void JetAudioUpdateVolumes(void);
static void JetCameraUpdate(void);
static void JetTrackPathLoad(s32 pathIndex, s32 unused);
static void JetTrackListsAdvance(s32 speed);
static void JetTrackListsClean(s32 speed);

u16 MINI_Jet(void) {
    RECT unused; // Only the size of the stack frame shows these 8 bytes, so the type is a guess.
    JetBuffer* next;
    JetBuffer* current;

    JetInitialize();
    SetDrawMode(&g_JetDrawMode, 0, 1, GetTPage(1, 1, 768, 0), NULL);
    g_JetTrackRot = g_JetXbinAdr.trackRotations;
    JetTrackPathLoad(0, 0);
    g_JetTrackLeft = g_JetTrackPath;
    JetTrackPathLoad(1, 0);
    g_JetTrackRight = g_JetTrackPath;
    JetAudioInit();
    SetFogNearFar(g_JetFogNear, g_JetFogFar, RIDE_PROJECTION);
    g_JetPopupNode[0] = RideNodeAlloc(JET_MODEL_BLUE_PLANE, 0, 0, 1, &g_RideRootNode, 1200, 50, 3000, 0, 1000, 0);
    while (1) {
        if (g_JetTrackSegment * JET_SEGMENT_POINTS > g_JetTrackPathLength - 16 || g_JetExit == 1) {
            break;
        }
        JetInputUpdate();
        if (g_JetPaused == 0) {
            JetCameraUpdate();
            JetTrackListsAdvance(g_JetSpeed);
            JetSetWorldMatrix();
            JetDrawTrack();
            JetDrawTriangleList();
            JetDrawScorePopup(g_JetBufferPtr, g_JetPopupModelId, 5, 40, 0);
            JetTrackListsClean(g_JetSpeed);
            JetObjectsUpdate(g_JetBufferPtr);
            JetDrawNumber(g_JetScore, 244, 200, 0, 0);
            JetDrawSprite(JET_SPRITE_SCORE, 204, 200, 39, 17, 0, 0, 0x27, 0x11, 0);
            JetDrawSprite(JET_SPRITE_GAUGE_FRAME, 18, 86, 12, 140, 0, 0x70, 0xC, 0x8C, 0);
            JetDrawEnergyGauge();
            if (g_JetSpeed < JET_START_SPEED) {
                g_JetTrackVolume = 0;
            } else {
                g_JetTrackVolume = AKAO_VOL_MAX;
            }
        } else {
            JetDrawSprite(JET_SPRITE_PAUSE, 202, 192, 96, 32, 0, 0x50, 0x60, 0x20, 0);
            g_JetTrackVolume = 0;
            g_JetLaserVolume = 0;
        }
        JetAudioUpdateVolumes();
        JetQueueTPageResets();
        JetDrawSprite(JET_SPRITE_SCORE_FRAME, 200, 192, 111, 31, 0, 0x30, 0x70, 0x20, 0);
        DrawSync(0);
        VSync(0);
        ResetGraph(1);
        PutDrawEnv(&g_JetBufferPtr->draw);
        PutDispEnv(&g_JetBufferPtr->disp);
        ClearImage(&g_JetBufferPtr->draw.clip, 0, 0, 0);
        if (g_JetDrawEnabled) {
            DrawOTag(&g_JetBufferPtr->ot[LEN(g_JetBufferPtr->ot) - 1]);
            DrawOTag(&g_JetBufferPtr->hudOt[LEN(g_JetBufferPtr->hudOt) - 1]);
        }
        next = g_JetBuffers;
        current = g_JetBufferPtr;
        g_JetFrameReset = 0;
        if (current == next) {
            next++;
        }
        g_JetBufferPtr = next;
        ClearOTagR(g_JetBufferPtr->ot, LEN(g_JetBufferPtr->ot));
        ClearOTagR(g_JetBufferPtr->hudOt, LEN(g_JetBufferPtr->hudOt));
        RidePrimCursorsReset(&g_JetBufferPtr->prims);
    }
    g_AkaoCmd.opcode = AKAO_SET_ALL_VOL_BALANCE;
    g_AkaoCmd.params[0] = 0;
    AkaoExec();
    return g_JetScore;
}

// Draw one object's model, project its bounding box and flag a cursor hit.
void JetDrawObjectAndCheckHit(JetBuffer* db, RideNode* node, s16 otIndex, s32 unused, JetObject* object) {
    RideModelDrawArgs args;
    s16 xs[JET_BOX_FACES];
    s16 ys[JET_BOX_FACES];
    MATRIX* m;
    s16 minX;
    s16 maxX;
    s16 minY;
    s16 maxY;
    s16 i;

    m = g_JetWorldMatrix;
    COPY_MATRIX(m, &node->m);
    if (node->parent != &g_RideRootNode) {
        CompMatrix(&node->parent->m, m, m);
    }
    g_JetWorldMatrix->t[0] -= g_JetCameraPos.vx;
    g_JetWorldMatrix->t[1] -= g_JetCameraPos.vy;
    g_JetWorldMatrix->t[2] -= g_JetCameraPos.vz;
    gte_CompMatrix(&g_JetCameraRot, g_JetWorldMatrix, g_JetWorldMatrix);
    gte_SetRotMatrix(g_JetWorldMatrix);
    gte_SetTransMatrix(g_JetWorldMatrix);
    args.tris = node->model->tris;
    args.prim = db->prims.g3Cursor;
    args.ot = &db->ot[otIndex];
    args.model = node->model;
    db->prims.g3Cursor = JetDrawModelTris(&args);
    JetProjectBox(object->boxPoints, object->boxScreenXY);
    ys[0] = object->boxScreenXY[0] >> 16;
    minY = ys[0];
    maxY = minY;
    xs[0] = object->boxScreenXY[0];
    minX = xs[0];
    maxX = minX;
    for (i = 1; i < JET_BOX_FACES; i++) {
        ys[i] = (object->boxScreenXY[i] & 0xFFFF0000) >> 16;
        xs[i] = object->boxScreenXY[i];
        if (minX > xs[i]) {
            minX = xs[i];
        }
        if (maxX < xs[i]) {
            maxX = xs[i];
        }
        if (minY > ys[i]) {
            minY = ys[i];
        }
        if (maxY < ys[i]) {
            maxY = ys[i];
        }
    }
    if (RideVectorInsidePlanes((VECTOR*)g_JetWorldMatrix->t)) {
        object->state.hit = 0;
        if (g_JetCursorX < maxX && minX < g_JetCursorX && g_JetCursorY < maxY && minY < g_JetCursorY &&
            g_JetFiring == 1) {
            object->state.hit = g_JetFiring;
        }
    }
}

void JetDrawCartAndProjectBeams(JetBuffer* db, RideNode* node, s16 otIndex, s32 unused, JetObject* object) {
    RideModelDrawArgs args;
    // Not used, but the frame has the room of these two locals of JetDrawObjectAndCheckHit.
    s16 xs[JET_BOX_FACES];
    s16 ys[JET_BOX_FACES];
    u32 screen[12]; // JetProject3Points sets three; the size comes from the frame
    MATRIX* m;

    m = g_JetWorldMatrix;
    COPY_MATRIX(m, &node->m);
    if (node->parent != &g_RideRootNode) {
        CompMatrix(&node->parent->m, m, m);
    }
    g_JetWorldMatrix->t[0] -= g_JetCameraPos.vx;
    g_JetWorldMatrix->t[1] -= g_JetCameraPos.vy;
    g_JetWorldMatrix->t[2] -= g_JetCameraPos.vz;
    gte_CompMatrix(&g_JetCameraRot, g_JetWorldMatrix, g_JetWorldMatrix);
    gte_SetRotMatrix(g_JetWorldMatrix);
    gte_SetTransMatrix(g_JetWorldMatrix);
    args.tris = node->model->tris;
    args.prim = db->prims.g3Cursor;
    args.ot = &db->hudOt[otIndex];
    args.model = node->model;
    db->prims.g3Cursor = JetDrawModelTris(&args);
    JetProject3Points(&g_RideModelTable[JET_MODEL_BEAM_ORIGINS]->tris[0].v0, screen);
    g_JetBeam0OriginY = screen[1] >> 16;
    g_JetBeam0OriginX = screen[1];
    g_JetBeam0Vertex2Y = screen[2] >> 16;
    g_JetBeam0Vertex2X = screen[2];
    JetProject3Points(&g_RideModelTable[JET_MODEL_BEAM_ORIGINS]->tris[1].v0, screen);
    g_JetBeam1OriginY = screen[1] >> 16;
    g_JetBeam1OriginX = screen[1];
    g_JetBeam1Vertex2Y = screen[2] >> 16;
    g_JetBeam1Vertex2X = screen[2];
}

// Load a node's matrix into the GTE and draw its model's triangles. It has the parameters of
// JetDrawObjectAndCheckHit but does not use the last two.
static void JetDrawNodeUI(JetBuffer* db, RideNode* node, s16 otIndex, s32 unused, JetObject* object) {
    RideModelDrawArgs args;
    MATRIX* m;

    m = g_JetWorldMatrix;
    COPY_MATRIX(m, &node->m);
    gte_SetRotMatrix(g_JetWorldMatrix);
    gte_SetTransMatrix(g_JetWorldMatrix);
    args.tris = node->model->tris;
    args.prim = db->prims.g3Cursor;
    args.ot = &db->hudOt[otIndex];
    args.model = node->model;
    db->prims.g3Cursor = JetDrawModelTrisUI(&args);
}

// Draw every background triangle on the draw list.
static void JetDrawTriangleList(void) {
    JetListLink* list;
    RideTriangle* tris;
    u16 triId;
    POLY_G3* prim;

    prim = g_JetBufferPtr->prims.g3Cursor;
    tris = g_JetXbinAdr.triangles;
    if (g_JetTriangleListCount) {
        triId = g_JetTriangleListHead;
        list = g_JetTriangleLinks;
        do {
            prim = JetDrawTriangle(&tris[triId], prim, g_JetBufferPtr->ot, &tris[triId]);
            triId = list[triId].next;
        } while (triId != JET_LIST_END);
    }
    g_JetBufferPtr->prims.g3Cursor = prim;
}

// Draw every track element on the draw list.
static void JetDrawTrack(void) {
    u16 trackId;
    POLY_FT4* prim;

    trackId = g_JetTrackListHead;
    prim = g_JetBufferPtr->prims.ft4Cursor;
    do {
        prim = JetDrawTrackQuad(&g_JetTrackLeft[trackId], prim, g_JetBufferPtr->ot, &g_JetTrackRight[trackId]);
        trackId = g_JetTrackLinks[trackId].next;
    } while (trackId != JET_LIST_END);
    g_JetBufferPtr->prims.ft4Cursor = prim;
}

// Compose the camera rotation with the camera position and load the result into the GTE.
static void JetSetWorldMatrix(void) {
    g_JetViewMatrix->t[0] = -g_JetCameraPos.vx;
    g_JetViewMatrix->t[1] = -g_JetCameraPos.vy;
    g_JetViewMatrix->t[2] = -g_JetCameraPos.vz;
    gte_CompMatrix(&g_JetCameraRot, g_JetViewMatrix, g_JetWorldMatrix);
    gte_SetRotMatrix(g_JetWorldMatrix);
    gte_SetTransMatrix(g_JetWorldMatrix);
}

void JetTrackSample(u32 trackPosition, s32 heightOffset, VECTOR* position, SVECTOR* rotation) {
    VECTOR left;
    VECTOR right;
    VECTOR mid;
    VECTOR nextMid;
    VECTOR curMid;
    VECTOR across;
    VECTOR along;
    VECTOR normal;
    VECTOR unit;
    VECTOR dLeft;
    VECTOR dRight;
    SVECTOR* rotCur;
    SVECTOR* rotNext;
    SVECTOR* leftCur;
    SVECTOR* leftNext;
    SVECTOR* rightCur;
    SVECTOR* rightNext;
    s32 seg;
    s32 frac;
    s32 dx;
    s32 dy;
    s32 dz;

    seg = trackPosition >> 16;
    frac = trackPosition & 0xFFFF;
    rotCur = &g_JetTrackRot[seg];
    rotNext = &g_JetTrackRot[seg + 1];
    dx = rotNext->vx - rotCur->vx;
    dy = rotCur->vy - rotNext->vy;
    dz = rotNext->vz - rotCur->vz;
    if (dx > 0x800) {
        dx -= 0x1000;
    }
    if (dy > 0x800) {
        dy -= 0x1000;
    }
    if (dz > 0x800) {
        dz -= 0x1000;
    }
    if (dx < -0x800) {
        dx += 0x1000;
    }
    if (dy < -0x800) {
        dy += 0x1000;
    }
    if (dz < -0x800) {
        dz += 0x1000;
    }
    dx *= frac;
    dy *= frac;
    dz *= frac;
    dx >>= 16;
    dy >>= 16;
    dz >>= 16;

    leftCur = &g_JetTrackLeft[seg];
    leftNext = &g_JetTrackLeft[seg + 1];
    dLeft.vx = (leftNext->vx - leftCur->vx) * frac;
    dLeft.vy = (leftNext->vy - leftCur->vy) * frac;
    dLeft.vz = (leftNext->vz - leftCur->vz) * frac;

    rightCur = &g_JetTrackRight[seg];
    rightNext = &g_JetTrackRight[seg + 1];
    left.vx = leftCur->vx + (dLeft.vx >> 16);
    left.vy = leftCur->vy + (dLeft.vy >> 16);
    left.vz = leftCur->vz + (dLeft.vz >> 16);

    dRight.vx = (rightNext->vx - rightCur->vx) * frac;
    dRight.vy = (rightNext->vy - rightCur->vy) * frac;
    dRight.vz = (rightNext->vz - rightCur->vz) * frac;

    right.vx = rightCur->vx + (dRight.vx >> 16);
    right.vy = rightCur->vy + (dRight.vy >> 16);
    right.vz = rightCur->vz + (dRight.vz >> 16);
    mid.vx = (right.vx + left.vx) >> 1;
    mid.vy = (right.vy + left.vy) >> 1;
    mid.vz = (right.vz + left.vz) >> 1;

    curMid.vx = (rightCur->vx + leftCur->vx) >> 1;
    curMid.vy = (rightCur->vy + leftCur->vy) >> 1;
    curMid.vz = (rightCur->vz + leftCur->vz) >> 1;

    nextMid.vx = (rightNext->vx + leftNext->vx) >> 1;
    nextMid.vy = (rightNext->vy + leftNext->vy) >> 1;
    nextMid.vz = (rightNext->vz + leftNext->vz) >> 1;
    along.vx = nextMid.vx - curMid.vx;
    along.vy = nextMid.vy - curMid.vy;
    along.vz = nextMid.vz - curMid.vz;

    across.vx = right.vx - left.vx;
    across.vy = right.vy - left.vy;
    across.vz = right.vz - left.vz;

    OuterProduct0(&along, &across, &normal);
    VectorNormal(&normal, &unit);

    position->vx = (s16)mid.vx + ((unit.vx * heightOffset) >> 12);
    position->vy = (s16)mid.vy + ((unit.vy * heightOffset) >> 12);
    position->vz = (s16)mid.vz + ((unit.vz * heightOffset) >> 12);

    rotation->vx = rotCur->vx + dx;
    rotation->vy = dy - rotCur->vy;
    rotation->vz = rotCur->vz + dz;
}

static void JetDrawEnergyGauge(void) {
    POLY_G4* poly;
    s16 power;
    s32 top;

    poly = g_JetBufferPtr->prims.g4Cursor;
    power = g_JetShotPower;
    top = 220 - power;
    setXY4(poly, 20, top, 28, top, 20, 220, 28, 220);
    setRGB0(poly, 0x80 - power, power, 0);
    setRGB1(poly, 0x80 - power, power, 0);
    setRGB2(poly, 0x80, 0, 0);
    setRGB3(poly, 0x80, 0, 0);
    SetSemiTrans(poly, 0);
    addPrim(&g_JetBufferPtr->hudOt[1], poly);
    poly++;
    g_JetBufferPtr->prims.g4Cursor = poly;
}

// Show the turning model and the points of the object that was destroyed last, unless it was the UFO. Both blink for
// the last 50 frames.
static void JetDrawScorePopup(JetBuffer* db, s16 modelId, s32 rotationX, s32 rotationY, s32 rotationZ) {
    // Never set: the model has no object, and JetDrawNodeUI does not use it. The original passes a register that holds
    // nothing; NULL or a call without this argument gives other code.
    JetObject* object;

    if (modelId == 0 || modelId == JET_MODEL_UFO) {
        return;
    }
    g_JetPopupNode[0]->model = g_RideModelTable[modelId];
    g_JetPopupRot.vx += rotationX;
    g_JetPopupRot.vy += rotationY;
    g_JetPopupRot.vz += rotationZ;
    if (g_JetPopupVisible == 1) {
        RotMatrix(&g_JetPopupRot, &g_JetPopupNode[0]->m);
        JetDrawNodeUI(db, g_JetPopupNode[0], 0, 0, object);
        JetDrawNumber(g_JetPopupPoints, 220, 160, 0, 0x18);
    }
    g_JetPopupTimer--;
    if (g_JetPopupTimer < 50) {
        if (g_JetPopupVisible == 0) {
            g_JetPopupVisible = 1;
        } else {
            g_JetPopupVisible = 0;
        }
    }
    if (g_JetPopupTimer == 0) {
        g_JetPopupModelId = 0;
    }
}

static void JetDrawNumber(s32 value, s32 x, s32 y, s16 zeroPad, u16 textureV) {
    POLY_FT4* poly;
    JetBuffer* db;
    s32 digit;
    s32 power;
    s32 remain;
    s32 i;
    u16 startX;
    s32 w;
    s32 left;
    u8 leading;

    startX = x;
    power = 1000;
    leading = 1;
    remain = value + 1;
    poly = g_JetBufferPtr->prims.ft4Cursor;
    for (i = 0; i < 4; i++) {
        digit = 0;
        while (remain > power) {
            remain -= power;
            digit++;
        }
        if (digit) {
            leading = 0;
        }
        if (value == 0 && power == 1) {
            leading = 0;
        }
        if (zeroPad == 1 || digit || leading == 0) {
            left = x + i * 14;
            w = i * 14 + 16;
            setXY4(poly, left, y, startX + w, y, left, y + 16, startX + w, y + 16);
            setRGB0(poly, 0x80, 0x80, 0x80);
            setUVWH(poly, digit * 0x10 + 0x30, textureV, 0x10, 0x12);
            poly->tpage = g_JetSpriteTPage[JET_SPRITE_DIGITS];
            poly->clut = g_JetSpriteClut[JET_SPRITE_DIGITS];
            SetSemiTrans(poly, 1);
            db = g_JetBufferPtr;
            addPrim(&db->hudOt[1], poly);
            poly++;
        }
        power /= 10;
    }
    g_JetBufferPtr->prims.ft4Cursor = poly;
}

// Draw one sprite from the HUD sprite table.
static void JetDrawSprite(s16 spriteId, s16 x, s16 y, s16 w, s16 h, u8 u, u8 v, u8 textureWidth, u8 textureHeight,
                          u8 semiTrans) {
    POLY_FT4* poly;

    poly = g_JetBufferPtr->prims.ft4Cursor;
    setXYWH(poly, x, y, w, h);
    setRGB0(poly, 0x80, 0x80, 0x80);
    setUVWH(poly, u, v, textureWidth, textureHeight);
    poly->tpage = g_JetSpriteTPage[spriteId];
    poly->clut = g_JetSpriteClut[spriteId];
    SetSemiTrans(poly, semiTrans);
    addPrim(&g_JetBufferPtr->hudOt[1], poly);
    poly++;
    g_JetBufferPtr->prims.ft4Cursor = poly;
}

static void JetQueueTPageResets(void) {
    POLY_FT4* poly;

    poly = g_JetBufferPtr->prims.ft4Cursor;
    setXY4(poly, 0, 0, 0, 0, 0, 0, 0, 0);
    setRGB0(poly, 0x80, 0x80, 0x80);
    setUV4(poly, 0, 0, 0, 0, 0, 0, 0, 0);
    poly->tpage = g_JetSpriteTPage[JET_SPRITE_TPAGE_RESET];
    poly->clut = g_JetSpriteClut[JET_SPRITE_TPAGE_RESET];
    SetSemiTrans(poly, 0);
    addPrim(&g_JetBufferPtr->ot[LEN(g_JetBufferPtr->ot) - 1], poly);
    poly++;
    setXY4(poly, 0, 0, 0, 0, 0, 0, 0, 0);
    setRGB0(poly, 0x80, 0x80, 0x80);
    setUV4(poly, 0, 0, 0, 0, 0, 0, 0, 0);
    poly->tpage = g_JetSpriteTPage[JET_SPRITE_TPAGE_RESET];
    poly->clut = g_JetSpriteClut[JET_SPRITE_TPAGE_RESET];
    SetSemiTrans(poly, 0);
    addPrim(&g_JetBufferPtr->ot[2], poly);
    poly++;
    g_JetBufferPtr->prims.ft4Cursor = poly;
}

static void JetTrackInit(void);
static void JetDrawListsInit(void);
static void JetLoadAssets(void);

// Put the two matrices into the scratchpad, load the files and build the world. Only the matrices of the scratchpad
// are used: g_JetScratch50 to g_JetScratch64 are never read.
static void JetInitialize(void) {
    s32 i;

    g_JetInitMarker = 0;
    g_JetScratchpad = JET_SCRATCHPAD;
    g_JetScratchBase = JET_SCRATCHPAD;
    g_JetPaused = 0;
    g_JetWorldMatrix = &JET_SCRATCHPAD->worldMatrix;
    g_JetViewMatrix = &JET_SCRATCHPAD->viewMatrix;
    g_JetScratch50 = JET_SCRATCHPAD->area50;
    g_JetScratch58 = JET_SCRATCHPAD->area58;
    g_JetScratch60 = &JET_SCRATCHPAD->area60;
    g_JetScratch64 = &JET_SCRATCHPAD->area64;
    g_JetViewMatrix->m[0][0] = 0x1000;
    g_JetViewMatrix->m[0][1] = 0;
    g_JetViewMatrix->m[0][2] = 0;
    g_JetViewMatrix->m[1][0] = 0;
    g_JetViewMatrix->m[1][1] = 0x1000;
    g_JetViewMatrix->m[1][2] = 0;
    g_JetViewMatrix->m[2][0] = 0;
    g_JetViewMatrix->m[2][1] = 0;
    g_JetViewMatrix->m[2][2] = 0x1000;
    JetBuffersInit();
    JetLoadAssets();
    g_JetInitMarker = 0x99;
    JetDrawListsInit();
    RideNodesInit();
    RideModelsReset();
    JetTrackInit();
    JetObjectsInit();
    RideFrustumInit();
    for (i = 0; i < LEN(g_RideModelTable); i++) {
        g_RideModelTable[i] = RideModelBuild(i);
    }
    g_JetSpeed = 10000;
    g_JetFogNear = 10410;
    g_JetFogFar = 14300;
    g_JetTrackSegment = 0;
    g_JetCameraPathPos = 0;
    g_JetScore = 0;
    g_JetDrawEnabled = 0;
    g_JetExit = 0;
    g_JetPopupModelId = 0;
    g_JetPopupVisible = 0;
    g_JetPopupRot.vx = 0;
    g_JetPopupRot.vy = 0;
    g_JetPopupRot.vz = 0;
    g_JetSfxChannel = 0;
    g_JetInitialVolume0 = AKAO_VOL_MAX;
    g_JetInitialVolume1 = AKAO_VOL_MAX;
    g_JetTrackVolume = 0;
    g_JetLaserVolume = 0;
    g_JetPopupTimer = 0;
}

static void JetSpriteTablesInit(void);

static u32 g_JetXbinWords[2048 / sizeof(u32)]; // XBINADR.BIN, one sector

static void JetLoadAssets(void) {
    s32 i;
    RECT viewport = {0, 0, 320, 200}; // No code reads it, but the function fills it.

    SystemLoadFileBySector(g_JetAssetFiles[0].loc, g_JetAssetFiles[0].len, (u32*)g_JetTexAdr, NULL);
    while (SystemCdromReadChain())
        ;
    SystemLoadFileBySector(g_JetAssetFiles[1].loc, g_JetAssetFiles[1].len, JET_ASSET_ADDR, NULL);
    while (SystemCdromReadChain())
        ;

    JetSpriteTablesInit();

    SystemLoadFileBySector(g_JetAssetFiles[2].loc, g_JetAssetFiles[2].len, g_JetXbinWords, NULL);
    while (SystemCdromReadChain())
        ;
    for (i = 0; i < sizeof(JetXbinAdr) / sizeof(void*); i++) {
        ((void**)&g_JetXbinAdr)[i] = HostPtr(g_JetXbinWords[i]);
    }
    SysCdromStartLoadLzs(g_JetAssetFiles[3].loc, g_JetAssetFiles[3].len, JET_ASSET_ADDR, NULL);
    while (SystemCdromReadChain())
        ;
}

// Upload the nine loaded TIMs and build the sprite tpage/clut tables. The game never draws sprites 2, 3, 4 and 6; 6 is
// the texture of the track, whose numbers JetDrawTrackQuad has itself.
static void JetSpriteTablesInit(void) {
    TIM_IMAGE timimg;
    u32* tims;
    s32 i;
    u32* addr;

    for (i = 0, tims = g_JetTexAdr; i < 9; i++) {
        addr = HostPtr(*tims++);
        RideLoadTim(addr);
        OpenTIM(addr);
        ReadTIM(&timimg);
    }
    g_JetFadeTPage = GetTPage(0, 2, 0x280, 0);
    g_JetFadeClut = GetClut(0, 0x1E0);
    g_JetSpriteTPage[JET_SPRITE_CURSOR] = GetTPage(0, 1, 0x280, 0);
    g_JetSpriteClut[JET_SPRITE_CURSOR] = GetClut(0, 0x1E0);
    g_JetSpriteTPage[JET_SPRITE_BEAM] = GetTPage(1, 1, 0x2C0, 0);
    g_JetSpriteClut[JET_SPRITE_BEAM] = GetClut(0, 0x1E1);
    g_JetSpriteTPage[2] = GetTPage(1, 1, 0x2D0, 0);
    g_JetSpriteClut[2] = GetClut(0, 0x1E1);
    g_JetSpriteTPage[3] = GetTPage(1, 1, 0x2E0, 0);
    g_JetSpriteClut[3] = GetClut(0, 0x1E1);
    g_JetSpriteTPage[4] = GetTPage(0, 1, 0x280, 0x100);
    g_JetSpriteClut[4] = GetClut(0, 0x1FF);
    g_JetSpriteTPage[JET_SPRITE_TPAGE_RESET] = GetTPage(0, 1, 0x280, 0x100);
    g_JetSpriteClut[JET_SPRITE_TPAGE_RESET] = GetClut(0, 0x1FE);
    g_JetSpriteTPage[6] = GetTPage(0, 1, 0x300, 0);
    g_JetSpriteClut[6] = GetClut(0x10, 0x1E0);
    g_JetSpriteTPage[JET_SPRITE_SCORE] = GetTPage(0, 1, 0x240, 0);
    g_JetSpriteClut[JET_SPRITE_SCORE] = GetClut(0x40, 0x1E0);
    g_JetSpriteTPage[JET_SPRITE_DIGITS] = GetTPage(0, 1, 0x240, 0x18);
    g_JetSpriteClut[JET_SPRITE_DIGITS] = GetClut(0x30, 0x1E0);
    g_JetSpriteTPage[JET_SPRITE_PAUSE] = GetTPage(0, 1, 0x240, 0x50);
    g_JetSpriteClut[JET_SPRITE_PAUSE] = GetClut(0x50, 0x1E0);
    g_JetSpriteTPage[JET_SPRITE_SCORE_FRAME] = GetTPage(0, 1, 0x240, 0x30);
    g_JetSpriteClut[JET_SPRITE_SCORE_FRAME] = GetClut(0x20, 0x1E0);
    g_JetSpriteTPage[JET_SPRITE_GAUGE_FRAME] = GetTPage(0, 1, 0x240, 0);
    g_JetSpriteClut[JET_SPRITE_GAUGE_FRAME] = GetClut(0x60, 0x1E0);
}

#include "../ride_tim.inc"

static void JetAudioInit(void) {
    g_AkaoCmd.opcode = AKAO_PLAY_MUSIC;
    g_AkaoCmd.params[0] = g_JetXbinAdr.musicData;
    AkaoExec();
    g_AkaoCmd.opcode = AKAO_VOLUME_SET;
    g_AkaoCmd.params[0] = AKAO_VOL_MAX;
    AkaoExec();
    g_AkaoCmd.opcode = AKAO_SET_ALL_VOL_BALANCE;
    g_AkaoCmd.params[0] = AKAO_VOL_MAX;
    AkaoExec();
    g_AkaoCmd.opcode = AKAO_SET_ALL_PITCH;
    g_AkaoCmd.params[0] = 0;
    AkaoExec();
    g_AkaoCmd.opcode = AKAO_SET_VOL_BALANCE_SLOT0;
    g_AkaoCmd.params[0] = 0;
    AkaoExec();
    g_AkaoCmd.opcode = AKAO_PLAY_SLOT0;
    g_AkaoCmd.params[0] = AKAO_PAN_CENTER;
    g_AkaoCmd.params[1] = SFX_JET_TRACK;
    AkaoExec();
}

#include "../ride_audio.inc"

// Play a sound in slot 1 or 2, always in the one that was not used last.
void JetPlaySfx(s16 soundId) {
    g_JetSfxChannel = (g_JetSfxChannel + 1) & 1;
    if (g_JetSfxChannel == 0) {
        g_AkaoCmd.opcode = AKAO_SET_PITCH_SLOT2;
        g_AkaoCmd.params[0] = 0;
        AkaoExec();
        g_AkaoCmd.opcode = AKAO_PLAY_SLOT2;
        g_AkaoCmd.params[0] = AKAO_PAN_CENTER;
        g_AkaoCmd.params[1] = soundId;
        AkaoExec();
    }
    if (g_JetSfxChannel == 1) {
        g_AkaoCmd.opcode = AKAO_SET_PITCH_SLOT1;
        g_AkaoCmd.params[0] = 0;
        AkaoExec();
        g_AkaoCmd.opcode = AKAO_PLAY_SLOT1;
        g_AkaoCmd.params[0] = AKAO_PAN_CENTER;
        g_AkaoCmd.params[1] = soundId;
        AkaoExec();
    }
}

static void JetUpdateLaserSfx(u8 power) {
    if (g_JetLaserPitch == 0 && power) {
        g_AkaoCmd.opcode = AKAO_PLAY_SLOT3;
        g_AkaoCmd.params[0] = AKAO_PAN_CENTER;
        g_AkaoCmd.params[1] = SFX_JET_LASER;
        AkaoExec();
    }
    if (power) {
        g_JetLaserVolume = power;
        g_AkaoCmd.opcode = AKAO_SET_PITCH_SLOT3;
        g_AkaoCmd.params[0] = power;
        AkaoExec();
        g_JetLaserPitch = power;
    } else {
        g_AkaoCmd.opcode = AKAO_PLAY_SLOT3;
        g_AkaoCmd.params[0] = AKAO_PAN_CENTER;
        g_AkaoCmd.params[1] = SFX_NULL;
        AkaoExec();
        g_JetLaserPitch = 0;
    }
}

static void JetAudioUpdateVolumes(void) {
    g_AkaoCmd.opcode = AKAO_SET_VOL_BALANCE_SLOT0;
    g_AkaoCmd.params[0] = g_JetTrackVolume;
    AkaoExec();
    g_AkaoCmd.opcode = AKAO_SET_VOL_BALANCE_SLOT3;
    g_AkaoCmd.params[0] = g_JetLaserVolume;
    AkaoExec();
}

static void JetTrackInit(void) {
    g_JetInitialOffset.vy = -0x1B76;
    g_JetInitialOffset.vx = 0;
    g_JetInitialOffset.vz = 0xC8;
    g_JetTrackPathLengths = g_JetXbinAdr.trackPathLengths;
    g_JetTrackPathOffsets = g_JetXbinAdr.trackPathOffsets;
    JetTrackPathLoad(0, 3);
    g_JetAimMode = 1;
}

// The slope of the track changes the speed only between these limits.
#define JET_MIN_SPEED 43000
#define JET_MAX_SPEED 120000

// Advance the camera along its path and rebuild the view matrices.
static void JetCameraUpdate(void) {
    VECTOR pos;
    SVECTOR rot;
    SVECTOR camRot;
    s32 step;

    JetTrackSample(g_JetCameraPathPos, JET_CAMERA_HEIGHT, &pos, &rot);
    g_JetCameraPathPos += g_JetSpeed;
    g_JetCameraPosCopy.vx = pos.vx;
    g_JetCameraPosCopy.vy = pos.vy;
    g_JetCameraPosCopy.vz = pos.vz;
    if (rot.vx < 0) {
        rot.vx += 0x1000;
    }
    g_JetCameraRoll.vz = -rot.vz;
    step = rsin(rot.vx) / 15;
    if (step > 0) {
        if (g_JetSpeed > JET_MIN_SPEED) {
            g_JetSpeed -= step;
        }
    }
    if (step < 0) {
        if (g_JetSpeed < JET_MAX_SPEED) {
            g_JetSpeed -= step;
        }
    }
    g_JetCameraPos.vx = pos.vx;
    g_JetCameraPos.vy = pos.vy;
    g_JetCameraPos.vz = pos.vz;
    camRot.vx = -rot.vx;
    camRot.vy = -rot.vy;
    camRot.vz = 0;
    RotMatrix(&camRot, &g_JetCameraRot);
    RotMatrix(&g_JetCameraRoll, &g_JetCameraRollMatrix);
    CompMatrix(&g_JetCameraRollMatrix, &g_JetCameraRot, &g_JetCameraRot);
}

// The callers pass 0 or 3 for the unused parameter.
static void JetTrackPathLoad(s32 pathIndex, s32 unused) {
    s32 offset;
    u8* base;

    offset = g_JetTrackPathOffsets[pathIndex & 0xFF];
    base = g_JetXbinAdr.trackPaths;
    g_JetTrackPath = (SVECTOR*)(base + offset);
    g_JetTrackPathLength = *g_JetTrackPathLengths;
}

// Empty in the game, and nothing calls it.
static void JetUnusedHook(void) {}

// Read the pad: move the cursor, fire and pause. The debug mode, g_JetAimMode 0, changes the speed instead, and the fog
// distances and g_JetDebugOffset without any effect, because MINI_Jet sets the fog only once. Nothing turns it on.
static void JetInputUpdate(void) {
    u32 pad;

    pad = RIDE_READ_PADS();
    if (g_JetPaused == 0) {
        g_JetPadDir = 0;
        g_JetInputReset = 0;
        RIDE_SET_PAD_DIR(g_JetPadDir, pad);
        if (g_JetAimMode == 1) {
            if (pad & PAD_DOWN) {
                g_JetCursorY += 5;
            }
            if (pad & PAD_UP) {
                g_JetCursorY -= 5;
            }
            if (pad & PAD_LEFT) {
                g_JetCursorX -= 5;
            }
            if (pad & PAD_RIGHT) {
                g_JetCursorX += 5;
            }
            g_JetFiring = 0;
            if (pad & PAD_CIRCLE) {
                JetUpdateLaserSfx(g_JetShotPower);
                if (g_JetShotPower >= 9) {
                    g_JetShotPower--;
                }
                if (g_JetShotRepeatCounter == 0) {
                    g_JetShotRepeatCounter = 1;
                    g_JetFiring = 1;
                    g_JetBeamScroll = (u8)(g_JetBeamScroll + 3) % 15;
                } else {
                    g_JetShotRepeatCounter--;
                }
            } else {
                JetUpdateLaserSfx(0);
                if (g_JetShotPower < 128) {
                    g_JetShotPower++;
                }
            }
            if (g_JetCursorX > 320) {
                g_JetCursorX = 320;
            }
            if (g_JetCursorX < 0) {
                g_JetCursorX = 0;
            }
            if (g_JetCursorY > 240) {
                g_JetCursorY = 240;
            }
            if (g_JetCursorY < 0) {
                g_JetCursorY = 0;
            }
        }
        if (g_JetAimMode == 0) {
            if (pad & PAD_DOWN) {
                g_JetFogFar -= 10;
            }
            if (pad & PAD_UP) {
                g_JetFogFar += 10;
            }
            if (pad & PAD_LEFT) {
                g_JetFogNear -= 10;
            }
            if (pad & PAD_RIGHT) {
                g_JetFogNear += 10;
            }
            if (pad & PAD_CROSS) {
                g_JetDebugOffset.vz -= 100;
            }
            if (pad & PAD_TRIANGLE) {
                g_JetDebugOffset.vz += 100;
            }
            if (pad & PAD_SQUARE) {
                g_JetDebugOffset.vx -= 100;
            }
            if (pad & PAD_CIRCLE) {
                g_JetDebugOffset.vx += 100;
            }
            if (pad & PAD_R1) {
                g_JetDebugOffset.vy -= 100;
            }
            if (pad & PAD_R2) {
                g_JetDebugOffset.vy += 100;
            }
            if (pad & PAD_L1) {
                g_JetSpeed += 1024;
            }
            if (pad & PAD_L2) {
                if (g_JetSpeed >= 1024) {
                    g_JetSpeed -= 1024;
                }
            }
            if (pad & PAD_START) {
                g_JetSpeed = 0;
            }
        }
    }
    if (pad & PAD_START) {
        g_JetStartHeldFrames++;
    } else {
        g_JetStartHeldFrames = 0;
    }
    if (g_JetStartHeldFrames == 1) {
        if (g_JetPaused == 1) {
            g_JetPaused = 0;
        } else {
            g_JetPaused = 1;
        }
        JetPlaySfx(SFX_BUTTON);
    }
}

// Empty both draw lists and go to the start of their changes along the track.
static void JetDrawListsInit(void) {
    JetListLink* list;
    s32 i;

    g_JetTrackListsPos = 0xFFFE;
    g_JetTrackListsPrevPos = 0;
    g_JetTriangleAddCursor = g_JetXbinAdr.triangleAdds;
    g_JetTriangleRemoveCursor = g_JetXbinAdr.triangleRemoves;
    g_JetTrackAddCursor = g_JetXbinAdr.trackAdds;
    g_JetTrackRemoveCursor = g_JetXbinAdr.trackRemoves;
    list = g_JetTriangleLinks;
    for (i = 0; i < LEN(g_JetTriangleLinks); i++) {
        list[i].prev = JET_LIST_END;
        list[i].next = JET_LIST_END;
    }
    g_JetTriangleListCount = 0;
    list = g_JetTrackLinks;
    for (i = 0; i < LEN(g_JetTrackLinks); i++) {
        list[i].prev = JET_LIST_END;
        list[i].next = JET_LIST_END;
    }
    g_JetTrackListCount = 0;
    g_JetInitialTrackSegmentPending = 1;
}

static void JetTriangleListAppend(u16 triangleId);
static void JetTriangleListRemove(u16 triangleId);
static void JetTrackListAppend(u16 trackId);
static void JetTrackListRemove(u16 trackId);

// Unused: JetTrackListsAdvance and JetTrackListsClean in one pass.
static void JetTrackListsAdvanceAndClean(s32 advance) {
    u32 prev;
    u32 next;
    u32 steps;
    u32 i;
    u32 id;

    g_JetTrackListsPrevPos = g_JetTrackListsPos;
    g_JetTrackListsPos = g_JetTrackListsPrevPos + advance;
    prev = JET_TRACK_SEGMENT(g_JetTrackListsPrevPos);
    next = JET_TRACK_SEGMENT(g_JetTrackListsPos);
    steps = next - prev;
    g_JetTrackSegment = g_JetTrackSegment + steps;
    for (i = 0; i < steps + g_JetInitialTrackSegmentPending; i++) {
        while (1) {
            id = *g_JetTriangleAddCursor++;
            if (id == JET_LIST_END) {
                break;
            }
            JetTriangleListAppend(id);
        }
        while (1) {
            id = *g_JetTriangleRemoveCursor++;
            if (id == JET_LIST_END) {
                break;
            }
            JetTriangleListRemove(id);
        }
    }
    for (i = 0; i < steps; i++) {
        while (1) {
            id = *g_JetTrackAddCursor++;
            if (id == JET_LIST_END) {
                break;
            }
            JetTrackListAppend(id);
        }
        while (1) {
            id = *g_JetTrackRemoveCursor++;
            if (id == JET_LIST_END) {
                break;
            }
            JetTrackListRemove(id);
        }
    }
    if (g_JetInitialTrackSegmentPending == 1) {
        g_JetInitialTrackSegmentPending = 0;
    }
}

static void JetTrackListsAdvance(s32 speed) {
    u32 prev;
    u32 next;
    u32 i;
    u32 id;

    g_JetTrackListsPrevPos = g_JetTrackListsPos;
    g_JetTrackListsPos = g_JetTrackListsPrevPos + speed;
    prev = JET_TRACK_SEGMENT(g_JetTrackListsPrevPos);
    next = JET_TRACK_SEGMENT(g_JetTrackListsPos);
    g_JetTrackSegmentsCrossed = next - prev;
    g_JetTrackSegment = g_JetTrackSegment + g_JetTrackSegmentsCrossed;
    for (i = 0; i < g_JetTrackSegmentsCrossed + g_JetInitialTrackSegmentPending; i++) {
        while (1) {
            id = *g_JetTriangleAddCursor++;
            if (id == JET_LIST_END) {
                break;
            }
            JetTriangleListAppend(id);
        }
    }
    for (i = 0; i < g_JetTrackSegmentsCrossed; i++) {
        while (1) {
            id = *g_JetTrackAddCursor++;
            if (id == JET_LIST_END) {
                break;
            }
            JetTrackListAppend(id);
        }
    }
}

// The speed is not used: JetTrackListsAdvance has counted the segments.
static void JetTrackListsClean(s32 speed) {
    u32 i;
    u32 id;

    for (i = 0; i < g_JetTrackSegmentsCrossed + g_JetInitialTrackSegmentPending; i++) {
        while (1) {
            id = *g_JetTriangleRemoveCursor++;
            if (id == JET_LIST_END) {
                break;
            }
            JetTriangleListRemove(id);
        }
    }
    for (i = 0; i < g_JetTrackSegmentsCrossed; i++) {
        while (1) {
            id = *g_JetTrackRemoveCursor++;
            if (id == JET_LIST_END) {
                break;
            }
            JetTrackListRemove(id);
        }
    }
    if (g_JetInitialTrackSegmentPending == 1) {
        g_JetInitialTrackSegmentPending = 0;
    }
}

static void JetTriangleListAppend(u16 triangleId) {
    u16 prev;
    u16 next;

    // Not used: JetTriangleListRemove begins with the same two lines.
    prev = g_JetTriangleLinks[triangleId].prev;
    next = g_JetTriangleLinks[triangleId].next;
    if (g_JetTriangleListCount == 0) {
        g_JetTriangleListHead = triangleId;
        g_JetTriangleListTail = triangleId;
        g_JetTriangleListCount = 1;
    } else {
        g_JetTriangleLinks[triangleId].prev = g_JetTriangleListTail;
        g_JetTriangleLinks[g_JetTriangleListTail].next = triangleId;
        g_JetTriangleListTail = triangleId;
        g_JetTriangleListCount++;
    }
}

static void JetTriangleListRemove(u16 triangleId) {
    u16 prev;
    u16 next;

    prev = g_JetTriangleLinks[triangleId].prev;
    next = g_JetTriangleLinks[triangleId].next;
    if (prev != JET_LIST_END) {
        g_JetTriangleLinks[prev].next = next;
    } else {
        g_JetTriangleListHead = next;
    }
    if (next != JET_LIST_END) {
        g_JetTriangleLinks[next].prev = prev;
    } else {
        g_JetTriangleListTail = prev;
    }
    g_JetTriangleLinks[triangleId].prev = JET_LIST_END;
    g_JetTriangleLinks[triangleId].next = JET_LIST_END;
    g_JetTriangleListCount--;
}

static void JetTrackListAppend(u16 trackId) {
    if (g_JetTrackListCount == 0) {
        g_JetTrackLinks[trackId].prev = JET_LIST_END;
        g_JetTrackLinks[trackId].next = JET_LIST_END;
        g_JetTrackListHead = trackId;
        g_JetTrackListTail = trackId;
        g_JetTrackListCount = 1;
    } else {
        g_JetTrackLinks[trackId].prev = g_JetTrackListTail;
        g_JetTrackLinks[trackId].next = JET_LIST_END;
        g_JetTrackLinks[g_JetTrackListTail].next = trackId;
        g_JetTrackListTail = trackId;
        g_JetTrackListCount++;
    }
}

static void JetTrackListRemove(u16 trackId) {
    u16 prev;
    u16 next;

    prev = g_JetTrackLinks[trackId].prev;
    next = g_JetTrackLinks[trackId].next;
    if (prev != JET_LIST_END) {
        g_JetTrackLinks[prev].next = next;
    } else {
        g_JetTrackListHead = next;
    }
    if (next != JET_LIST_END) {
        g_JetTrackLinks[next].prev = prev;
    } else {
        g_JetTrackListTail = prev;
    }
    g_JetTrackListCount--;
}
