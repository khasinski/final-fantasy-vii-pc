//! PSYQ=3.3 CC1=2.6.3 COMM=true

#include <game.h>
#include <libetc.h>
#include "field/field_private.h"

// Loads, moves and draws the models of the map, chooses the camera and feeds the movie stream.

#ifdef FF7_RETAIL
#include "retail_files.h"
#else
#include "disc_files.h"
#endif
const u8 g_FieldModelLoadOptions[] = {
    0, // the file is in memory already
#ifndef FF7_RETAIL
    // left behind the byte by the assembler, other bytes in every release
    6, 117, 1,
#endif
};

#define MAX_MODEL_DEPTH 3840 // models farther away are not drawn

Yamada g_GlobalModelFiles[9] = {
    {DISC_FILE(FIELD_CLOUD_BCX)}, {DISC_FILE(FIELD_EARITH_BCX)}, {DISC_FILE(FIELD_BALLET_BCX)},
    {DISC_FILE(FIELD_TIFA_BCX)},  {DISC_FILE(FIELD_RED_BCX)},    {DISC_FILE(FIELD_CID_BCX)},
    {DISC_FILE(FIELD_YUFI_BCX)},  {DISC_FILE(FIELD_KETCY_BCX)},  {DISC_FILE(FIELD_VINCENT_BCX)},
};
Yamada g_FaceTextureFile = {DISC_FILE(FIELD_FIELD_TDB)};

FieldRenderData* g_FieldCurrentRenderData;
volatile s16 g_FieldMovieLoaded;
u8 g_BlinkRandomIndex;

void FieldModelLoadAndInit(void) {
    u32 i;

    g_FieldFaceTextureData = FIELD_TEXTURE_BUFFER;
    g_FieldModelDataEnd = FieldModelStructInit(g_FieldModelLoaderHeader, g_FieldModelData);
    g_FieldModelLoadCursor = g_FieldModelDataEnd;
    SysCdromStartLoadLzs(FIELD_FILE_SECTOR(g_FieldCurrentMap, FILE_BSX), FIELD_FILE_SIZE(g_FieldCurrentMap, FILE_BSX),
                         FIELD_LOAD_BUFFER, NULL);
    while (SystemCdromReadChain()) {
    }

    FIELD_MODEL_SCRATCH->globalModels = g_GlobalModelFiles;
    FIELD_MODEL_SCRATCH->faceTexture = &g_FaceTextureFile;
    g_FieldModelDataEnd =
        FieldModelLoadGlobalModels(g_FieldModelLoaderHeader, g_FieldModelData, g_FieldModelDataEnd, 1);
    g_FieldModelDataEnd = LoadLocalFieldModelAndInitAll(g_FieldModelLoaderHeader, g_FieldModelData,
                                                        g_FieldModelLoadOptions, FIELD_LOAD_BUFFER);

    for (i = 1; i < g_FieldModelData->modelCount; i++) {
        MODEL_LIST(g_FieldModelData)[i].visible = 0;
    }

    for (i = 0; i < g_FieldModelData->modelCount; i++) {
        u8* faceParams = (u8*)getScratchAddr(0);
        faceParams[1] = 1;
        faceParams[2] = 0;
        faceParams[3] = i;
        faceParams[0] = 1;
        KawaiLoadEyesMouthTexToVram(&MODEL_LIST(g_FieldModelData)[i], faceParams);
    }
    KawaiClearData();
}

void FieldModelsUpdateAndRender(FieldRenderData* renderData) {
    SVECTOR pos;
    SVECTOR screenPos;
    MATRIX identity;
    FieldModelLoaderData* models;
    s32 i;
    s32 blinkRandomIndex;
    s8 matrixKawaiType;
    s8 kawaiType;
    u8* faceParams = (u8*)getScratchAddr(0);
    u32* matrixSrc;
    u32* matrixDst;

    g_KawaiBufferIndex[0] = g_RenderBufferIndex;
    g_FieldCurrentRenderData = renderData;
    models = (FieldModelLoaderData*)(g_FieldModelLoaderHeader + 1);

    for (i = 0; i < g_FieldState.modelCount; i++) {
        if (models[i].modelEntryIndex == NO_MODEL) {
            continue;
        }
        pos.vx = FROM_FIXED(g_FieldEntity[i].posX) + g_FieldEntity[i].offsetX;
        pos.vy = FROM_FIXED(g_FieldEntity[i].posY) + g_FieldEntity[i].offsetY;
        pos.vz = FROM_FIXED(g_FieldEntity[i].posZ) + g_FieldEntity[i].offsetZ - 10;
        MODEL_LIST(g_FieldModelData)[models[i].modelEntryIndex].translationX = pos.vx;
        MODEL_LIST(g_FieldModelData)[models[i].modelEntryIndex].translationY = pos.vy;
        MODEL_LIST(g_FieldModelData)[models[i].modelEntryIndex].translationZ = pos.vz;

        if (FieldCalcWorldToScreenPos(&pos, &screenPos) >= MAX_MODEL_DEPTH) {
            continue;
        }
        MODEL_LIST(g_FieldModelData)[models[i].modelEntryIndex].rotationZ = g_FieldEntity[i].dir;
        matrixKawaiType = MODEL_LIST(g_FieldModelData)[models[i].modelEntryIndex].kawaiType;
        if (matrixKawaiType == KAWAI_COLOR_BELOW_LEVEL || matrixKawaiType == KAWAI_COLOR_FADE_BELOW_LEVEL ||
            matrixKawaiType == KAWAI_SPLASH || matrixKawaiType == KAWAI_COLOR_GRADIENT ||
            matrixKawaiType == KAWAI_CLIP_PLANE) {
            identity.m[0][0] = identity.m[1][1] = identity.m[2][2] = 4096;
            identity.m[0][1] = identity.m[0][2] = identity.m[1][0] = identity.m[1][2] = identity.m[2][0] =
                identity.m[2][1] = identity.t[0] = identity.t[1] = identity.t[2] = 0;
            *getScratchAddr(0) = KAWAI_MOVE_BONES | KAWAI_PLACE_MODEL;
            KawaiBuildBoneMatrices(&MODEL_LIST(g_FieldModelData)[models[i].modelEntryIndex], &identity,
                                   g_FieldEntity[i].activeAnimId,
                                   g_FieldEntity[i].animCurrentFrame >> ANIM_FRAME_SHIFT);
            // A copy of the struct does not match
            matrixDst = (u32*)MODEL_MATRICES(&MODEL_LIST(g_FieldModelData)[models[i].modelEntryIndex]);
            matrixSrc = (u32*)&g_FieldCamera->lookAt;
            matrixDst[0] = matrixSrc[0];
            matrixDst[1] = matrixSrc[1];
            matrixDst[2] = matrixSrc[2];
            matrixDst[3] = matrixSrc[3];
            matrixDst[4] = matrixSrc[4];
            matrixDst[5] = matrixSrc[5];
            matrixDst[6] = matrixSrc[6];
            matrixDst[7] = matrixSrc[7];
        } else {
            *getScratchAddr(0) = KAWAI_MOVE_BONES | KAWAI_PLACE_MODEL;
            KawaiBuildBoneMatrices(&MODEL_LIST(g_FieldModelData)[models[i].modelEntryIndex], &g_FieldCamera->lookAt,
                                   g_FieldEntity[i].activeAnimId,
                                   g_FieldEntity[i].animCurrentFrame >> ANIM_FRAME_SHIFT);
        }
    }

    for (i = 0; i < g_FieldState.modelCount; i++) {
        if (models[i].modelEntryIndex == NO_MODEL) {
            continue;
        }
        // Without the offset, unlike above: near the limit a model can be drawn with the matrices of an older frame.
        pos.vx = FROM_FIXED(g_FieldEntity[i].posX);
        pos.vy = FROM_FIXED(g_FieldEntity[i].posY);
        pos.vz = FROM_FIXED(g_FieldEntity[i].posZ) - 10;

        if (FieldCalcWorldToScreenPos(&pos, &screenPos) >= MAX_MODEL_DEPTH) {
            continue;
        }
        kawaiType = MODEL_LIST(g_FieldModelData)[models[i].modelEntryIndex].kawaiType;
        if (kawaiType == KAWAI_COLOR_BELOW_LEVEL || kawaiType == KAWAI_COLOR_FADE_BELOW_LEVEL ||
            kawaiType == KAWAI_SPLASH || kawaiType == KAWAI_COLOR_GRADIENT || kawaiType == KAWAI_CLIP_PLANE) {
            KawaiDrawModel(&MODEL_LIST(g_FieldModelData)[models[i].modelEntryIndex]);
        } else {
            MODEL_LIST(g_FieldModelData)[models[i].modelEntryIndex].kawaiType = KAWAI_NONE;
            KawaiDrawModel(&MODEL_LIST(g_FieldModelData)[models[i].modelEntryIndex]);
            MODEL_LIST(g_FieldModelData)[models[i].modelEntryIndex].kawaiType = kawaiType;
        }
    }

    for (i = 0; i < g_FieldState.modelCount; i++) {
        if (models[i].modelEntryIndex != NO_MODEL && g_FieldEntity[i].kawaiState == KAWAI_REQUESTED) {
            pos.vx = FROM_FIXED(g_FieldEntity[i].posX);
            pos.vy = FROM_FIXED(g_FieldEntity[i].posY);
            pos.vz = FROM_FIXED(g_FieldEntity[i].posZ) - 10;
            if (FieldCalcWorldToScreenPos(&pos, &screenPos) < MAX_MODEL_DEPTH) {
                if (KawaiExecute(&MODEL_LIST(g_FieldModelData)[models[i].modelEntryIndex], g_FieldEntity[i].kawaiParams,
                                 models[i].modelEntryIndex, &g_FieldCamera->lookAt) == 1) {
                    g_FieldEntity[i].kawaiState = KAWAI_FINISHED;
                }
            }
        }
    }

    for (i = 0; i < g_FieldState.modelCount; i++) {
        if (models[i].modelEntryIndex != NO_MODEL && g_FieldEntity[i].blinkOff != 1) {
            // Both eyes, the mouth and the model. The eyes: 1 open, 2 closed for one frame.
            if (!g_FieldEntity[i].blinkTimer) {
                faceParams[0] = 2;
                blinkRandomIndex = g_BlinkRandomIndex++;
                faceParams[1] = 2;
                faceParams[2] = 0;
                faceParams[3] = models[i].modelEntryIndex;
                g_FieldEntity[i].blinkTimer = (g_RandomTable[blinkRandomIndex] & 0x1F) + 64;
            } else {
                faceParams[0] = 1;
                faceParams[1] = 1;
                faceParams[2] = 0;
                faceParams[3] = models[i].modelEntryIndex;
                g_FieldEntity[i].blinkTimer--;
            }
            // The original takes model i, another one or none at all once an entry of the loader is not used.
            KawaiLoadEyesMouthTexToVram(&MODEL_LIST(g_FieldModelData)[models[i].modelEntryIndex], faceParams);
        }
    }
}

void DebugRunEveryLoop(void) {}

void FieldCameraAssign(void) {
    if (g_FieldMoviePlaying == 0 || g_FieldState.movieCamDisabled == 1) {
        g_FieldCamera = FIELD_SECTION(FieldCamera, g_FieldCameraP);
    } else {
        g_FieldCamera = g_MovieCamera;
    }
}

void FieldUpdateMovieStream(void) {
    if (g_FieldPreloadState == PRELOAD_READING) {
        if (!SystemCdromReadChain()) {
            g_FieldPreloadState = PRELOAD_DONE;
        }
        return;
    }
    if (g_FieldState.eventCmd == EVTCMD_ABORT_MOVIE) {
        SysMovieAbortPlay();
        g_FieldMoviePlaying = 0;
        g_FieldMovieLoaded = 0;
        g_FieldState.eventCmdState = EVTCMDST_DONE;
        return;
    }
    switch (SystemCdromReadChain()) {
    case CDOP_IDLE:
        if (g_FieldState.eventCmd == EVTCMD_LOAD_MOVIE && g_FieldState.eventCmdState == EVTCMDST_IDLE) {
            SysMoviePlay(g_HostPacketPool, g_FieldState.eventCmdParam); // the original: behind the models
            g_FieldState.eventCmdState = EVTCMDST_ACTIVE;
            g_FieldMovieLoaded = 1;
        }
        if (g_FieldMoviePlaying == 1) {
            g_FieldMovieJustEnded = 1;
            g_FieldMoviePlaying = 0;
            g_FieldMovieLoaded = 0;
            g_FieldState.eventCmdState = EVTCMDST_DONE;
        }
        break;
    case CDOP_MOVIE_READY:
        if (g_FieldState.eventCmd == EVTCMD_LOAD_MOVIE) {
            g_FieldState.eventCmdState = EVTCMDST_DONE;
        }
        if (g_FieldState.eventCmd == EVTCMD_PLAY_MOVIE) {
            g_FieldState.eventCmdState = EVTCMDST_ACTIVE;
            SysMovieStartPlay();
            g_FieldMoviePlaying = 1;
        }
        break;
    }
}
