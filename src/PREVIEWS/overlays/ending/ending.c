//! PSYQ=3.3 CC1=2.6.3

#include <game.h>
#include "main/cd.h"
#include <libgpu.h>
#include <libcd.h>
#include <libspu.h>
#include <inline_o.h>
#ifndef RETAIL_ENDING_FILES
#include "disc_files.h"
#endif

#ifndef RETAIL_ENDING
#define FILE_BUFFER PSX_RAM(0x80100000)
#define TIM_BUFFER PSX_RAM(0x800E0000)
#define MOVIE_BUFFER PSX_RAM(0x80180000)
#define ROLL_X 24
#define ROLL_TOP -200
#endif
#define PRIM_BUFFER g_HostPacketPool

#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 240

#define SPRITE_TASK_ID 4
#define SPRITE_TASK_PRIO 0x80

// The staff roll scrolls between two black bars.
#define ROLL_BAR_HEIGHT 40
#define ROLL_BOTTOM 200

enum {
    ENDING_NODE_SENTINEL = 1,
    ENDING_NODE_NEW = 2,
    ENDING_NODE_RUNNING = 4,
    ENDING_NODE_PAUSED = 8,
    ENDING_NODE_DEAD = 0x10,
};

enum {
    ENDING_SPR_ACTIVE = 1,
    ENDING_SPR_ANIMATED = 2,
    ENDING_SPR_LOOPING = 4,
    ENDING_SPR_FADING = 8,
    ENDING_SPR_MOVING = 0x10,
    ENDING_SPR_ADD = 0x2000,
    ENDING_SPR_SUBTRACT = 0x4000,
    ENDING_SPR_BLEND_MASK = ENDING_SPR_ADD | ENDING_SPR_SUBTRACT,
    ENDING_SPR_SEMITRANS = 0x8000,
};

typedef struct EndingNode {
    struct EndingNode* prev;
    struct EndingNode* next;
    void (*fn)(struct EndingNode*);
    u16 id;
    u8 state;
    u8 prio;
} EndingNode;

typedef struct EndingObj {
    struct EndingObj* parent;
    struct EndingObj* child;
    MATRIX mtx;
    VECTOR scale;
    SVECTOR rot;
    SVECTOR pos;
} EndingObj;

typedef struct {
    EndingObj obj;
    s32 pad;
} EndingBody;

// Followed by the frame headers and the part lists (see SysGetSpriteFrame)
typedef struct {
    u16 numFrames;
    u16 numPartLists;
    s32 partLists[1]; // offsets from the start of the animation
} EndingAnim;

typedef struct {
    u16 flags;
    s16 timer; // frames until the end of the fade
    s16 speed; // 4096 is a pixel per frame
    u16 delay;
    u16 frame;
    u16 pad0;
    EndingAnim* anim;
    u8 r;
    u8 g;
    u8 b;
    u8 pad1;
    u8 dr;
    u8 dg;
    u8 db;
    u8 pad2;
    u8 targetR;
    u8 targetG;
    u8 targetB;
    u8 pad3;
    EndingBody body;
    VECTOR fixedPos; // 20.12
    VECTOR target;
} EndingSprite;

typedef struct {
    u8 pad0;
    u8 delay;
    u16 partList;
    u16 originY;
    u16 originX;
} EndingFrameHeader;

typedef struct {
    u8 x;
    u8 y;
    u8 u;
    u8 v;
    u16 w;
    u16 h;
    u16 tpage;
    u16 clut;
} EndingFramePart;

#include "script.h"

s16 g_EndingIntroCredits[] = {
#include "script_intro.inc"
};
#ifdef RETAIL_ENDING
#include "../../../retail/ending/credits.inc"
#else
s16 g_EndingCreditsScript[] = {
#include "script_credits.inc"
};
#endif
s32 g_EndingOpcodeFirstRun = 1;
s32 g_EndingScriptContinue = 0;
#ifndef ENDING_FILE
#define ENDING_FILE(name) DISC_FILE(name)
#endif
s32 g_EndingFiles[6] = {
    ENDING_FILE(MOVIE_STAFF),
    ENDING_FILE(MOVIE_STAFF2),
    ENDING_FILE(MOVIE_OPENING),
};
s32 g_EndingWaitFrames = 0;
#ifdef RETAIL_ENDING
#include "../../../retail/ending/star_data.inc"
#endif
extern s32 (*g_EndingOpcodeHandlers[])(void);
OT_TYPE g_EndingFadeOutOT[2];
TILE g_EndingFadeOutTile[2];
DR_MODE g_EndingFadeOutDrMode[2];
u8 g_EndingUnused[80]; // never used, only takes up space
void* g_EndingMovieBuffer;
s16* g_EndingScriptPc;
EndingSprite g_EndingSprites[32];
EndingNode g_EndingNode4;
TILE g_EndingRollBarTop[2];
TILE g_EndingRollBarBottom[2];
DRAWENV g_EndingDrawEnvs[2];
DISPENV g_EndingDispEnvs[2];
u32 g_EndingPad0KeysUp;
u32 g_EndingPad1KeysUp;
EndingNode g_EndingNode0;
EndingNode g_EndingNode1;
OT_TYPE* g_EndingCurOT;
u32 g_EndingPad0KeysPressed;
u32 g_EndingPad1KeysPressed;
u32 g_EndingPad0Keys;
u32 g_EndingPad1Keys;
void* g_EndingNextPrim;
OT_TYPE g_EndingOT[2];
s32 g_EndingDbIndex;
s32 g_EndingVSyncMode;
s32 g_EndingInProgress;

void SetGameResolution(s32 w, s32 h, s32 dist, u8 r, u8 g, u8 b);
s32 StartFrame(s32 sync);
static void EndingInitNodes(void);
static void EndingInitScriptPc(s16* script);
static void EndingExecuteScript(void);
static void EndingRunNodes(void);

void ENDING_Loop(s32 isEndCredits) {
    u8 unused[0x100];
    RECT rect;
    s16 col;
    TILE* tile;
    s32 h = 480;

    while (1) {
        SetGameResolution(SCREEN_WIDTH, SCREEN_HEIGHT, 512, 0, 0, 0);
        if (isEndCredits) {
            rect.x = 0;
            rect.y = 0;
            rect.w = 960;
            rect.h = h;
        } else {
            rect.x = 0;
            rect.y = 0;
            rect.w = h;
            rect.h = h;
        }
        ClearImage(&rect, 0, 0, 0);
        while (DrawSync(1)) {
        }
        EndingInitNodes();
        g_EndingVSyncMode = 0;
        g_EndingNextPrim = (void*)PRIM_BUFFER;
        if (isEndCredits) {
            EndingInitScriptPc(g_EndingCreditsScript);
        } else {
            EndingInitScriptPc(g_EndingIntroCredits);
        }
        g_EndingInProgress = 1;
        while (g_EndingInProgress) {
            VSync(1);
            DrawSync(0);
            VSync(1);
            g_EndingDbIndex = StartFrame(g_EndingVSyncMode);
            if (g_EndingDbIndex != 0) {
                g_EndingNextPrim = (void*)PRIM_BUFFER;
            }
            rect.x = g_CurrentDrawEnv->clip.x;
            rect.y = g_CurrentDrawEnv->clip.y;
            if (g_CurrentDispEnv->isrgb24 == 0) {
                rect.w = g_CurrentDrawEnv->clip.w;
            } else {
                rect.w = g_CurrentDrawEnv->clip.w * 3 / 2;
            }
            rect.h = g_CurrentDrawEnv->clip.h;
            ClearImage(&rect, 0, 0, 0);
            DrawSync(0);
            VSync(1);
            if (SystemCdromReadChain() == CDOP_MOVIE_READY) {
                SysMovieStartPlay();
            }
            ClearOTagR(&g_EndingOT[g_EndingDbIndex], 1);
            g_EndingCurOT = &g_EndingOT[g_EndingDbIndex];
            EndingExecuteScript();
            EndingRunNodes();
            DrawOTag(&g_EndingOT[g_EndingDbIndex]);
            VSync(1);
            if (!isEndCredits) {
                if (g_EndingPad0KeysPressed &
                    (PAD_START | PAD_SELECT | PAD_TRIANGLE | PAD_CIRCLE | PAD_CROSS | PAD_SQUARE)) {
                    goto fade_out; // exits both outer and inner loops on button press
                }
            }
        }
    }

fade_out:
    g_AkaoCmd.opcode = AKAO_VOL_SLIDE_FROM_CURR;
    g_AkaoCmd.params[0] = 60;
    g_AkaoCmd.params[1] = 0;
    AkaoExec();
    for (col = 0; col < 255; col += 4) {
        g_EndingDbIndex = StartFrame(g_EndingVSyncMode);
        rect.x = g_CurrentDrawEnv->clip.x;
        rect.y = g_CurrentDrawEnv->clip.y;
        rect.w = g_CurrentDrawEnv->clip.w;
        rect.h = g_CurrentDrawEnv->clip.h;
        ClearImage(&rect, 0, 0, 0);
        DrawSync(0);
        if (SystemCdromReadChain() == CDOP_MOVIE_READY) {
            SysMovieStartPlay();
        }
        ClearOTagR(&g_EndingOT[g_EndingDbIndex], 1);
        g_EndingCurOT = &g_EndingOT[g_EndingDbIndex];
        EndingRunNodes();
        DrawOTag(&g_EndingOT[g_EndingDbIndex]);
        ClearOTagR(&g_EndingFadeOutOT[g_EndingDbIndex], 1);
        SetTile(&g_EndingFadeOutTile[g_EndingDbIndex]);
        SetSemiTrans(&g_EndingFadeOutTile[g_EndingDbIndex], 1);
        setRGB0(&g_EndingFadeOutTile[g_EndingDbIndex], col, col, col);
        tile = &g_EndingFadeOutTile[g_EndingDbIndex];
        setXY0(tile, 0, 0);
        setWH(tile, SCREEN_WIDTH, SCREEN_HEIGHT);
        AddPrim(&g_EndingFadeOutOT[g_EndingDbIndex], tile);
        SetDrawMode(&g_EndingFadeOutDrMode[g_EndingDbIndex], 0, 0, GetTPage(2, 2, 0, 0), NULL);
        AddPrim(&g_EndingFadeOutOT[g_EndingDbIndex], &g_EndingFadeOutDrMode[g_EndingDbIndex]);
        DrawOTag(&g_EndingFadeOutOT[g_EndingDbIndex]);
    }
    VSync(4);
    ResetGraph(1);
}

static void EndingSpriteFade(EndingSprite* spr);
static POLY_FT4* EndingSpriteDraw(OT_TYPE* ot, s32 unused, POLY_FT4* prim, EndingSprite* spr);
static void EndingSpriteAnimate(EndingSprite* spr);

static void EndingTaskFixedSprites(EndingNode* node) {
    u8 unused[0x100];
    s32 i;

    for (i = 0; i < LEN(g_EndingSprites); i++) {
        if (g_EndingSprites[i].flags & ENDING_SPR_ACTIVE) {
            EndingSprite* e = &g_EndingSprites[i];

            g_EndingSprites[i].body.obj.pos.vx = 40;
            g_EndingSprites[i].body.obj.pos.vy = 32;
            g_EndingSprites[i].body.obj.pos.vz = 0;

            EndingSpriteAnimate(e);
            EndingSpriteFade(e);
            g_EndingNextPrim = EndingSpriteDraw(g_EndingCurOT, 0, g_EndingNextPrim, e);
        }
    }
}

static void EndingInsertNode(EndingNode* newNode, s16 id, u8 prio, void (*fn)(EndingNode*));

s32 EndingOpStartFixedSprites(void) {
    s32 i;

    for (i = 0; i < LEN(g_EndingSprites); i++) {
        g_EndingSprites[i].flags = 0;
        g_EndingSprites[i].delay = 0;
        g_EndingSprites[i].frame = 0;
        g_EndingSprites[i].anim = NULL;
        g_EndingSprites[i].body.obj.pos.vx = 0;
        g_EndingSprites[i].body.obj.pos.vy = 0;
        g_EndingSprites[i].body.obj.pos.vz = 0;
        g_EndingSprites[i].r = 0;
        g_EndingSprites[i].g = 0;
        g_EndingSprites[i].b = 0;
    }

    EndingInsertNode(&g_EndingNode4, SPRITE_TASK_ID, SPRITE_TASK_PRIO, EndingTaskFixedSprites);
    return 1;
}

s32 EndingOpSetLoopingSprite(void) {
    s32 id = *g_EndingScriptPc++;
    s32 pack = *g_EndingScriptPc++;

    g_EndingSprites[id].flags = ENDING_SPR_ACTIVE | ENDING_SPR_ANIMATED | ENDING_SPR_LOOPING;
    g_EndingSprites[id].delay = 0;
    g_EndingSprites[id].frame = 0;
    g_EndingSprites[id].anim = SysCdromGetPackPointer((void*)FILE_BUFFER, pack);
    g_EndingSprites[id].body.obj.pos.vx = 0;
    g_EndingSprites[id].body.obj.pos.vy = 0;
    g_EndingSprites[id].body.obj.pos.vz = 0;
    g_EndingSprites[id].r = 0;
    g_EndingSprites[id].g = 0;
    g_EndingSprites[id].b = 0;
    return 1;
}

s32 EndingOpFadeSprite(void) {
    s32 id = *g_EndingScriptPc++;
    s32 steps = *g_EndingScriptPc++;
    s32 target = *g_EndingScriptPc++;
    s32 dr = (target - g_EndingSprites[id].r) / steps;
    s32 dg = (target - g_EndingSprites[id].g) / steps;
    s32 db = (target - g_EndingSprites[id].b) / steps;

    g_EndingSprites[id].timer = steps;
    g_EndingSprites[id].targetR = target;
    g_EndingSprites[id].targetG = target;
    g_EndingSprites[id].targetB = target;
    g_EndingSprites[id].flags |= ENDING_SPR_FADING;
    g_EndingSprites[id].dr = dr;
    g_EndingSprites[id].dg = dg;
    g_EndingSprites[id].db = db;
    g_EndingScriptContinue = 1;
    return 1;
}

static void EndingTaskStaffRoll(EndingNode* node) {
    s32 i;

    AddPrim(g_EndingCurOT, &g_EndingRollBarTop[g_EndingDbIndex]);
    AddPrim(g_EndingCurOT, &g_EndingRollBarBottom[g_EndingDbIndex]);
    for (i = 0; i < LEN(g_EndingSprites); i++) {
        if (g_EndingSprites[i].flags & ENDING_SPR_ACTIVE) {
            EndingSprite* e = &g_EndingSprites[i];

            g_EndingSprites[i].body.obj.pos.vy--;
#ifdef ROLL_REMOVES_FIRST
            if (g_EndingSprites[i].body.obj.pos.vy == ROLL_TOP) {
                g_EndingSprites[i].flags = 0;
            }
#endif
            EndingSpriteAnimate(e);
            EndingSpriteFade(e);
            g_EndingNextPrim = EndingSpriteDraw(g_EndingCurOT, 0, g_EndingNextPrim, e);
#ifndef ROLL_REMOVES_FIRST
            if (g_EndingSprites[i].body.obj.pos.vy == ROLL_TOP) {
                g_EndingSprites[i].flags = 0;
            }
#endif
        }
    }
}

s32 EndingOpStartStaffRoll(void) {
    s32 i;
    s32 w;
    s32 h;
    s32 k;

    for (i = 0; i < LEN(g_EndingSprites); i++) {
        g_EndingSprites[i].flags = 0;
        g_EndingSprites[i].delay = 0;
        g_EndingSprites[i].frame = 0;
        g_EndingSprites[i].anim = NULL;
        g_EndingSprites[i].body.obj.pos.vx = 0;
        g_EndingSprites[i].body.obj.pos.vy = 0;
        g_EndingSprites[i].body.obj.pos.vz = 0;
        g_EndingSprites[i].r = 0;
        g_EndingSprites[i].g = 0;
        g_EndingSprites[i].b = 0;
    }
    EndingInsertNode(&g_EndingNode4, SPRITE_TASK_ID, SPRITE_TASK_PRIO, EndingTaskStaffRoll);

    w = SCREEN_WIDTH;
    h = ROLL_BAR_HEIGHT;
    for (k = 0; k < LEN(g_EndingRollBarTop); k++) {
        SetTile(&g_EndingRollBarTop[k]);
        SetTile(&g_EndingRollBarBottom[k]);
        g_EndingRollBarTop[k].x0 = 0;
        g_EndingRollBarTop[k].y0 = 0;
        g_EndingRollBarTop[k].w = w;
        g_EndingRollBarTop[k].h = h;
        g_EndingRollBarBottom[k].x0 = 0;
        g_EndingRollBarBottom[k].y0 = ROLL_BOTTOM;
        g_EndingRollBarBottom[k].w = w;
        g_EndingRollBarBottom[k].h = h;
        g_EndingRollBarTop[k].r0 = 0;
        g_EndingRollBarTop[k].g0 = 0;
        g_EndingRollBarTop[k].b0 = 0;
        g_EndingRollBarBottom[k].r0 = 0;
        g_EndingRollBarBottom[k].g0 = 0;
        g_EndingRollBarBottom[k].b0 = 0;
    }
    return 1;
}

s32 EndingOpAddStaffRollLine(void) {
    s32 i = 0;
    s32 c = 128;
    s32 pack = *g_EndingScriptPc++;
    s32 frame = *g_EndingScriptPc++;

    for (; i < LEN(g_EndingSprites); i++) {
        if (g_EndingSprites[i].flags & ENDING_SPR_ACTIVE) {
            continue;
        }
        g_EndingSprites[i].flags = ENDING_SPR_ACTIVE;
        g_EndingSprites[i].delay = 0;
        g_EndingSprites[i].frame = frame;
        g_EndingSprites[i].anim = SysCdromGetPackPointer((void*)FILE_BUFFER, pack);
        g_EndingSprites[i].body.obj.pos.vx = ROLL_X;
        g_EndingSprites[i].body.obj.pos.vy = ROLL_BOTTOM;
        g_EndingSprites[i].body.obj.pos.vz = 0;
        g_EndingSprites[i].r = c;
        g_EndingSprites[i].g = c;
        g_EndingSprites[i].b = c;
        return 1;
    }
    return 0;
}

static void EndingSpriteMove(EndingSprite* spr);

static void EndingTaskMovingSprites(EndingNode* node) {
    s32 i;

    for (i = 0; i < LEN(g_EndingSprites); i++) {
        if (g_EndingSprites[i].flags & ENDING_SPR_ACTIVE) {
            EndingSprite* e = &g_EndingSprites[i];

            EndingSpriteMove(e);
            EndingSpriteAnimate(e);
            EndingSpriteFade(e);
            g_EndingNextPrim = EndingSpriteDraw(g_EndingCurOT, 0, g_EndingNextPrim, e);
        }
    }
}

s32 EndingOpStartMovingSprites(void) {
    s32 i;

    for (i = 0; i < LEN(g_EndingSprites); i++) {
        g_EndingSprites[i].flags = 0;
        g_EndingSprites[i].delay = 0;
        g_EndingSprites[i].frame = 0;
        g_EndingSprites[i].anim = NULL;
        g_EndingSprites[i].body.obj.pos.vx = 0;
        g_EndingSprites[i].body.obj.pos.vy = 0;
        g_EndingSprites[i].body.obj.pos.vz = 0;
        g_EndingSprites[i].fixedPos.vx = 0;
        g_EndingSprites[i].fixedPos.vy = 0;
        g_EndingSprites[i].fixedPos.vz = 0;
        g_EndingSprites[i].r = 0;
        g_EndingSprites[i].g = 0;
        g_EndingSprites[i].b = 0;
    }
    EndingInsertNode(&g_EndingNode4, SPRITE_TASK_ID, SPRITE_TASK_PRIO, EndingTaskMovingSprites);
    return 1;
}

s32 EndingOpSetSprite(void) {
    s32 id = *g_EndingScriptPc++;
    s32 pack;
    s32 frame;

    g_EndingSprites[id].flags = *g_EndingScriptPc++;
    pack = *g_EndingScriptPc++;
    frame = *g_EndingScriptPc++;
    g_EndingSprites[id].delay = 0;
    g_EndingSprites[id].frame = frame;
    g_EndingSprites[id].anim = SysCdromGetPackPointer((void*)FILE_BUFFER, pack);
    g_EndingSprites[id].body.obj.pos.vx = g_EndingSprites[id].fixedPos.vx = *g_EndingScriptPc++;
    g_EndingSprites[id].body.obj.pos.vy = g_EndingSprites[id].fixedPos.vy = *g_EndingScriptPc++;
    g_EndingSprites[id].body.obj.pos.vz = g_EndingSprites[id].fixedPos.vz = *g_EndingScriptPc++;
    g_EndingSprites[id].r = (u8)*g_EndingScriptPc++;
    g_EndingSprites[id].g = (u8)*g_EndingScriptPc++;
    g_EndingSprites[id].b = (u8)*g_EndingScriptPc++;
    g_EndingSprites[id].fixedPos.vx <<= 12;
    g_EndingSprites[id].fixedPos.vy <<= 12;
    g_EndingSprites[id].fixedPos.vz <<= 12;
    return 1;
}

s32 EndingOpMoveSprite(void) {
    s32 id = *g_EndingScriptPc++;

    g_EndingSprites[id].flags |= ENDING_SPR_MOVING;
    g_EndingSprites[id].target.vx = *g_EndingScriptPc++;
    g_EndingSprites[id].target.vy = *g_EndingScriptPc++;
    g_EndingSprites[id].target.vz = *g_EndingScriptPc++;
    g_EndingSprites[id].speed = *g_EndingScriptPc++;
    return 1;
}

#ifdef RETAIL_ENDING
#include "../../../retail/ending/stars.inc"
#endif

static void EndingExecuteScript(void) {
    s16* pc;

    do {
        pc = g_EndingScriptPc++;
        g_EndingScriptContinue = 0;
        if (g_EndingOpcodeHandlers[*pc]() == 0) {
            g_EndingScriptPc = pc;
            g_EndingOpcodeFirstRun = 0;
        } else {
            g_EndingOpcodeFirstRun = 1;
        }
    } while (g_EndingScriptContinue != 0);
}

static void EndingInitScriptPc(s16* script) { g_EndingScriptPc = script; }

// Never done: the script stops here for good.
s32 EndingOpHalt(void) { return 0; }

s32 EndingOpLoadFile(void) {
    s32 idx = *g_EndingScriptPc++;

    SystemLoadFileBySector(g_EndingFiles[idx * 2 + FILE_SECTOR], g_EndingFiles[idx * 2 + FILE_SIZE],
                           (u32*)FILE_BUFFER, NULL);
    return 1;
}

s32 EndingOpLoadFileLzsAsync(void) {
    s32 idx = *g_EndingScriptPc++;

    SysCdromStartLoadLzs(g_EndingFiles[idx * 2 + FILE_SECTOR], g_EndingFiles[idx * 2 + FILE_SIZE], (u32*)FILE_BUFFER,
                         NULL);
    return 1;
}

s32 EndingOpWaitCdIdle(void) { return SysCdromGetOp() == CDOP_IDLE; }

static void EndingLoadTim(void* addr, s16* tpage, s16* clut);

s32 EndingOpLoadTim(void) {
    s16 tpage;
    s16 clut;

    EndingLoadTim(SysCdromGetPackPointer((void*)FILE_BUFFER, *g_EndingScriptPc++), &tpage, &clut);

    return 1;
}

s32 EndingOpLoadTimLzs(void) {
    s16 tpage;
    s16 clut;
    s32 id = *g_EndingScriptPc++;

    if (g_EndingOpcodeFirstRun) {
        SysCdromSetLzsExtract(SysCdromGetPackPointer((void*)FILE_BUFFER, id), (void*)TIM_BUFFER);
    }
    if (SysCdromContinueLzsExtract()) {
        return 0;
    }
    EndingLoadTim((void*)TIM_BUFFER, &tpage, &clut);
    return 1;
}

s32 EndingOpPlayMovie(void) {
    g_EndingMovieBuffer = (void*)MOVIE_BUFFER;
    SysMoviePlay((void*)MOVIE_BUFFER, *g_EndingScriptPc++);
    return 1;
}

s32 EndingOpWaitMovieEnd(void) { return SysCdromGetOp() == CDOP_IDLE; }

s32 EndingOpSetResolution(void) {
    u8 unused[8];
    s32 w = *g_EndingScriptPc++;
    s32 h = *g_EndingScriptPc++;
    s32 dist = *g_EndingScriptPc++;
    s32 r = (u8)*g_EndingScriptPc++;
    s32 g = (u8)*g_EndingScriptPc++;

    SetGameResolution(w, h, dist, r, g, (u8)*g_EndingScriptPc++);
    StartFrame(0);
    return 1;
}

s32 EndingOpSetDispMask(void) {
    SetDispMask(*g_EndingScriptPc++);
    return 1;
}

s32 EndingOpWaitFrames(void) {
    if (g_EndingOpcodeFirstRun != 0) {
        g_EndingWaitFrames = *g_EndingScriptPc++;
    } else {
        g_EndingScriptPc++;
    }
    return --g_EndingWaitFrames == 0;
}

static void EndingRemoveNodeFromList(EndingNode* node);
static EndingNode* EndingFindNodeById(s16 id);

s32 EndingOpStopSpriteTask(void) {
    EndingRemoveNodeFromList(EndingFindNodeById(SPRITE_TASK_ID));
    return 1;
}

s32 EndingOpJumpBack(void) {
    s32 count = *g_EndingScriptPc + 1;

    g_EndingScriptPc -= count;
    return 1;
}

s32 EndingOpSetVSyncMode(void) {
    g_EndingVSyncMode = *g_EndingScriptPc++;
    return 1;
}

s32 EndingOpEnd(void) {
    g_EndingInProgress = 0;
    return 1;
}

s32 EndingOpHideSprite(void) {
    g_EndingSprites[*g_EndingScriptPc++].flags = 0;
    return 1;
}

s32 EndingOpPlayMusic(void) {
    g_AkaoCmd.opcode = AKAO_PLAY_MUSIC;
    g_AkaoCmd.params[0] = (uintptr_t)SysCdromGetPackPointer((void*)FILE_BUFFER, *g_EndingScriptPc++);
    AkaoExec();

    return 1;
}

s32 EndingOpAkaoCommand(void) {
    g_AkaoCmd.opcode = *g_EndingScriptPc++;
    g_AkaoCmd.params[0] = *g_EndingScriptPc++;
    g_AkaoCmd.params[1] = *g_EndingScriptPc++;
    AkaoExec();

    return 1;
}

s32 EndingOpWaitMoviePlaying(void) { return SysCdromGetOp() == CDOP_MOVIE_PLAY; }

s32 EndingOpWaitMovieFrame(void) {
    if (g_MovieFrameHeader->frameCount >= *g_EndingScriptPc++) {
        return 1;
    }
    return 0;
}

// Unused in the original.
static void EndingResetSystem(void) {
    StopCallback();
    ResetCallback();
    ResetGraph(0);
    PadInit(0);
    InitGeom();
    SpuInit();
    SysCdromInit();
}

inline void EndingStopDrawing(void) {
    OT_TYPE* res;
    while ((res = BreakDraw()) == BREAK_DRAW_BUSY) {
        VSync(0);
    }
    if (res != 0) {
        do {
        } while (IsIdleGPU(1) != 0);
    }
}

void SetGameResolution(s32 w, s32 h, s32 dist, u8 r, u8 g, u8 b) {
    RECT rect;
    s32 y;

    y = (h != 480) ? 240 : 0;

    EndingStopDrawing();
    ResetGraph(1);
    SetDispMask(0);
#ifdef RETAIL_ENDING
    SetGraphDebug(0);
    SetGeomOffset(w / 2, h / 2);
    SetGeomScreen(dist);
#endif
    SetDefDrawEnv(&g_EndingDrawEnvs[0], 0, 0, w, h);
    SetDefDispEnv(&g_EndingDispEnvs[0], 0, y, w, h);
    SetDefDrawEnv(&g_EndingDrawEnvs[1], 0, y, w, h);
    SetDefDispEnv(&g_EndingDispEnvs[1], 0, 0, w, h);
#ifdef ENDING_SCREEN_Y
    g_EndingDispEnvs[1].screen.y = ENDING_SCREEN_Y;
    g_EndingDispEnvs[0].screen.y = ENDING_SCREEN_Y;
#endif
    g_EndingDbIndex = 1;

    rect.w = w * 3 / 2;

    g_EndingDispEnvs[1].isrgb24 = 0;
    g_EndingDispEnvs[0].isrgb24 = 0;
    g_EndingDrawEnvs[1].isbg = 0;
    g_EndingDrawEnvs[0].isbg = 0;
    g_EndingDrawEnvs[1].dfe = 0;
    g_EndingDrawEnvs[0].dfe = 0;
    g_EndingDrawEnvs[1].dtd = 0;
    g_EndingDrawEnvs[0].dtd = 0;
    g_EndingDrawEnvs[1].tpage = 0;
    g_EndingDrawEnvs[0].tpage = 0;
    g_EndingDrawEnvs[0].r0 = r;
    g_EndingDrawEnvs[0].g0 = g;
    g_EndingDrawEnvs[0].b0 = b;
    g_EndingDrawEnvs[1].r0 = r;
    g_EndingDrawEnvs[1].g0 = g;
    g_EndingDrawEnvs[1].b0 = b;

    rect.x = 0;
    rect.y = 0;
    rect.h = 480;
    ClearImage(&rect, 0, 0, 0);
    StartFrame(0);
}

s32 StartFrame(s32 sync) {
    u32 pad0;
    u32 pad1;
    u32 old1;
    u32 old2;

    g_EndingDbIndex ^= 1;
    DrawSync(0);
    VSync(sync);
    PutDispEnv(&g_EndingDispEnvs[g_EndingDbIndex]);
    PutDrawEnv(&g_EndingDrawEnvs[g_EndingDbIndex]);
    g_CurrentDispEnv = &g_EndingDispEnvs[g_EndingDbIndex];
    g_CurrentDrawEnv = &g_EndingDrawEnvs[g_EndingDbIndex];

    pad0 = InputReadPadsRaw();
    old1 = g_EndingPad0KeysUp;
    old2 = g_EndingPad1KeysUp;
    pad1 = pad0 >> 16;

    g_EndingPad0Keys = pad0;
    g_EndingPad1Keys = pad1;
    g_EndingPad0KeysUp = ~pad0;
    g_EndingPad1KeysUp = ~pad1;
    g_EndingPad0KeysPressed = old1 & pad0;
    g_EndingPad1KeysPressed = old2 & pad1;

    return g_EndingDbIndex;
}

static void EndingLoadTim(void* addr, s16* tpage, s16* clut) {
    TIM_IMAGE tim;

    OpenTIM(addr);
    ReadTIM(&tim);

    if (tim.paddr != NULL) {
        LoadImage(tim.prect, tim.paddr);
        *tpage = GetTPage(tim.mode, 0, tim.prect->x, tim.prect->y);
    }

    if (tim.caddr != NULL) {
        LoadImage(tim.crect, tim.caddr);
        *clut = GetClut(tim.crect->x, tim.crect->y);
    }
}

#ifdef RETAIL_ENDING
#include "../../../retail/ending/objects.inc"
#endif

static void EndingInitNodes(void) {
    g_EndingNode0.id = 0;
    g_EndingNode0.state = ENDING_NODE_SENTINEL;
    g_EndingNode0.prio = 0xFF;
    g_EndingNode0.prev = NULL;
    g_EndingNode0.next = &g_EndingNode1;

    g_EndingNode1.id = 1;
    g_EndingNode1.state = ENDING_NODE_SENTINEL;
    g_EndingNode1.prio = 0;
    g_EndingNode1.prev = &g_EndingNode0;
    g_EndingNode1.next = NULL;
}

static void EndingInsertNode(EndingNode* newNode, s16 id, u8 prio, void (*fn)(EndingNode*)) {
    EndingNode* node = &g_EndingNode0;

    do {
        if (prio > node->prio) {
            newNode->id = id;
            newNode->fn = fn;
            newNode->state = ENDING_NODE_NEW;
            newNode->prio = prio;

            newNode->next = node;
            newNode->prev = node->prev;
            node->prev = newNode;
            node = newNode->prev;
            node->next = newNode;
            return;
        }
        node = node->next;
    } while (node->next);

    // The same for a place before the last node
    if (prio > node->prio) {
        newNode->id = id;
        newNode->fn = fn;
        newNode->state = ENDING_NODE_NEW;
        newNode->prio = prio;

        newNode->next = node;
        newNode->prev = node->prev;
        node->prev = newNode;
        node = newNode->prev;
        node->next = newNode;
    }
}

static void EndingRunNodes(void) {
    EndingNode* node = g_EndingNode0.next;

    while (node->next != NULL) {
        if (node->state == ENDING_NODE_RUNNING) {
            node->fn(node);
        }
        node = node->next;
    }

    node = g_EndingNode0.next;

    while (node->next != NULL) {
        if (node->state == ENDING_NODE_NEW) {
            node->state = ENDING_NODE_RUNNING;
        }
        node = node->next;
    }
}

static void EndingRemoveNodeFromList(EndingNode* node) {
    EndingNode* prev = node->prev;
    EndingNode* next = node->next;

    prev->next = next;
    next->prev = prev;
}

void EndingPauseNode(EndingNode* node) { node->state = ENDING_NODE_PAUSED; } // unused in the original

void EndingResumeNode(EndingNode* node) { node->state = ENDING_NODE_RUNNING; } // unused in the original

void EndingKillNode(EndingNode* node) { node->state = ENDING_NODE_DEAD; } // unused in the original

static EndingNode* EndingFindNodeById(s16 id) {
    EndingNode* node = g_EndingNode0.next;

    while (node->next != NULL) {
        if (node->id == id) {
            return node;
        }
        node = node->next;
    }

    return NULL;
}

static s32 EndingSpriteStepToward(EndingObj* obj, VECTOR* target, VECTOR* out, s32 speed);

static void EndingSpriteMove(EndingSprite* spr) {
    VECTOR d;

    if (!(spr->flags & ENDING_SPR_MOVING)) {
        return;
    }

    if (EndingSpriteStepToward(&spr->body.obj, &spr->target, &d, spr->speed) != 0) {
        spr->flags ^= ENDING_SPR_MOVING;
    }

    spr->fixedPos.vx += d.vx;
    spr->fixedPos.vy += d.vy;
    spr->fixedPos.vz += d.vz;

    spr->body.obj.pos.vx = spr->fixedPos.vx / 4096;
    spr->body.obj.pos.vy = spr->fixedPos.vy / 4096;
    spr->body.obj.pos.vz = spr->fixedPos.vz / 4096;
}

static void EndingSpriteFade(EndingSprite* spr) {
    if (spr->flags & ENDING_SPR_FADING) {
        spr->r += spr->dr;
        spr->g += spr->dg;
        spr->b += spr->db;

        if (--spr->timer == 0) {
            spr->flags ^= ENDING_SPR_FADING;
            spr->r = spr->targetR;
            spr->g = spr->targetG;
            spr->b = spr->targetB;
        }
    }
}

static void EndingSpriteAnimate(EndingSprite* spr) {
    u16 count;

    if (!(spr->flags & ENDING_SPR_ANIMATED)) {
        return;
    }

    count = spr->anim->numFrames;

    if (spr->delay == 0) {
        spr->frame++;

        if (spr->frame >= count) {
            if (spr->flags & ENDING_SPR_LOOPING) {
                spr->frame = 0;
            } else {
                spr->frame--;
            }
        }

        SysGetSpriteFrame(spr->anim, spr->frame);
        spr->delay = ((EndingFrameHeader*)g_SpriteFrameHeader)->delay;
    }

    spr->delay--;
}

static POLY_FT4* EndingSpriteDraw(OT_TYPE* ot, s32 unused, POLY_FT4* prim, EndingSprite* spr) {
    u32 count;
    u32 i;
    EndingFramePart* part;
    EndingFrameHeader* hdr;
    s16 x;
    s16 y;
    s16 w;
    s16 h;

    count = SysGetSpriteFrame(spr->anim, spr->frame);
    part = (EndingFramePart*)g_SpriteFrameParts;
    hdr = (EndingFrameHeader*)g_SpriteFrameHeader;

    for (i = 0; i < count; i++) {
        x = part->x - hdr->originX + spr->body.obj.pos.vx;
        y = part->y - hdr->originY + spr->body.obj.pos.vy;
        w = part->w - 1;
        h = part->h - 1;

        prim->r0 = spr->r;
        prim->g0 = spr->g;
        prim->b0 = spr->b;

        prim->x0 = x;
        prim->y0 = y;
        prim->x1 = x + w;
        prim->y1 = y;
        prim->x2 = x;
        prim->y2 = y + h;
        prim->x3 = x + w;
        prim->y3 = y + h;

        prim->u0 = part->u;
        prim->v0 = part->v;
        prim->u1 = part->u + w;
        prim->v1 = part->v;
        prim->u2 = part->u;
        prim->v2 = part->v + h;
        prim->u3 = part->u + w;
        prim->v3 = part->v + h;

        prim->tpage = part->tpage;
        prim->clut = part->clut;

        SetPolyFT4(prim);

        if (spr->flags & ENDING_SPR_SEMITRANS) {
            SetSemiTrans(prim, 1);
            prim->tpage |= (spr->flags & ENDING_SPR_BLEND_MASK) >> 8;
        }

        AddPrim(ot, prim);
        prim++;
        part++;
    }

    return prim;
}

// Gives in out the step (20.12) from the object to the target; the last one
// lands on it and returns 1. Purely vertical or horizontal moves need no
// VectorNormal.
static s32 EndingSpriteStepToward(EndingObj* obj, VECTOR* target, VECTOR* out, s32 speed) {
    VECTOR d;
    s32 v;

    d.vx = target->vx - obj->pos.vx;
    d.vy = target->vy - obj->pos.vy;
    d.vz = target->vz - obj->pos.vz;
    if (d.vx == 0) {
        v = (d.vy < 0) ? -4096 : 4096;
        out->vx = 0;
        out->vy = v;
        out->vz = 0;
    } else if (d.vy == 0) {
        v = (d.vx < 0) ? -4096 : 4096;
        out->vx = v;
        out->vy = 0;
        out->vz = 0;
    } else {
        VectorNormal(&d, out);
    }
    if (d.vx >= -2 && d.vx < 2 && d.vy >= -2 && d.vy < 2 && d.vz >= -2 && d.vz < 2) {
        out->vx = d.vx << 12;
        out->vy = d.vy << 12;
        out->vz = d.vz << 12;
        return 1;
    }
    if (speed == 4096) {
        return 0;
    }
    out->vx = (out->vx * speed) / 4096;
    out->vy = (out->vy * speed) / 4096;
    out->vz = (out->vz * speed) / 4096;
    return 0;
}

// Script opcodes in bytecode order. Retail adds the two starfield commands.
s32 (*g_EndingOpcodeHandlers[])(void) = {
    EndingOpHalt,
    EndingOpLoadFile,
    EndingOpLoadFileLzsAsync,
    EndingOpWaitCdIdle,
    EndingOpLoadTim,
    EndingOpLoadTimLzs,
    EndingOpPlayMovie,
    EndingOpWaitMovieEnd,
    EndingOpSetResolution,
    EndingOpSetDispMask,
    EndingOpWaitFrames,
    EndingOpStartFixedSprites,
    EndingOpStopSpriteTask,
    EndingOpSetLoopingSprite,
    EndingOpJumpBack,
    EndingOpFadeSprite,
    EndingOpSetVSyncMode,
    EndingOpStartStaffRoll,
    EndingOpAddStaffRollLine,
    EndingOpEnd,
    EndingOpStartMovingSprites,
    EndingOpSetSprite,
    EndingOpHideSprite,
    EndingOpMoveSprite,
    EndingOpPlayMusic,
    EndingOpWaitMoviePlaying,
    EndingOpAkaoCommand,
    EndingOpWaitMovieFrame,
#ifdef RETAIL_ENDING
    EndingOpInitStarfield,
    EndingOpDrawStarfield,
#endif
};
