//! PSYQ=3.3
#include "align.h"
#include <string.h>

typedef struct {
    /* 0x00 */ MATRIX view;
    /* 0x20 */ s32 pad20;
    /* 0x24 */ s16 screenDist;
} CondorCamera;

#define CONDOR_CAMERA ((CondorCamera*)PSX_RAM(0x8018FF80))

#define g_CondorFileOffsets ((s32*)CONDOR_FILE) // the table at the start of the file

// The parts of the stage file.
enum CondorStagePart { CONDOR_STAGE_CAMERA = 0, CONDOR_STAGE_GROUND = 2, CONDOR_STAGE_SHAPES = 3 };

// The parts of the screen file. The offsets before them belong to the sounds.
enum CondorScreenPart {
    CONDOR_SCREEN_FRAMES = 5,
    CONDOR_SCREEN_PANELS = 6,
    CONDOR_SCREEN_EXPLOSIONS = 7,
    CONDOR_SCREEN_TEXTS = 8,
    CONDOR_SCREEN_DIGITS = 9,
    CONDOR_SCREEN_MORE_TEXTS = 10,
    CONDOR_SCREEN_UNIT_DESCS = 11
};

// Extends the sign of a half-word by hand and moves it so that the map has no numbers below 0.
static inline s32 CondorMapCoord(s16 v) {
    s32 w;

    if (v & 0x8000) {
        w = (s16)(v | 0xFFFF0000);
    } else {
        w = v;
    }
    return w + CONDOR_NAV_BIAS;
}

static inline s32 CondorMin3(s16 a, s16 b, s16 c) {
    s32 r;

    if (a <= b) {
        if (a <= c) {
            r = a;
        } else {
            r = c;
        }
    } else {
        if (b <= c) {
            r = b;
        } else {
            r = c;
        }
    }
    return r;
}

static inline s32 CondorMax3(s16 a, s16 b, s16 c) {
    s32 r;

    if (a >= b) {
        if (a >= c) {
            r = a;
        } else {
            r = c;
        }
    } else {
        if (b >= c) {
            r = b;
        } else {
            r = c;
        }
    }
    return r;
}

// The box around a triangle on the map. The original clears the two short vectors, as CondorDrawUnits does, and never
// loads them; of the other unused variables only the size of the frame is known.
void CondorSetNavBounds(CondorNavTri* tri) {
    MATRIX unusedMatrix[2];
    VECTOR unusedVector;
    SVECTOR angle;
    SVECTOR offset;
    s32 unused[10];
    s16 a;
    s16 b;
    s16 c;

    setVector(&angle, 0, 0, 0);
    setVector(&offset, 0, 0, 0);
    a = CondorMapCoord(tri->corners[0].vx);
    b = CondorMapCoord(tri->corners[1].vx);
    c = CondorMapCoord(tri->corners[2].vx);
    tri->minX = CondorMin3(a, b, c);
    tri->maxX = CondorMax3(a, b, c);
    a = CondorMapCoord(tri->corners[0].vy);
    b = CondorMapCoord(tri->corners[1].vy);
    c = CondorMapCoord(tri->corners[2].vy);
    tri->minY = CondorMin3(a, b, c);
    tri->maxY = CondorMax3(a, b, c);
    tri->angleX = 0x100;
    tri->angleZ = 0;
}

#define SWAP_BYTES(v) ((((v) >> 8) & 0xFF) | (v) << 8)

// Turns the triangles of the file around and works out where their corners are on the map.
void CondorLoadNav(CondorNavFile* file, CondorNav* nav) {
    CondorNavTri* tri;
    LINE_F4* line;
    LINE_F4* line2;
    CondorFileTri* in;
    s32 sxy;
    s32 p;
    s32 flag;
    s16 i;
    u16 neighbor;

    g_CondorCamX = 0x60;
    g_CondorCamY = 0x198;
    tri = nav->tris;
    line = nav->lines[0];
    line2 = nav->lines[1];
    g_CondorNavTriCount = file->countLow + (file->countHigh << 8);
    in = file->tris;
    for (i = 0; i < g_CondorNavTriCount; i++) {
        SetLineF4(line);
        SetShadeTex(line, 1);
        CondorCopyFileVec(&tri->normal, &in->normal);
        CondorCopyFileVec(&tri->verts[0], &in->verts[0]);
        CondorCopyFileVec(&tri->verts[1], &in->verts[1]);
        CondorCopyFileVec(&tri->verts[2], &in->verts[2]);
        tri->normal.vy = in->normal.z;
        tri->verts[0].vy = in->verts[0].z;
        tri->verts[1].vy = in->verts[1].z;
        tri->verts[2].vy = in->verts[2].z;
        tri->normal.vz = -in->normal.y;
        tri->verts[0].vz = -in->verts[0].y;
        tri->verts[1].vz = -in->verts[1].y;
        tri->verts[2].vz = -in->verts[2].y;
        RotTransPers(&tri->verts[0], &sxy, &p, &flag);
        tri->corners[0].vx = sxy - g_CondorBgTrans.vx - CONDOR_GEOM_X;
        tri->corners[0].vy = (sxy >> 16) - g_CondorBgTrans.vy - CONDOR_GEOM_Y;
        RotTransPers(&tri->verts[1], &sxy, &p, &flag);
        tri->corners[1].vx = sxy - g_CondorBgTrans.vx - CONDOR_GEOM_X;
        tri->corners[1].vy = (sxy >> 16) - g_CondorBgTrans.vy - CONDOR_GEOM_Y;
        RotTransPers(&tri->verts[2], &sxy, &p, &flag);
        tri->corners[2].vx = sxy - g_CondorBgTrans.vx - CONDOR_GEOM_X;
        tri->corners[2].vy = (sxy >> 16) - g_CondorBgTrans.vy - CONDOR_GEOM_Y;
        tri->neighbors[0] = in->neighbors[0];
        tri->neighbors[1] = in->neighbors[1];
        tri->neighbors[2] = in->neighbors[2];
        neighbor = tri->neighbors[0];
        tri->neighbors[0] = SWAP_BYTES(neighbor);
        neighbor = tri->neighbors[1];
        tri->neighbors[1] = SWAP_BYTES(neighbor);
        neighbor = tri->neighbors[2];
        tri->neighbors[2] = SWAP_BYTES(neighbor);
        CondorSetNavBounds(tri);
        setRGB0(line, 128, 0, 0);
        *line2 = *line;
        line2++;
        tri++;
        in++;
        line++;
    }
}

// The start of a part of the file, whose offsets are at its beginning.
static inline u8* CondorFilePart(s32 offset) { return (u8*)(CondorAlign(offset) + CONDOR_FILE); }

// Loads the pictures and the sounds, and sets up the camera.
void CondorLoadStageAssets(s32 x, s32 y, s32 one) {
    g_CondorPadHeld = 0;
    InitGeom();
    SetGeomOffset(x, y);
    CondorLoadFileLzs(CONDOR_FILE_STAGE, 0x80, (u32*)CONDOR_FILE);
    memmove((u8*)CONDOR_CAMERA, CondorFilePart(g_CondorFileOffsets[CONDOR_STAGE_CAMERA]), 0x80);
    g_CondorViewMatrix = CONDOR_CAMERA->view;
    g_CondorScreenDist = CONDOR_CAMERA->screenDist;
    SetGeomScreen(g_CondorScreenDist);
    SetRotMatrix(&g_CondorViewMatrix);
    SetTransMatrix(&g_CondorViewMatrix);
    setVector(&g_CondorViewAngle, 0x46, 0, 0);
    setVector(&g_CondorBgTrans, 0, 0, 0);
    RotMatrix(&g_CondorViewAngle, &g_CondorMapMatrix);
    TransMatrix(&g_CondorMapMatrix, &g_CondorBgTrans);
    MulMatrix2(&g_CondorMapMatrix, &g_CondorViewMatrix);
    SetRotMatrix(&g_CondorViewMatrix);
    SetTransMatrix(&g_CondorViewMatrix);
    CondorLoadMapVram(CONDOR_MAP_VRAM_X, 0, 0, CONDOR_MAP_CLUT_Y);
    CondorLoadFileLzs(CONDOR_FILE_SCREEN, 0x40000, (u32*)CONDOR_FILE);
    memmove((u8*)CONDOR_SOUNDS, (u8*)CONDOR_FILE, 0x8000);
    CondorLoadTimImage(g_CondorFileOffsets[CONDOR_SCREEN_FRAMES], CONDOR_FRAMES_VRAM_X, 0, CONDOR_FRAMES_VRAM_X,
                       CONDOR_UI_CLUT_Y);
    CondorLoadTimImage(g_CondorFileOffsets[CONDOR_SCREEN_PANELS], CONDOR_PANELS_VRAM_X, 0, CONDOR_PANELS_VRAM_X,
                       CONDOR_UI_CLUT_Y);
    CondorLoadTimImage(g_CondorFileOffsets[CONDOR_SCREEN_EXPLOSIONS], CONDOR_FX_VRAM_X, 0, CONDOR_FX_VRAM_X,
                       CONDOR_UI_CLUT_Y);
    memmove((u8*)CONDOR_TEXT_FILE, CondorFilePart(g_CondorFileOffsets[CONDOR_SCREEN_TEXTS]), 0x8000);
    memmove((u8*)CONDOR_DIGIT_FILE, CondorFilePart(g_CondorFileOffsets[CONDOR_SCREEN_DIGITS]), 0x8000);
    memmove((u8*)CONDOR_MORE_TEXT_FILE, CondorFilePart(g_CondorFileOffsets[CONDOR_SCREEN_MORE_TEXTS]), 0x8000);
    memmove((u8*)CONDOR_UNIT_DESC_FILE, CondorFilePart(g_CondorFileOffsets[CONDOR_SCREEN_UNIT_DESCS]), 0x8000);
}

#ifdef CONDOR_WIDE_TEXT
// Uploads the "Yes / No" confirmation prompt below the unit name slot.
static inline void CondorUploadYesNo(void) {
    s32 row;
    s32 col;
    s32 out;
    s32 text;

    out = 0;
    text = CONDOR_TEXT_YES_NO;
    for (row = 0; row < 16; row++) {
        for (col = 0; col < 11; col++) {
            g_CondorImage[out++] = CONDOR_TEXTS[text][row][col];
        }
    }
    setRECT(&g_CondorNameRect, CONDOR_FRAMES_VRAM_X + 0x2A, 19, 22, 16);
    LoadImage(&g_CondorNameRect, g_CondorImage);
    DrawSync(0);
}
#endif

// Loads the units, the ground and the models of the units.
void CondorInitStageUnits(void) {
    // The height of the arrow over each kind of unit
    u8 tops[24] = {
        [CONDOR_FIGHTER] = 40,
        [CONDOR_ATTACKER] = 40,
        [CONDOR_DEFENDER] = 44,
        [CONDOR_SHOOTER] = 40,
        [CONDOR_STONER] = 20,
        [CONDOR_TRISTONER] = 28,
        [CONDOR_CATAPULT] = 44,
        [CONDOR_FIRE_CATAPULT] = 44,
        [CONDOR_REPAIRER] = 40,
        [CONDOR_WORKER] = 40, 20, 20,
        [CONDOR_COMMANDER] = 48,
        [CONDOR_WYVERN] = 38,
        [CONDOR_BEAST] = 30,
        [CONDOR_BARBARIAN] = 40, 20, 20, 20, 20,
    };
    u32 i;

    for (i = 0; i < LEN(g_CondorUnitTops); i++) {
        g_CondorUnitTops[i] = tops[i];
    }
    CondorLoadFile(CONDOR_FILE_DATA, 0x10000, (u32*)CONDOR_DATA);
    CondorLoadFileLzs(CONDOR_FILE_STAGE, 0x40000, (u32*)CONDOR_FILE);
    CondorLoadNav((CondorNavFile*)CondorFilePart(g_CondorFileOffsets[CONDOR_STAGE_GROUND]), &g_CondorNav);
    memmove((u8*)CONDOR_FILE, CondorFilePart(g_CondorFileOffsets[CONDOR_STAGE_SHAPES]), 0x40000);
#ifdef CONDOR_WIDE_TEXT
    CondorUploadYesNo();
#endif
}

s32 CondorLoadTimImage(u32 offset, s32 x, s32 y, s32 clutX, s32 clutY) {
    TIM_IMAGE tim;
    s32 size;

    OpenTIM((u32*)(CONDOR_FILE + ((offset >> 2) << 2)));
    ReadTIM(&tim);
    size = 0;

    if (tim.paddr != NULL) {
        setRECT(&g_CondorUploadRect, x, y, tim.prect->w, tim.prect->h);
        LoadImage(&g_CondorUploadRect, tim.paddr);
        size = tim.prect->w | (tim.prect->h << 16);
    }

    if (tim.caddr != NULL) {
        setRECT(&g_CondorUploadRect, clutX, clutY, tim.crect->w, tim.crect->h);
        LoadImage(&g_CondorUploadRect, tim.caddr);
    }

    DrawSync(0);
    return size;
}

s32 CondorLoadMapVram(s32 x, s32 y, s32 clutX, s32 clutY) {
    TIM_IMAGE unused; // the frame of the original has room for one, as in CondorLoadTimImage

    CondorLoadFileLzs(CONDOR_FILE_MAP_TOP, 0x48000, (u32*)CONDOR_FILE);

    setRECT(&g_CondorUploadRect, clutX, clutY, 0x100, 1);
    LoadImage(&g_CondorUploadRect, (u32*)(CONDOR_FILE + CONDOR_CLUT));
    DrawSync(0);

    setRECT(&g_CondorUploadRect, clutX, clutY + CONDOR_MAP_CLUT_COPY_Y - CONDOR_MAP_CLUT_Y, 0x100, 1);
    LoadImage(&g_CondorUploadRect, (u32*)(CONDOR_FILE + CONDOR_CLUT));
    DrawSync(0);

    setRECT(&g_CondorUploadRect, x, y, 0x100, 0x200);
    LoadImage(&g_CondorUploadRect, (u32*)(CONDOR_FILE + CONDOR_PIXELS));
    DrawSync(0);

    CondorLoadFileLzs(CONDOR_FILE_MAP_BOTTOM, 0x48000, (u32*)CONDOR_FILE);

    setRECT(&g_CondorUploadRect, x + 0x100, y, 0x100, 0x200);
    LoadImage(&g_CondorUploadRect, (u32*)CONDOR_FILE);
    DrawSync(0);

    CondorLoadFileLzs(CONDOR_FILE_HELP, 0x130000, (u32*)CONDOR_HELP_PICTURE);

    setRECT(&g_CondorUploadRect, 0, CONDOR_MAP_CLUT_Y + 1, 0x100, 1);
    LoadImage(&g_CondorUploadRect, (u32*)(CONDOR_HELP_PICTURE + CONDOR_CLUT));
    DrawSync(0);

    return 0;
}

// Reads a file and waits for it. The size is not used. The original adds 1 to the address of the row for its second
// number: two indexes, a struct or a pointer to the row give other code.
void CondorLoadFile(s32 index, s32 size, u32* dst) {
    SystemLoadFileBySector(*g_CondorFiles[index], *(g_CondorFiles[index] + 1), dst, CondorFileLoaded);
    while (SystemCdromReadChain() != 0) {
    }
}

// The same for a packed file.
void CondorLoadFileLzs(s32 index, s32 size, u32* dst) {
    SysCdromStartLoadLzs(*g_CondorFiles[index], *(g_CondorFiles[index] + 1), dst, CondorFileLoaded);
    while (SystemCdromReadChain() != 0) {
    }
}
