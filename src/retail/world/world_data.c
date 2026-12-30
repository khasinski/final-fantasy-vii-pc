//! PSYQ=3.3 CC1=2.6.3
#include "../kawai_model.h"
#include "world_camera.h"
#include "world_light.h"
#include "world_model.h"
#include "world_movement.h"
#include "world_render.h"
#include "world_sound.h"
#include "world_state.h"
#include "world_stream.h"
#include "world_track.h"
#include <main/cd.h>
#include "world_animations.h"
#include <libetc.h>

#define FIRST_FILE_WITHOUT_PRELOAD 11 // under water and the snow

#define NUM_WATER_PALETTES 16
#define LOAD_TRIES 10000 // vertical syncs

#if defined(RETAIL_PAL) || defined(RETAIL_PAL_DE) || defined(RETAIL_PAL_FR) || defined(RETAIL_PAL_ES) ||               \
    defined(RETAIL_PAL_ES_REV1)
#define WORLD_PAL
#endif

// Does nothing in the releases
void WorldDebugError(s32 code) {}

void WorldSetRenderBuffers(void) {
    s32 index;
    POLY_GT3* triangles;

    index = g_WorldBufferIndex == 0;
    g_WorldBufferIndex = index;
    g_WorldOt = g_WorldBuffers[index].ot;
    triangles = g_WorldBuffers[index].triangles;
    g_WorldBuffer = &g_WorldBuffers[index];
    g_WorldTriangles = triangles;
    g_WorldNextTriangle = triangles;
    g_KawaiBufferIndex[0] = g_WorldBufferIndex;
}

s32 WorldGetCurrRenderBufferId(void) { return g_WorldBufferIndex; }

// Bug: without enough room the result is not set
POLY_GT3* WorldAllocPrims(s32 count) {
    POLY_GT3* first;
    POLY_GT3* next;
    POLY_GT3* result;

    first = g_WorldNextTriangle;
    next = first + count;
    if (next < g_WorldTriangles + MAX_TRIANGLES) {
        g_WorldNextTriangle = next;
        result = first;
    } else {
        WorldDebugError(1);
    }
    return result;
}

// Loads a file and starts over when the drive does not answer
void WorldLoadTxzFile(s32 sector, s32 size, u32* target, s32 compressed) {
    s32 (*load)(s32 sector, size_t size, u32* target, void (*done)());
    s32 i;

    while (1) {
        load = SystemLoadFileBySector;
        if (compressed) {
            load = SysCdromStartLoadLzs;
        }
        if (load(sector, size, target, NULL) != 0) {
            i = LOAD_TRIES;
        } else {
            for (i = 0; i < LOAD_TRIES; i++) {
                if (SystemCdromReadChain() == 0) {
                    break;
                }
                VSync(0);
            }
        }
        if (i < LOAD_TRIES) {
            break;
        }
        SysCdromInit();
    }
}

// Never called
void WorldClearUnusedState(void) { g_WorldUnusedState = 0; }

void WorldLoadTxzDataAndInit(s32 fileIndex) {
    s16 index = fileIndex;
    RECT rect;
    WorldDataHeader* file;
    u32* source;
    u32* end;
    u32* target;
    s32 i;

    g_WorldBuffers[0].triangles = WORLD_TRIANGLES(0);
    g_WorldBuffers[1].triangles = WORLD_TRIANGLES(1);
    SetDefDrawEnv(&g_WorldBuffers[0].draw, 0, 8, 320, 224);
    SetDefDrawEnv(&g_WorldBuffers[1].draw, 0, 240, 320, 224);
    g_WorldBuffers[1].draw.isbg = 1;
    g_WorldBuffers[0].draw.isbg = 1;
    g_WorldBuffers[0].draw.r0 = 0;
    g_WorldBuffers[0].draw.g0 = 0;
    g_WorldBuffers[0].draw.b0 = 0;
    g_WorldBuffers[1].draw.r0 = 0;
    g_WorldBuffers[1].draw.g0 = 0;
    g_WorldBuffers[1].draw.b0 = 0;
#ifdef WORLD_PAL
    SetDefDispEnv(&g_WorldBuffers[0].display, 0, 232, 320, 240);
    SetDefDispEnv(&g_WorldBuffers[1].display, 0, 0, 320, 240);
    g_WorldBuffers[1].display.screen.y = 24;
    g_WorldBuffers[0].display.screen.y = 24;
#else
    SetDefDispEnv(&g_WorldBuffers[0].display, 0, 240, 320, 224);
    SetDefDispEnv(&g_WorldBuffers[1].display, 0, 8, 320, 224);
    g_WorldBuffers[1].display.screen.y = 8;
    g_WorldBuffers[0].display.screen.y = 8;
    g_WorldBuffers[1].display.screen.h = 224;
    g_WorldBuffers[0].display.screen.h = 224;
#endif
    if (index >= FIRST_FILE_WITHOUT_PRELOAD) {
        g_WorldPreloadedTextures = NULL;
    }
    if (g_WorldPreloadedTextures) {
        WorldLzsDecompress((u32*)g_WorldPreloadedTextures, (u8*)WORLD_TEXTURES);
        WorldLoadTxzFile(g_WorldRestFiles[index * 2 + FILE_SECTOR], g_WorldRestFiles[index * 2 + FILE_SIZE],
                         (u32*)WORLD_REST_DATA, 1);
        while (g_VSyncRenderMode) {
            VSync(0); // the callback clears it
        }
        for (source = (u32*)WORLD_TEXTURES; *source; source += *source >> 2) {
            LoadImage((RECT*)(source + 1), source + 3);
        }
        file = (WorldDataHeader*)(WORLD_REST_DATA + 4);
        g_WorldPreloadedTextures = NULL;
        DrawSync(0);
        source = SECTION(file, file->models);
        end = SECTION(source, file->textures); // a little too far, the offset is from the header
        for (target = (u32*)WORLD_MODELS; source < end;) {
            *target++ = *source++;
        }
    } else {
        WorldLoadTxzFile(g_WorldDataFiles[index * 2 + FILE_SECTOR], g_WorldDataFiles[index * 2 + FILE_SIZE],
                         (u32*)WORLD_DATA, 1);
        while (g_VSyncRenderMode) {
            VSync(0); // the callback clears it
        }
        file = (WorldDataHeader*)(WORLD_DATA + 4);
    }
    source = SECTION(file, file->palettes);
    for (i = 0; source < SECTION(file, file->palettes) + PALETTE_WORDS; i++) {
        g_WorldPalettes[i] = *source++;
    }
    source = (u32*)file + ((file->palettes >> 2) + PALETTE_WORDS);
    while (*source) {
        LoadImage((RECT*)(source + 1), source + 3);
        source += *source >> 2;
    }
    source = SECTION(file, file->animations);
    for (i = 0; i < ANIMATION_WORDS; i++) {
        g_WorldTextureAnimations.words[i] = *source++;
    }
    if (g_WorldMapId >= WORLD_MAP_UNDERWATER) {
        g_WorldTextureAnimations.list.count = 0;
    }
    source = SECTION(file, file->scripts);
    for (i = 0; i < SCRIPT_WORDS; i++) {
        g_WorldScript[i] = *source++;
    }
    WorldInitMusicData(file);
    WorldInitModelVariablesAndArray();
    WorldModelsLoad(index);
    WorldLoadTexturesToVram((WorldTextures*)SECTION(file, file->textures));
    setRECT(&rect, 0, 0, 320, 480);
    ClearImage(&rect, 0, 0, 0);
    if (g_WorldMapId == WORLD_MAP_UNDERWATER) {
        WorldPaletteInit();
        for (i = 1; i < NUM_WATER_PALETTES; i++) {
            WorldPaletteUpdate(i);
            DrawSync(0);
        }
    }
    g_WorldFrameSteps = 2;
    g_WorldInputOn = 1;
    g_WorldScreenTargetShift = 160;
    g_WorldScreenShift = 160;
    g_WorldCameraPitch = 1500;
    g_WorldCameraDistance = 10000;
    g_WorldInputReason = 0;
    g_WorldSkyVisible = 0;
    g_WorldCanRise = 0;
    g_WorldInputDelay = 0;
    g_WorldCameraTransitionPitch = 0;
    g_WorldBoarding = 0;
    g_WorldRiseSpeed = 0;
    g_WorldRise = 0;
    g_WorldCameraRoll = 0;
    g_WorldCameraRotation = 0;
    g_WorldCameraAngle = 0;
    g_WorldCameraTargetAngle = 0;
    g_WorldCameraTargetHeight = 0;
    g_WorldCameraTilt = 0;
    g_WorldTrackLastTriangle = NULL;
    g_WorldCameraZoomSpeed = 0;
    g_WorldCameraTiltSpeed = 0;
    g_WorldCameraTurnSpeed = 0;
    g_WorldPlayerDirection = 0;
    g_WorldSkippedBattleFrames = 0;
    g_WorldChocoboKind = 0;
    g_WorldFogDistance = 5000;
    g_WorldShaking = 0;
    g_WorldBufferIndex = 0;
    g_WorldControlMode = CONTROL_PLAYER;
}
