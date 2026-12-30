//! PSYQ=3.3 CC1=2.6.3

#include <game.h>
#include <libetc.h>
#include <gte_ext.h>
#include <gtemac.h>
#include <gte.h>
#include "field/field_private.h"

#define KAWAI_PART_MODEL 1
#define KAWAI_PART_LIGHT 2
#define KAWAI_PART_CLIP 3

typedef struct {
    u8 modelCount; // only written
    u8 unused;
    u8 modelParams[15][2];
} FieldKawaiState;

typedef struct {
    s16 r;
    s16 g;
    s16 b;
    s16 targetR;
    s16 targetG;
    s16 targetB;
    s16 stepR;
    s16 stepG;
    s16 stepB;
    u8 flags;
    u8 finished;
} FieldKawaiColorFade;

typedef struct {
    s16 r;
    s16 g;
    s16 b;
    s16 level;
    s16 targetR;
    s16 targetG;
    s16 targetB;
    s16 targetLevel;
    s16 stepR;
    s16 stepG;
    s16 stepB;
    s16 stepLevel;
    u8 flags;
    u8 finished;
} FieldKawaiColorFadeBelowLvl;

typedef struct {
    u8 ambient[3];
    u8 lightColors[3][3];
    s16 lightMatrix[3][3];
} FieldKawaiLighting;

typedef struct {
    s16 r;
    s16 g;
    s16 b;
    s16 level;
    s16 targetR;
    s16 targetG;
    s16 targetB;
    s16 targetLevel;
    u8 flags;
} FieldKawaiGradient;

typedef struct {
    s16 level;
    s16 r;
    s16 g;
    s16 b;
    s16 frame;
    s16 timer;
    u8 flags;
} FieldKawaiSplash;

typedef struct {
    s16 phase;
    s16 timer;
    s16 state;
    s16 phaseStep;
    s16 r;
    s16 g;
    s16 b;
    s16 waitFrames;
    s16 radius; // reach of the light; the shifts give the size of the orbit
    s16 xShift;
    s16 yShift;
    s16 zShift;
    s16 zPhaseShift;
    s16 zOffset;
} FieldKawaiPointLight;

// What an effect keeps for a model from its KAWAI_START on.
typedef union {
    FieldKawaiColorFade colorFade;
    FieldKawaiColorFadeBelowLvl colorFadeBelowLvl;
    FieldKawaiLighting lighting;
    FieldKawaiGradient gradient;
    FieldKawaiSplash splash;
    FieldKawaiPointLight pointLight;
    KawaiClipPlane clipPlane;
    u32 words[15];
} FieldKawaiData;

typedef struct {
    FieldKawaiState state;
    u8 params[32];
    FieldKawaiData data[16];
} FieldKawaiWorkspace;

// First parameter of the effects that run for several frames.
enum { KAWAI_START, KAWAI_RUN, KAWAI_STOP };

// Flags of the effects below a level, in KAWAI_PART_FLAGS.
#define LEVEL_PER_VERTEX 1  // compare every vertex, not the average, of a polygon with a colour for each corner
#define LEVEL_ALL_PACKETS 2 // also the packets that are in no ordering table
#define LEVEL_ALONG_Y 4     // the level is a y, not a z

// Colours and directions of the three lights for the GTE, see KAWAI_LIGHT_COLOR
#define KAWAI_LOAD_LIGHTS(params, color, direction)                                                                    \
    color = (MATRIX*)getScratchAddr(128);                                                                              \
    color->m[0][0] = (params)[KAWAI_LIGHT_COLOR(0) + 0] << 4;                                                          \
    color->m[1][0] = (params)[KAWAI_LIGHT_COLOR(0) + 1] << 4;                                                          \
    color->m[2][0] = (params)[KAWAI_LIGHT_COLOR(0) + 2] << 4;                                                          \
    color->m[0][1] = (params)[KAWAI_LIGHT_COLOR(1) + 0] << 4;                                                          \
    color->m[1][1] = (params)[KAWAI_LIGHT_COLOR(1) + 1] << 4;                                                          \
    color->m[2][1] = (params)[KAWAI_LIGHT_COLOR(1) + 2] << 4;                                                          \
    color->m[0][2] = (params)[KAWAI_LIGHT_COLOR(2) + 0] << 4;                                                          \
    color->m[1][2] = (params)[KAWAI_LIGHT_COLOR(2) + 1] << 4;                                                          \
    color->m[2][2] = (params)[KAWAI_LIGHT_COLOR(2) + 2] << 4;                                                          \
    color->t[0] = color->t[1] = color->t[2] = 0;                                                                       \
    gte_SetColorMatrix(color);                                                                                         \
    direction.m[0][0] = KAWAI_READ_S16(params, KAWAI_LIGHT_DIR(0, 0));                                                 \
    direction.m[0][1] = KAWAI_READ_S16(params, KAWAI_LIGHT_DIR(0, 1));                                                 \
    direction.m[0][2] = KAWAI_READ_S16(params, KAWAI_LIGHT_DIR(0, 2));                                                 \
    direction.m[1][0] = KAWAI_READ_S16(params, KAWAI_LIGHT_DIR(1, 0));                                                 \
    direction.m[1][1] = KAWAI_READ_S16(params, KAWAI_LIGHT_DIR(1, 1));                                                 \
    direction.m[1][2] = KAWAI_READ_S16(params, KAWAI_LIGHT_DIR(1, 2));                                                 \
    direction.m[2][0] = KAWAI_READ_S16(params, KAWAI_LIGHT_DIR(2, 0));                                                 \
    direction.m[2][1] = KAWAI_READ_S16(params, KAWAI_LIGHT_DIR(2, 1));                                                 \
    direction.m[2][2] = KAWAI_READ_S16(params, KAWAI_LIGHT_DIR(2, 2));                                                 \
    direction.t[0] = direction.t[1] = direction.t[2] = 0

#define KAWAI_PART_LEVEL (*(s16*)getScratchAddr(129))
#define KAWAI_GRADIENT_FLAGS (*getScratchAddr(251))
// The other values of the FieldKawaiGradient being applied.
#define KAWAI_GRADIENT_R (((s16*)getScratchAddr(252))[0])
#define KAWAI_GRADIENT_G (((s16*)getScratchAddr(252))[1])
#define KAWAI_GRADIENT_B (((s16*)getScratchAddr(252))[2])
#define KAWAI_GRADIENT_LEVEL (((s16*)getScratchAddr(252))[3])
#define KAWAI_GRADIENT_TARGET_R (((s16*)getScratchAddr(252))[4])
#define KAWAI_GRADIENT_TARGET_G (((s16*)getScratchAddr(252))[5])
#define KAWAI_GRADIENT_TARGET_B (((s16*)getScratchAddr(252))[6])
#define KAWAI_GRADIENT_TARGET_LEVEL (((s16*)getScratchAddr(252))[7])
#define KAWAI_READ_U16(params, offset) ((params)[(offset)] | ((params)[(offset) + 1] << 8))

// FieldKawaiGradient.flags: the axis the gradient follows and whether it is one of the view.
#define GRADIENT_AXIS 0xC
#define GRADIENT_AXIS_X 0
#define GRADIENT_AXIS_Y 4
#define GRADIENT_AXIS_Z 8
#define GRADIENT_VIEW 0x10

// Every entry in the KAWAI opcode table takes the same model and parameter block.
typedef s32 FieldKawaiCommand(FieldModel* model, u8* params);
typedef FieldKawaiCommand* FieldKawaiHandler;

static FieldKawaiCommand KawaiSetModelTransparency, KawaiFadeModelColor, KawaiColorFadeBelowLvl;
#ifdef KAWAI_PART
#define KAWAI_SHARED // WORLD calls these two from another file
#else
#define KAWAI_SHARED static
#endif
KAWAI_SHARED FieldKawaiCommand KawaiSetCustomLightToModelPkts, KawaiClipByPlane;
static FieldKawaiCommand KawaiSetLightingToModelPkts, KawaiSetCustomLighting;
static FieldKawaiCommand KawaiDirectionalColorGradient, KawaiAnimatedPointLight;
static FieldKawaiCommand KawaiSetColorToPktsBelowLvl, KawaiSetSplashToPktsBelowLvl;
static FieldKawaiCommand KawaiSetPartAttribute;

// Lighting and vertex colours
static void KawaiAddColorToPart(FieldModelPart* part, s16 r, s16 g, s16 b);
static void KawaiSetColorToPartPktsBelowLvl(FieldModelPart* part, s16 r, s16 g, s16 b);
static void KawaiSetLightingToPartPkts(FieldModelPart* part, s16* light);
static void KawaiSetVertexColorFromLighting(FieldModelPart* part);
static void KawaiLightingApplyToPolyColor(FieldModelPart* part, s32 force);

// Clipping, splashes and gradients
static void KawaiRenderClippedPart(FieldModelPart* part, SVECTOR* normal, MATRIX* toPlane, MATRIX* fromPlane);
static void KawaiInitSplashPkts(FieldModel* model, s32 slot);
static void KawaiGradientColor(FieldModelPart* part);

#ifdef KAWAI_PART // the world map takes only the parts for models and lights
SVECTOR g_KawaiNormals[240];
extern FieldKawaiWorkspace g_KawaiWork;
extern KawaiClippedVertex* g_KawaiClippedVertices;
#else

static FieldKawaiHandler s_KawaiHandlers[14] = {
    KawaiLoadEyesMouthTexToVram,
    KawaiSetModelTransparency,
    KawaiAddColorToModel,
    KawaiSetCustomLightToModelPkts,
    KawaiSetColorToPktsBelowLvl,
    KawaiSetLightingToModelPkts,
    KawaiFadeModelColor,
    KawaiSetCustomLighting,
    KawaiColorFadeBelowLvl,
    KawaiSetSplashToPktsBelowLvl,
    KawaiSetPartAttribute,
    KawaiDirectionalColorGradient,
    KawaiClipByPlane,
    KawaiAnimatedPointLight,
};
u8 g_KawaiBufferIndex[1] = {0};
// Not used
u8 g_KawaiParam0 = 12;
u8 g_KawaiParam1 = 14;
FieldRenderData* g_FieldCurrentRenderData = NULL;
FieldKawaiHandler* g_KawaiHandlers = s_KawaiHandlers;
s16 g_FieldSinCosTable[256][2] = {
#include "field_kawai_sin_cos.inc"
};
SVECTOR g_KawaiNormals[240] = {
#include "field_kawai_normals.inc"
};
FieldFaceTextureHeader* g_FieldFaceTextureData = FACE_TEXTURE_DATA;
// Pictures of the eyes and the mouth of every face; NO_FACE_TEXTURE is an empty one. The last row is for models
// without a face. The mouth of face 4 is one picture too far, 38 and 39 for 37 and 38, but all three are empty.
u8 g_KawaiEyeTextures[34][7] = {
    {NO_FACE_TEXTURE, 0, 1, 2, 3, 4, 7},
    {NO_FACE_TEXTURE, 8, 9, 10, 11, 12, 15},
    {NO_FACE_TEXTURE, 16, 17, 18, 19, 20, 23},
    {NO_FACE_TEXTURE, 24, 25, 26, 27, 28, 31},
    {NO_FACE_TEXTURE, 32, 33, 34, 35, 36, 39},
    {NO_FACE_TEXTURE, 40, 41, 42, 43, 44, 47},
    {NO_FACE_TEXTURE, 48, 49, 50, 51, 52, 55},
    {NO_FACE_TEXTURE, 56, 57, 58, 59, 60, 63},
    {NO_FACE_TEXTURE, 64, 65, 66, 67, 68, 71},
    {NO_FACE_TEXTURE, 72, 73, 74, 75, 76, 79},
    {NO_FACE_TEXTURE, 80, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 82, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 84, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 86, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 88, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 90, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 92, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 94, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 96, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 98, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 100, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 102, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 104, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 106, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 108, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 110, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 112, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 114, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 116, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 118, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 120, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 122, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 124, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE},
};
u8 g_KawaiMouthTextures[34][3] = {
    {NO_FACE_TEXTURE, 5, 6},
    {NO_FACE_TEXTURE, 13, 14},
    {NO_FACE_TEXTURE, 21, 22},
    {NO_FACE_TEXTURE, 29, 30},
    {NO_FACE_TEXTURE, 38, 39},
    {NO_FACE_TEXTURE, 45, 46},
    {NO_FACE_TEXTURE, 53, 54},
    {NO_FACE_TEXTURE, 61, 62},
    {NO_FACE_TEXTURE, 69, 70},
    {NO_FACE_TEXTURE, 77, 78},
    {NO_FACE_TEXTURE, 81, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 83, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 85, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 87, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 89, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 91, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 93, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 95, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 97, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 99, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 101, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 103, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 105, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 107, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 109, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 111, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 113, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 115, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 117, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 119, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 121, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 123, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, 125, NO_FACE_TEXTURE},
    {NO_FACE_TEXTURE, NO_FACE_TEXTURE, NO_FACE_TEXTURE},
};
FieldKawaiWorkspace g_KawaiWork = {
    {
        0,
        0,
        {
            {0},
        },
    },
    {0},
    {
        {0},
    },
};
KawaiClippedVertex* g_KawaiClippedVertices = KAWAI_CLIPPED_VERTICES;
FieldSplashEntry* g_FieldKawaiSplashEntries = NULL;
u8* g_FieldModelLoadCursor = NULL;

void KawaiClearData(void) {
    s32 count;
    s32 i;
    FieldKawaiState* state = &g_KawaiWork.state;

    count = 16;
    state->modelCount = count;
    // The last pass is past the table and clears the first two bytes of the params.
    for (i = 0; i < count; i++) {
        state->modelParams[i][0] = 0;
        state->modelParams[i][1] = 0;
    }
}

#define KAWAI_CALL(params) g_KawaiHandlers[model->kawaiType](model, params)

s32 KawaiExecute(FieldModel* model, u8* params, s32 slot, MATRIX* matrix) {
    if (g_KawaiPointLightState[slot] >= POINT_LIGHT_INIT && g_KawaiPointLightState[slot] <= POINT_LIGHT_ON &&
        model->kawaiType != KAWAI_POINT_LIGHT) {
        model->kawaiType = KAWAI_POINT_LIGHT;
        g_KawaiPointLightState[slot] = POINT_LIGHT_OFF;
    }
    if (model->kawaiType == KAWAI_NONE) {
        FieldModelPart* parts = (FieldModelPart*)(MODEL_DATA(model) + model->partsOffset);
        s32 i;
        for (i = 0; i < model->partCount; i++) {
            parts[i].visible = 1;
        }
        return 1;
    }
    switch (model->kawaiType) {
    case KAWAI_EYES_MOUTH:
        params[3] = slot;
        KAWAI_CALL(params);
        model->kawaiType = KAWAI_NONE;
        return 1;
    case KAWAI_COLOR_FADE:
    case KAWAI_CUSTOM_LIGHTING:
    case KAWAI_COLOR_FADE_BELOW_LEVEL:
    case KAWAI_SPLASH:
    case KAWAI_COLOR_GRADIENT:
    case KAWAI_CLIP_PLANE: {
        FieldKawaiState* state = &g_KawaiWork.state;
        if (params[0] == KAWAI_START) {
            state->modelParams[slot][0] = KAWAI_START;
            state->modelParams[slot][1] = slot;
            params[1] = slot;
            return KAWAI_CALL(params);
        }
        if (state->modelParams[slot][0] == KAWAI_RUN) {
            return KAWAI_CALL(state->modelParams[slot]);
        }
        if (params[0] == KAWAI_RUN) {
            state->modelParams[slot][0] = KAWAI_RUN;
            state->modelParams[slot][1] = slot;
            return KAWAI_CALL(state->modelParams[slot]);
        }
        return 1;
    }
    case KAWAI_TRANSPARENCY:
    case KAWAI_COLOR:
    case KAWAI_CUSTOM_LIGHT:
    case KAWAI_COLOR_BELOW_LEVEL:
    case KAWAI_PART_ATTRIBUTE:
        KAWAI_CALL(params);
        model->kawaiType = KAWAI_NONE;
        return 1;
    case KAWAI_LIGHTING: {
        SVECTOR* position = (SVECTOR*)getScratchAddr(128);
        SVECTOR* transformed = (SVECTOR*)getScratchAddr(130);
        u8* lightParams = g_KawaiWork.params;
        position->vx = KAWAI_READ_S16(params, 0);
        position->vy = KAWAI_READ_S16(params, 2);
        position->vz = KAWAI_READ_S16(params, 4);
        gte_SetRotMatrix(matrix);
        gte_SetTransMatrix(matrix);
        gte_ldv0(position);
        gte_rt();
        gte_stsv(transformed);
        KAWAI_WRITE_S16(lightParams, 0, transformed->vx);
        KAWAI_WRITE_S16(lightParams, 2, transformed->vy);
        KAWAI_WRITE_S16(lightParams, 4, transformed->vz);
        KAWAI_WRITE_S16(lightParams, 6, KAWAI_READ_S16(params, 6));
        KAWAI_WRITE_S16(lightParams, 8, KAWAI_READ_S16(params, 8));
        KAWAI_WRITE_S16(lightParams, 10, KAWAI_READ_S16(params, 10));
        KAWAI_WRITE_S16(lightParams, 12, KAWAI_READ_S16(params, 12));
        KAWAI_WRITE_S16(lightParams, 14, KAWAI_READ_S16(params, 14));
        KAWAI_WRITE_S16(lightParams, 16, KAWAI_READ_S16(params, 16));
        KAWAI_WRITE_S16(lightParams, 18, KAWAI_READ_S16(params, 18));
        KAWAI_CALL(lightParams);
        model->kawaiType = KAWAI_NONE;
        return 1;
    }
    case KAWAI_POINT_LIGHT: {
        u8* lightParams = g_KawaiWork.params;
        FieldKawaiState* state = &g_KawaiWork.state;
        if (params[0] == KAWAI_STOP) {
            s32 i;
            FieldModelPart* parts = (FieldModelPart*)(MODEL_DATA(model) + model->partsOffset);
            MATRIX* partMatrices = MODEL_MATRICES(model);
            g_KawaiPointLightState[slot] = POINT_LIGHT_OFF;
            model->kawaiType = KAWAI_NONE;
            state->modelParams[slot][0] = KAWAI_START;
            for (i = 0; i < model->partCount; i++) {
                parts[i].visible = 1;
                gte_SetRotMatrix(&partMatrices[parts[i].boneIndex]);
                gte_SetTransMatrix(&partMatrices[parts[i].boneIndex]);
                KawaiDrawPart(&parts[i]);
            }
            return 0;
        }
        if (state->modelParams[slot][0] == KAWAI_RUN) {
            g_KawaiPointLightState[slot] = POINT_LIGHT_ON;
            lightParams[0] = KAWAI_RUN;
        } else if (g_KawaiPointLightState[slot] == POINT_LIGHT_OFF) {
            g_KawaiPointLightState[slot] = POINT_LIGHT_INIT;
            lightParams[0] = KAWAI_START;
        } else if (g_KawaiPointLightState[slot] == POINT_LIGHT_INIT) {
            g_KawaiPointLightState[slot] = POINT_LIGHT_ON;
            state->modelParams[slot][0] = KAWAI_RUN;
            state->modelParams[slot][1] = slot;
            lightParams[0] = KAWAI_RUN;
        }
        lightParams[1] = slot;
        KAWAI_WRITE_S16(lightParams, 2, matrix->m[0][0]);
        KAWAI_WRITE_S16(lightParams, 4, matrix->m[0][1]);
        KAWAI_WRITE_S16(lightParams, 6, matrix->m[0][2]);
        KAWAI_WRITE_S16(lightParams, 8, matrix->m[1][0]);
        KAWAI_WRITE_S16(lightParams, 10, matrix->m[1][1]);
        KAWAI_WRITE_S16(lightParams, 12, matrix->m[1][2]);
        KAWAI_WRITE_S16(lightParams, 14, matrix->m[2][0]);
        KAWAI_WRITE_S16(lightParams, 16, matrix->m[2][1]);
        KAWAI_WRITE_S16(lightParams, 18, matrix->m[2][2]);
        // written twice
        KAWAI_WRITE_S16(lightParams, 14, matrix->m[2][0]);
        KAWAI_WRITE_S16(lightParams, 16, matrix->m[2][1]);
        KAWAI_WRITE_S16(lightParams, 18, matrix->m[2][2]);
        KAWAI_WRITE_S32(lightParams, 20, matrix->t[0]);
        KAWAI_WRITE_S32(lightParams, 24, matrix->t[1]);
        KAWAI_WRITE_S32(lightParams, 28, matrix->t[2]);
        KAWAI_CALL(lightParams);
        return 0;
    }
    }
    return 1;
}

#endif
#if !defined(KAWAI_PART) || KAWAI_PART == KAWAI_PART_LIGHT
KAWAI_SHARED s32 KawaiSetCustomLightToModelPkts(FieldModel* model, u8* params) {
    MATRIX direction;
    MATRIX* partMatrices;
    FieldModelPart* parts;
    u32 i;
    MATRIX* color;

    parts = (FieldModelPart*)(MODEL_DATA(model) + model->partsOffset);
    partMatrices = MODEL_MATRICES(model);
    gte_SetBackColor(params[0], params[1], params[2]);
    KAWAI_LOAD_LIGHTS(params, color, direction);
    for (i = 0; i < model->partCount; i++) {
        if (parts[i].visible) {
            MATRIX* light = (MATRIX*)getScratchAddr(136);
            gte_CompMatrix(&direction, &partMatrices[parts[i].boneIndex], light);
            gte_SetLightMatrix(light);
        }
        KawaiSetVertexColorFromLighting(&parts[i]);
    }
    return 1;
}

// The tests of the tag should be IS_PACKET_LINKED: a tag is never 0, so the packets that are not drawn are lit too.
static void KawaiSetVertexColorFromLighting(FieldModelPart* part) {
    u8* packets;
    SVECTOR* normalTable;
    u8* polygons;
    u32 counts, count, i, j;

    normalTable = g_KawaiNormals;
    packets = PART_PACKETS(part);
    polygons = PART_DATA(part) + part->polygonsOffset;
    if (g_KawaiBufferIndex[0]) {
        packets += PART_PACKET_SIZE(part);
    }
    // The numbers of the polygons are bytes and read four at a time, here and in the other effects.
    counts = *(u32*)&part->polyGT4Count;
    count = counts & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_GT4), polygons += sizeof(FieldModelPolyGT4)) {
        POLY_GT4* poly = (POLY_GT4*)packets;
        if (getlen(poly)) {
            FieldModelPolyGT4* source = (FieldModelPolyGT4*)polygons;
            u8* output;
            u8 code = getcode(poly);
            for (j = 0, output = &poly->r0; j < 4; output += 12, j++) {
                gte_NormalColorCol(&normalTable[source->colors[j].normalIndex], &source->colors[j], output);
            }
            setcode(poly, code);
        }
    }
    count = (counts & 0xFF00) >> 8;
    for (i = 0; i < count; i++, packets += sizeof(POLY_GT3), polygons += sizeof(FieldModelPolyGT3)) {
        POLY_GT3* poly = (POLY_GT3*)packets;
        if (getlen(poly)) {
            FieldModelPolyGT3* source = (FieldModelPolyGT3*)polygons;
            u8* output;
            u8 code = getcode(poly);
            for (j = 0, output = &poly->r0; j < 3; output += 12, j++) {
                gte_NormalColorCol(&normalTable[source->colors[j].normalIndex], &source->colors[j], output);
            }
            setcode(poly, code);
        }
    }
    count = (counts >> 16) & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_FT4), polygons += sizeof(FieldModelPolyFT4)) {
        POLY_FT4* poly = (POLY_FT4*)packets;
        if (getlen(poly)) {
            FieldModelPolyFT4* source = (FieldModelPolyFT4*)polygons;
            u8 code = getcode(poly);
            u8* output = &poly->r0;
            gte_NormalColorCol(&normalTable[source->color.normalIndex], &source->color, output);
            setcode(poly, code);
        }
    }
    count = counts >> 24;
    for (i = 0; i < count; i++, packets += sizeof(POLY_FT3), polygons += sizeof(FieldModelPolyFT3)) {
        POLY_FT3* poly = (POLY_FT3*)packets;
        if (getlen(poly)) {
            FieldModelPolyFT3* source = (FieldModelPolyFT3*)polygons;
            u8 code = getcode(poly);
            u8* output = &poly->r0;
            gte_NormalColorCol(&normalTable[source->color.normalIndex], &source->color, output);
            setcode(poly, code);
        }
    }
    counts = *(u32*)&part->polyF3Count;
    count = counts & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_F3), polygons += sizeof(FieldModelPolyF3)) {
        POLY_F3* poly = (POLY_F3*)packets;
        if (getlen(poly)) {
            FieldModelPolyF3* source = (FieldModelPolyF3*)polygons;
            u8 code = getcode(poly);
            u8* output = &poly->r0;
            gte_NormalColorCol(&normalTable[source->color.normalIndex], &source->color, output);
            setcode(poly, code);
        }
    }
    count = (counts & 0xFF00) >> 8;
    for (i = 0; i < count; i++, packets += sizeof(POLY_F4), polygons += sizeof(FieldModelPolyF4)) {
        POLY_F4* poly = (POLY_F4*)packets;
        if (getlen(poly)) {
            FieldModelPolyF4* source = (FieldModelPolyF4*)polygons;
            u8 code = getcode(poly);
            u8* output = &poly->r0;
            gte_NormalColorCol(&normalTable[source->color.normalIndex], &source->color, output);
            setcode(poly, code);
        }
    }
    count = (counts >> 16) & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_G3), polygons += sizeof(FieldModelPolyG3)) {
        POLY_G3* poly = (POLY_G3*)packets;
        if (getlen(poly)) {
            FieldModelPolyG3* source = (FieldModelPolyG3*)polygons;
            u8* output;
            u8 code = getcode(poly);
            for (j = 0, output = &poly->r0; j < 3; output += 8, j++) {
                gte_NormalColorCol(&normalTable[source->colors[j].normalIndex], &source->colors[j], output);
            }
            setcode(poly, code);
        }
    }
    count = counts >> 24;
    for (i = 0; i < count; i++, packets += sizeof(POLY_G4), polygons += sizeof(FieldModelPolyG4)) {
        POLY_G4* poly = (POLY_G4*)packets;
        if (getlen(poly)) {
            FieldModelPolyG4* source = (FieldModelPolyG4*)polygons;
            u8* output;
            u8 code = getcode(poly);
            for (j = 0, output = &poly->r0; j < 4; output += 8, j++) {
                gte_NormalColorCol(&normalTable[source->colors[j].normalIndex], &source->colors[j], output);
            }
            setcode(poly, code);
        }
    }
}

#endif
#ifndef KAWAI_PART
#include "field_kawai_add_color.inc"

s32 KawaiLoadEyesMouthTexToVram(FieldModel* model, u8* params) {
    RECT rect;
    s32 slot;
    s32 x, y;
    u32* image;
    s32 textureIndex;

    slot = params[3]; // number of the model, though compared with the number of faces
    if (slot < NUM_FACES && model->textureFaceId < LEN(g_KawaiEyeTextures)) {
        textureIndex = params[0];
        image = (u32*)FACE_TEXTURE(g_KawaiEyeTextures[model->textureFaceId][textureIndex]);
        x = (slot % 4) * 16;
        y = (slot / 4) * 32 + 256;
        setRECT(&rect, x + 768, y, 8, 32);
        LoadImage(&rect, image);

        textureIndex = params[1];
        image = (u32*)FACE_TEXTURE(g_KawaiEyeTextures[model->textureFaceId][textureIndex]);
        setRECT(&rect, x + 776, y, 8, 32);
        LoadImage(&rect, image);

        textureIndex = params[2];
        image = (u32*)FACE_TEXTURE(g_KawaiMouthTextures[model->textureFaceId][textureIndex]);
        setRECT(&rect, (slot % 8) * 8 + 768, (slot / 8) * 32 + 416, 8, 32);
        LoadImage(&rect, image);
    }
    return 1;
}

#endif
#if !defined(KAWAI_PART) || KAWAI_PART == KAWAI_PART_MODEL
s32 KawaiLightingApplyToModel(FieldModel* model, u8* params) {
    MATRIX direction;
    MATRIX* partMatrices;
    FieldModelPart* parts;
    u32 i;
    MATRIX* color;
    s32 force;

    parts = (FieldModelPart*)(MODEL_DATA(model) + model->partsOffset);
    partMatrices = MODEL_MATRICES(model);
    // The casts are needed for the same code, here and in KawaiGradientColor.
    gte_SetBackColor((s32)params[0], (s32)params[1], (s32)params[2]);
    KAWAI_LOAD_LIGHTS(params, color, direction);
    force = params[KAWAI_LIGHT_FORCE];
    for (i = 0; i < model->partCount; i++) {
        if (parts[i].visible) {
            MATRIX* light = (MATRIX*)getScratchAddr(136);
            if (model->kawaiType != KAWAI_NONE) {
                MATRIX* transformedLight = (MATRIX*)getScratchAddr(144);
                gte_CompMatrix(partMatrices, &partMatrices[parts[i].boneIndex], light);
                gte_CompMatrix(&direction, light, transformedLight);
                gte_SetLightMatrix(transformedLight);
            } else {
                gte_CompMatrix(&direction, &partMatrices[parts[i].boneIndex], light);
                gte_SetLightMatrix(light);
            }
        }
        KawaiLightingApplyToPolyColor(&parts[i], force);
    }
    return 1;
}

static void KawaiLightingApplyToPolyColor(FieldModelPart* part, s32 force) {
    u8* polygons;
    SVECTOR* normalTable;
    CVECTOR* result;
    u32 counts, count, i, j;

    normalTable = g_KawaiNormals;
    result = (CVECTOR*)getScratchAddr(0);
    if ((*(u32*)PART_DATA(part) & PART_LIT) && !force) {
        return;
    }
    polygons = PART_DATA(part) + part->polygonsOffset;
    counts = *(u32*)&part->polyGT4Count;
    count = counts & 0xFF;
    for (i = 0; i < count; i++, polygons += sizeof(FieldModelPolyGT4)) {
        FieldModelPolyGT4* source = (FieldModelPolyGT4*)polygons;
        for (j = 0; j < 4; j++) {
            gte_NormalColorCol(&normalTable[source->colors[j].normalIndex], &source->colors[j].r, result);
            source->colors[j].r = result->r;
            source->colors[j].g = result->g;
            source->colors[j].b = result->b;
        }
    }
    count = (counts & 0xFF00) >> 8;
    for (i = 0; i < count; i++, polygons += sizeof(FieldModelPolyGT3)) {
        FieldModelPolyGT3* source = (FieldModelPolyGT3*)polygons;
        for (j = 0; j < 3; j++) {
            gte_NormalColorCol(&normalTable[source->colors[j].normalIndex], &source->colors[j].r, result);
            source->colors[j].r = result->r;
            source->colors[j].g = result->g;
            source->colors[j].b = result->b;
        }
    }
    count = (counts >> 16) & 0xFF;
    for (i = 0; i < count; i++, polygons += sizeof(FieldModelPolyFT4)) {
        FieldModelPolyFT4* source = (FieldModelPolyFT4*)polygons;
        gte_NormalColorCol(&normalTable[source->color.normalIndex], &source->color.r, result);
        source->color.r = result->r;
        source->color.g = result->g;
        source->color.b = result->b;
    }
    count = counts >> 24;
    for (i = 0; i < count; i++, polygons += sizeof(FieldModelPolyFT3)) {
        FieldModelPolyFT3* source = (FieldModelPolyFT3*)polygons;
        gte_NormalColorCol(&normalTable[source->color.normalIndex], &source->color.r, result);
        source->color.r = result->r;
        source->color.g = result->g;
        source->color.b = result->b;
    }
    counts = *(u32*)&part->polyF3Count;
    count = counts & 0xFF;
    for (i = 0; i < count; i++, polygons += sizeof(FieldModelPolyF3)) {
        FieldModelPolyF3* source = (FieldModelPolyF3*)polygons;
        gte_NormalColorCol(&normalTable[source->color.normalIndex], &source->color.r, result);
        source->color.r = result->r;
        source->color.g = result->g;
        source->color.b = result->b;
    }
    count = (counts & 0xFF00) >> 8;
    for (i = 0; i < count; i++, polygons += sizeof(FieldModelPolyF4)) {
        FieldModelPolyF4* source = (FieldModelPolyF4*)polygons;
        gte_NormalColorCol(&normalTable[source->color.normalIndex], &source->color.r, result);
        source->color.r = result->r;
        source->color.g = result->g;
        source->color.b = result->b;
    }
    count = (counts >> 16) & 0xFF;
    for (i = 0; i < count; i++, polygons += sizeof(FieldModelPolyG3)) {
        FieldModelPolyG3* source = (FieldModelPolyG3*)polygons;
        for (j = 0; j < 3; j++) {
            gte_NormalColorCol(&normalTable[source->colors[j].normalIndex], &source->colors[j].r, result);
            source->colors[j].r = result->r;
            source->colors[j].g = result->g;
            source->colors[j].b = result->b;
        }
    }
    count = counts >> 24;
    for (i = 0; i < count; i++, polygons += sizeof(FieldModelPolyG4)) {
        FieldModelPolyG4* source = (FieldModelPolyG4*)polygons;
        for (j = 0; j < 4; j++) {
            gte_NormalColorCol(&normalTable[source->colors[j].normalIndex], &source->colors[j].r, result);
            source->colors[j].r = result->r;
            source->colors[j].g = result->g;
            source->colors[j].b = result->b;
        }
    }
    *(u32*)PART_DATA(part) |= PART_LIT;
}

#endif
#ifndef KAWAI_PART
#include "field_kawai_semi_trans.inc"

static s32 KawaiSetColorToPktsBelowLvl(FieldModel* model, u8* params) {
    FieldModelPart* parts;
    u32 i;
    u8 count;
    s16 r, g, b;
    s16 level;
    s32 flags;

    count = model->partCount;
    parts = (FieldModelPart*)(MODEL_DATA(model) + model->partsOffset);
    r = KAWAI_READ_S16(params, 0);
    g = KAWAI_READ_S16(params, 2);
    b = KAWAI_READ_S16(params, 4);
    level = KAWAI_READ_S16(params, 6);
    flags = KAWAI_READ_S16(params, 8);
    for (i = 0; i < count; i++) {
        KAWAI_PART_LEVEL = level;
        KAWAI_PART_FLAGS = flags;
        gte_SetRotMatrix(&MODEL_MATRICES(model)[parts[i].boneIndex]);
        gte_SetTransMatrix(&MODEL_MATRICES(model)[parts[i].boneIndex]);
        KawaiSetColorToPartPktsBelowLvl(&parts[i], r, g, b);
    }
    return 1;
}

// The next vertex is read while the GTE turns the current one.
#define gte_FetchVertex(vertex, xy, z)                                                                                 \
    (fetchedXY = GteLoadW(GTE_AT(vertex, xy)), fetchedZ = GteLoadW(GTE_AT(vertex, z)))
#define gte_LoadFetchedVertex() (Psyz_GteDataWrite(0, fetchedXY), Psyz_GteDataWrite(1, fetchedZ))

// Adds the offsets to a colour: IR = the colour, MAC = the offsets, the sum goes into the colour FIFO.
#define BLEND_COLOR(color)                                                                                             \
    gte_LoadMAC(rOffset, gOffset, bOffset);                                                                            \
    gte_LoadPackedColor(color);                                                                                        \
    gte_nop();                                                                                                         \
    gte_nop();                                                                                                         \
    gte_gpl0_b()

// The colour of the next corner is read while the GTE blends the current one.
// A macro in a loop of its own: as plain statements the pointers are set before the levels are compared.
#define START_POLYGON(output, packet, source, polygon, vertex)                                                         \
    do {                                                                                                               \
        output = packet;                                                                                               \
        source = polygon;                                                                                              \
        vertex = 0;                                                                                                    \
    } while (0)
#define FETCH_COLOR(color, source) ((color) = GteLoadW((source) + 4))
#define gte_stRGB2(dst, offs) GteSwc2(22, GTE_AT(dst, offs))

// The effects below read packets and polygons as words: a polygon has the indices of its corners, then one colour or a
// colour for each corner; the first colour of a packet comes after its tag and shares its word with the code.
#define PACKET_COLOR offsetof(POLY_G4, r0)
#define PACKET_CODE offsetof(POLY_G4, code)

#define AVERAGE_LEVEL4(levels, indices)                                                                                \
    (((levels)[(indices) & 0xFF] + (levels)[((indices) >> 8) & 0xFF] + (levels)[((indices) >> 16) & 0xFF] +            \
      (levels)[(indices) >> 24]) /                                                                                     \
     4)
#define AVERAGE_LEVEL3(levels, indices)                                                                                \
    (((levels)[(indices) & 0xFF] + (levels)[((indices) >> 8) & 0xFF] + (levels)[((indices) >> 16) & 0xFF]) / 3)

static void KawaiSetColorToPartPktsBelowLvl(FieldModelPart* part, s16 r, s16 g, s16 b) {
    s32 unused[4]; // room in the stack frame
    s32 average;
    u32 i, j;
    u32 count;
    SVECTOR* vertices;
    u8* packets;
    u8* polygons;
    u32 counts;
    u32 color;
    u32 indices;
    u8 code;
    s32 rOffset, gOffset, bOffset;
    s32* levels;
    s32 flags;
    s16 level;
    u32 fetchedXY, fetchedZ;

    levels = (s32*)getScratchAddr(4);
    count = part->vertexCount;
    flags = KAWAI_PART_FLAGS;
    level = KAWAI_PART_LEVEL;
    vertices = (SVECTOR*)(PART_DATA(part) + 4);
    if (flags & LEVEL_ALONG_Y) {
        s32* output;
        SVECTOR* vertex = vertices;

        i = 0;
        if (count != 0) {
            output = (s32*)getScratchAddr(4);
            gte_FetchVertex(vertex, 0, 4);
            do {
                gte_LoadFetchedVertex();
                output++;
                i++;
                gte_rt_b();
                gte_FetchVertex(vertex, 8, 12);
                gte_stMAC2(output, -4);
                vertex++;
            } while (i < count);
        }
    } else {
        s32* output;
        SVECTOR* vertex = vertices;

        i = 0;
        if (count != 0) {
            output = (s32*)getScratchAddr(4);
            gte_FetchVertex(vertex, 0, 4);
            do {
                gte_LoadFetchedVertex();
                output++;
                i++;
                gte_rt_b();
                gte_FetchVertex(vertex, 8, 12);
                gte_stMAC3(output, -4);
                vertex++;
            } while (i < count);
        }
    }
    packets = PART_PACKETS(part);
    polygons = PART_DATA(part) + part->polygonsOffset;
    if (g_KawaiBufferIndex[0]) {
        packets += PART_PACKET_SIZE(part);
    }
    gte_lddp(16);
    rOffset = r << 4;
    gOffset = g << 4;
    bOffset = b << 4;

    if (flags & LEVEL_ALL_PACKETS) {
        counts = *(u32*)&part->polyGT4Count;
        count = counts & 0xFF;
        for (i = 0; i < count; i++, packets += sizeof(POLY_GT4), polygons += sizeof(FieldModelPolyGT4)) {
            indices = *(u32*)polygons;
            code = packets[PACKET_CODE];
            if (flags & LEVEL_PER_VERTEX) {
                u32 j;

                for (j = 0; j < 4; j++) {
                    u32 vertex = (indices >> (j * 8)) & 0xFF;
                    color = ((u32*)polygons)[j + 1];
                    if (levels[vertex] < level) {
                        BLEND_COLOR(color);
                        gte_strgb(packets + PACKET_COLOR + j * 12);
                    } else {
                        *(u32*)(packets + PACKET_COLOR + j * 12) = color;
                    }
                }
            } else if ((average = AVERAGE_LEVEL4(levels, indices)) < level) {
                for (j = 0; j < 4; j++) {
                    color = ((u32*)polygons)[j + 1];
                    BLEND_COLOR(color);
                    gte_strgb(packets + PACKET_COLOR + j * 12);
                }
            } else {
                for (j = 0; j < 4; j++) {
                    *(u32*)(packets + PACKET_COLOR + j * 12) = ((u32*)polygons)[j + 1];
                }
            }
            packets[PACKET_CODE] = code;
        }
        count = (counts & 0xFF00) >> 8;
        for (i = 0; i < count; i++, packets += sizeof(POLY_GT3), polygons += sizeof(FieldModelPolyGT3)) {
            indices = *(u32*)polygons;
            code = packets[PACKET_CODE];
            if (flags & LEVEL_PER_VERTEX) {
                u32 j;

                for (j = 0; j < 3; j++) {
                    u32 vertex = (indices >> (j * 8)) & 0xFF;
                    color = ((u32*)polygons)[j + 1];
                    if (levels[vertex] < level) {
                        BLEND_COLOR(color);
                        gte_strgb(packets + PACKET_COLOR + j * 12);
                    } else {
                        *(u32*)(packets + PACKET_COLOR + j * 12) = color;
                    }
                }
            } else if (AVERAGE_LEVEL3(levels, indices) < level) {
                for (j = 0; j < 3; j++) {
                    color = ((u32*)polygons)[j + 1];
                    BLEND_COLOR(color);
                    gte_strgb(packets + PACKET_COLOR + j * 12);
                }
            } else {
                for (j = 0; j < 3; j++) {
                    *(u32*)(packets + PACKET_COLOR + j * 12) = ((u32*)polygons)[j + 1];
                }
            }
            packets[PACKET_CODE] = code;
        }
        count = (counts >> 16) & 0xFF;
        for (i = 0; i < count; i++, packets += sizeof(POLY_FT4), polygons += sizeof(FieldModelPolyFT4)) {
            indices = *(u32*)polygons;
            code = packets[PACKET_CODE];
            if (AVERAGE_LEVEL4(levels, indices) < level) {
                color = *(u32*)(polygons + 4);
                BLEND_COLOR(color);
                gte_strgb(packets + PACKET_COLOR);
            } else {
                *(u32*)(packets + PACKET_COLOR) = *(u32*)(polygons + 4);
            }
            packets[PACKET_CODE] = code;
        }
        count = counts >> 24;
        for (i = 0; i < count; i++, packets += sizeof(POLY_FT3), polygons += sizeof(FieldModelPolyFT3)) {
            indices = *(u32*)polygons;
            code = packets[PACKET_CODE];
            if (AVERAGE_LEVEL3(levels, indices) < level) {
                color = *(u32*)(polygons + 4);
                BLEND_COLOR(color);
                gte_strgb(packets + PACKET_COLOR);
            } else {
                *(u32*)(packets + PACKET_COLOR) = *(u32*)(polygons + 4);
            }
            packets[PACKET_CODE] = code;
        }
        counts = *(u32*)&part->polyF3Count;
        count = counts & 0xFF;
        for (i = 0; i < count; i++, packets += sizeof(POLY_F3), polygons += sizeof(FieldModelPolyF3)) {
            indices = *(u32*)polygons;
            code = packets[PACKET_CODE];
            if (AVERAGE_LEVEL3(levels, indices) < level) {
                color = *(u32*)(polygons + 4);
                BLEND_COLOR(color);
                gte_strgb(packets + PACKET_COLOR);
            } else {
                *(u32*)(packets + PACKET_COLOR) = *(u32*)(polygons + 4);
            }
            packets[PACKET_CODE] = code;
        }
        count = (counts & 0xFF00) >> 8;
        for (i = 0; i < count; i++, packets += sizeof(POLY_F4), polygons += sizeof(FieldModelPolyF4)) {
            indices = *(u32*)polygons;
            code = packets[PACKET_CODE];
            if (AVERAGE_LEVEL4(levels, indices) < level) {
                color = *(u32*)(polygons + 4);
                BLEND_COLOR(color);
                gte_strgb(packets + PACKET_COLOR);
            } else {
                *(u32*)(packets + PACKET_COLOR) = *(u32*)(polygons + 4);
            }
            packets[PACKET_CODE] = code;
        }
        count = (counts >> 16) & 0xFF;
        for (i = 0; i < count; i++, packets += sizeof(POLY_G3), polygons += sizeof(FieldModelPolyG3)) {
            indices = *(u32*)polygons;
            code = packets[PACKET_CODE];
            if (flags & LEVEL_PER_VERTEX) {
                u32 j;

                for (j = 0; j < 3; j++) {
                    u32 vertex = (indices >> (j * 8)) & 0xFF;
                    color = ((u32*)polygons)[j + 1];
                    if (levels[vertex] < level) {
                        BLEND_COLOR(color);
                        gte_strgb(packets + PACKET_COLOR + j * 8);
                    } else {
                        *(u32*)(packets + PACKET_COLOR + j * 8) = color;
                    }
                }
            } else if (AVERAGE_LEVEL3(levels, indices) < level) {
                for (j = 0; j < 3; j++) {
                    color = ((u32*)polygons)[j + 1];
                    BLEND_COLOR(color);
                    gte_strgb(packets + PACKET_COLOR + j * 8);
                }
            } else {
                for (j = 0; j < 3; j++) {
                    *(u32*)(packets + PACKET_COLOR + j * 8) = ((u32*)polygons)[j + 1];
                }
            }
            packets[PACKET_CODE] = code;
        }
        count = counts >> 24;
        for (i = 0; i < count; i++, packets += sizeof(POLY_G4), polygons += sizeof(FieldModelPolyG4)) {
            indices = *(u32*)polygons;
            code = packets[PACKET_CODE];
            if (flags & LEVEL_PER_VERTEX) {
                u32 j;

                for (j = 0; j < 4; j++) {
                    u32 vertex = (indices >> (j * 8)) & 0xFF;
                    color = ((u32*)polygons)[j + 1];
                    if (levels[vertex] < level) {
                        BLEND_COLOR(color);
                        gte_strgb(packets + PACKET_COLOR + j * 8);
                    } else {
                        *(u32*)(packets + PACKET_COLOR + j * 8) = color;
                    }
                }
            } else if ((average = AVERAGE_LEVEL4(levels, indices)) < level) {
                for (j = 0; j < 4; j++) {
                    color = ((u32*)polygons)[j + 1];
                    BLEND_COLOR(color);
                    gte_strgb(packets + PACKET_COLOR + j * 8);
                }
            } else {
                for (j = 0; j < 4; j++) {
                    *(u32*)(packets + PACKET_COLOR + j * 8) = ((u32*)polygons)[j + 1];
                }
            }
            packets[PACKET_CODE] = code;
        }
    } else {
        counts = *(u32*)&part->polyGT4Count;
        count = counts & 0xFF;
        for (i = 0; i < count; i++, packets += sizeof(POLY_GT4), polygons += sizeof(FieldModelPolyGT4)) {
            if (IS_PACKET_LINKED(packets)) {
                indices = *(u32*)polygons;
                code = packets[PACKET_CODE];
                if (flags & LEVEL_PER_VERTEX) {
                    u32 j;

                    for (j = 0; j < 4; j++) {
                        u32 vertex = (indices >> (j * 8)) & 0xFF;
                        color = ((u32*)polygons)[j + 1];
                        if (levels[vertex] < level) {
                            BLEND_COLOR(color);
                            gte_strgb(packets + PACKET_COLOR + j * 12);
                        } else {
                            *(u32*)(packets + PACKET_COLOR + j * 12) = color;
                        }
                    }
                } else if ((average = AVERAGE_LEVEL4(levels, indices)) < level) {
                    for (j = 0; j < 4; j++) {
                        color = ((u32*)polygons)[j + 1];
                        BLEND_COLOR(color);
                        gte_strgb(packets + PACKET_COLOR + j * 12);
                    }
                } else {
                    for (j = 0; j < 4; j++) {
                        *(u32*)(packets + PACKET_COLOR + j * 12) = ((u32*)polygons)[j + 1];
                    }
                }
                packets[PACKET_CODE] = code;
            }
        }
        count = (counts & 0xFF00) >> 8;
        for (i = 0; i < count; i++, packets += sizeof(POLY_GT3), polygons += sizeof(FieldModelPolyGT3)) {
            if (IS_PACKET_LINKED(packets)) {
                indices = *(u32*)polygons;
                code = packets[PACKET_CODE];
                if (flags & LEVEL_PER_VERTEX) {
                    u32 j;

                    for (j = 0; j < 3; j++) {
                        u32 vertex = (indices >> (j * 8)) & 0xFF;
                        color = ((u32*)polygons)[j + 1];
                        if (levels[vertex] < level) {
                            BLEND_COLOR(color);
                            gte_strgb(packets + PACKET_COLOR + j * 12);
                        } else {
                            *(u32*)(packets + PACKET_COLOR + j * 12) = color;
                        }
                    }
                } else if (AVERAGE_LEVEL3(levels, indices) < level) {
                    for (j = 0; j < 3; j++) {
                        // BLEND_COLOR, but the colour is read after the offsets are set.
                        gte_LoadMAC(rOffset, gOffset, bOffset);
                        color = ((u32*)polygons)[j + 1];
                        gte_LoadPackedColor(color);
                        gte_nop();
                        gte_nop();
                        gte_gpl0_b();
                        gte_strgb(packets + PACKET_COLOR + j * 12);
                    }
                } else {
                    for (j = 0; j < 3; j++) {
                        *(u32*)(packets + PACKET_COLOR + j * 12) = ((u32*)polygons)[j + 1];
                    }
                }
                packets[PACKET_CODE] = code;
            }
        }
        count = (counts >> 16) & 0xFF;
        for (i = 0; i < count; i++, packets += sizeof(POLY_FT4), polygons += sizeof(FieldModelPolyFT4)) {
            if (IS_PACKET_LINKED(packets)) {
                indices = *(u32*)polygons;
                code = packets[PACKET_CODE];
                if (AVERAGE_LEVEL4(levels, indices) < level) {
                    color = *(u32*)(polygons + 4);
                    BLEND_COLOR(color);
                    gte_strgb(packets + PACKET_COLOR);
                } else {
                    *(u32*)(packets + PACKET_COLOR) = *(u32*)(polygons + 4);
                }
                packets[PACKET_CODE] = code;
            }
        }
        count = counts >> 24;
        for (i = 0; i < count; i++, packets += sizeof(POLY_FT3), polygons += sizeof(FieldModelPolyFT3)) {
            if (IS_PACKET_LINKED(packets)) {
                indices = *(u32*)polygons;
                code = packets[PACKET_CODE];
                if (AVERAGE_LEVEL3(levels, indices) < level) {
                    color = *(u32*)(polygons + 4);
                    BLEND_COLOR(color);
                    gte_strgb(packets + PACKET_COLOR);
                } else {
                    *(u32*)(packets + PACKET_COLOR) = *(u32*)(polygons + 4);
                }
                packets[PACKET_CODE] = code;
            }
        }
        counts = *(u32*)&part->polyF3Count;
        count = counts & 0xFF;
        for (i = 0; i < count; i++, packets += sizeof(POLY_F3), polygons += sizeof(FieldModelPolyF3)) {
            if (IS_PACKET_LINKED(packets)) {
                indices = *(u32*)polygons;
                code = packets[PACKET_CODE];
                if (AVERAGE_LEVEL3(levels, indices) < level) {
                    color = *(u32*)(polygons + 4);
                    BLEND_COLOR(color);
                    gte_strgb(packets + PACKET_COLOR);
                } else {
                    *(u32*)(packets + PACKET_COLOR) = *(u32*)(polygons + 4);
                }
                packets[PACKET_CODE] = code;
            }
        }
        count = (counts & 0xFF00) >> 8;
        for (i = 0; i < count; i++, packets += sizeof(POLY_F4), polygons += sizeof(FieldModelPolyF4)) {
            if (IS_PACKET_LINKED(packets)) {
                indices = *(u32*)polygons;
                code = packets[PACKET_CODE];
                if (AVERAGE_LEVEL4(levels, indices) < level) {
                    color = *(u32*)(polygons + 4);
                    BLEND_COLOR(color);
                    gte_strgb(packets + PACKET_COLOR);
                } else {
                    *(u32*)(packets + PACKET_COLOR) = *(u32*)(polygons + 4);
                }
                packets[PACKET_CODE] = code;
            }
        }
        count = (counts >> 16) & 0xFF;
        for (i = 0; i < count; i++, packets += sizeof(POLY_G3), polygons += sizeof(FieldModelPolyG3)) {
            if (IS_PACKET_LINKED(packets)) {
                indices = *(u32*)polygons;
                code = packets[PACKET_CODE];
                if (flags & LEVEL_PER_VERTEX) {
                    u8* output;
                    u8* source;

                    j = 0;
                    output = packets;
                    source = polygons;
                    FETCH_COLOR(color, source);
                    for (; (s32)j < 3; indices >>= 8) {
                        source += 4;
                        if (levels[indices & 0xFF] < level) {
                            gte_LoadMAC(rOffset, gOffset, bOffset);
                            gte_LoadPackedColor(color);
                            j++;
                            gte_nop();
                            gte_gpl0_b();
                            FETCH_COLOR(color, source);
                            gte_stRGB2(output, PACKET_COLOR);
                            output += 8;
                        } else {
                            *(u32*)(output + PACKET_COLOR) = color;
                            output += 8;
                            j++;
                            color = *(u32*)(source + 4);
                        }
                    }
                } else {
                    s32 vertex;
                    u8* output;
                    u8* source;
                    s32 sum;

                    sum = AVERAGE_LEVEL3(levels, indices);
                    START_POLYGON(output, packets + PACKET_COLOR, source, polygons, vertex);
                    average = sum;
                    if (average < level) {
                        FETCH_COLOR(color, source);
                        while (vertex < 3) {
                            gte_LoadMAC(rOffset, gOffset, bOffset);
                            gte_LoadPackedColor(color);
                            vertex++;
                            source += 4;
                            gte_gpl0_b();
                            color = *(u32*)(source + 4);
                            gte_strgb(output);
                            output += 8;
                        }
                    } else {
                        for (; vertex < 3; source += 4, vertex++) {
                            *(u32*)(packets + PACKET_COLOR + vertex * 8) = *(u32*)(source + 4);
                        }
                    }
                }
                packets[PACKET_CODE] = code;
            }
        }
        count = counts >> 24;
        for (i = 0; i < count; i++, packets += sizeof(POLY_G4), polygons += sizeof(FieldModelPolyG4)) {
            if (IS_PACKET_LINKED(packets)) {
                indices = *(u32*)polygons;
                code = packets[PACKET_CODE];
                if (flags & LEVEL_PER_VERTEX) {
                    u8* output;
                    u8* source;

                    j = 0;
                    output = packets;
                    source = polygons;
                    FETCH_COLOR(color, source);
                    for (; (s32)j < 4; indices >>= 8) {
                        if (levels[indices & 0xFF] < level) {
                            gte_LoadMAC(rOffset, gOffset, bOffset);
                            gte_LoadPackedColor(color);
                            j++;
                            source += 4;
                            gte_gpl0_b();
                            color = *(u32*)(source + 4);
                            gte_stRGB2(output, PACKET_COLOR);
                            output += 8;
                        } else {
                            *(u32*)(output + PACKET_COLOR) = color;
                            output += 8;
                            source += 4;
                            j++;
                            color = *(u32*)(source + 4);
                        }
                    }
                } else {
                    s32 j;

                    if ((average = AVERAGE_LEVEL4(levels, indices)) < level) {
                        for (j = 0; j < 4; j++) {
                            color = ((u32*)polygons)[j + 1];
                            BLEND_COLOR(color);
                            gte_strgb(packets + PACKET_COLOR + j * 8);
                        }
                    } else {
                        for (j = 0; j < 4; j++) {
                            *(u32*)(packets + PACKET_COLOR + j * 8) = ((u32*)polygons)[j + 1];
                        }
                    }
                }
                packets[PACKET_CODE] = code;
            }
        }
    }
}

static s32 KawaiFadeModelColor(FieldModel* model, u8* params) {
    u8* colorParams;
    FieldKawaiColorFade* fade;
    s32 finished;

    fade = &g_KawaiWork.data[params[1]].colorFade;
    switch (params[0]) {
    case KAWAI_START:
        fade->r = KAWAI_READ_S16(params, 2);
        fade->g = KAWAI_READ_S16(params, 4);
        fade->b = KAWAI_READ_S16(params, 6);
        fade->targetR = KAWAI_READ_S16(params, 8);
        fade->targetG = KAWAI_READ_S16(params, 10);
        fade->targetB = KAWAI_READ_S16(params, 12);
        fade->stepR = KAWAI_READ_S16(params, 14);
        fade->stepG = KAWAI_READ_S16(params, 16);
        fade->stepB = KAWAI_READ_S16(params, 18);
        fade->flags = params[20];
        fade->finished = 0;
        return 1;
    case KAWAI_RUN:
        finished = 0;
        colorParams = g_KawaiWork.params;
        KAWAI_WRITE_S16(colorParams, 0, fade->r);
        KAWAI_WRITE_S16(colorParams, 2, fade->g);
        KAWAI_WRITE_S16(colorParams, 4, fade->b);
        colorParams[6] = fade->flags;
        KawaiAddColorToModel(model, colorParams);
        if (!fade->finished) {
            fade->r += fade->stepR;
            if ((fade->stepR >= 0 && fade->r >= fade->targetR) || (fade->stepR < 0 && fade->r <= fade->targetR)) {
                finished |= 1;
                fade->r = fade->targetR;
            }
            fade->g += fade->stepG;
            if ((fade->stepG >= 0 && fade->g >= fade->targetG) || (fade->stepG < 0 && fade->g <= fade->targetG)) {
                finished |= 2;
                fade->g = fade->targetG;
            }
            fade->b += fade->stepB;
            if ((fade->stepB >= 0 && fade->b >= fade->targetB) || (fade->stepB < 0 && fade->b <= fade->targetB)) {
                finished |= 4;
                fade->b = fade->targetB;
            }
            if (finished == 7) {
                fade->finished++;
            }
            return 0;
        }
        break;
    }
    return 1;
}

static s32 KawaiSetCustomLighting(FieldModel* model, u8* params) {
    u8* lightParams;
    FieldKawaiLighting* lighting = &g_KawaiWork.data[params[1]].lighting;

    switch (params[0]) {
    case KAWAI_START:
        lighting->ambient[0] = params[2];
        lighting->ambient[1] = params[3];
        lighting->ambient[2] = params[4];
        lighting->lightColors[0][0] = params[5];
        lighting->lightColors[0][1] = params[6];
        lighting->lightColors[0][2] = params[7];
        lighting->lightColors[1][0] = params[8];
        lighting->lightColors[1][1] = params[9];
        lighting->lightColors[1][2] = params[10];
        lighting->lightColors[2][0] = params[11];
        lighting->lightColors[2][1] = params[12];
        lighting->lightColors[2][2] = params[13];
        lighting->lightMatrix[0][0] = KAWAI_READ_S16(params, 14);
        lighting->lightMatrix[0][1] = KAWAI_READ_S16(params, 16);
        lighting->lightMatrix[0][2] = KAWAI_READ_S16(params, 18);
        lighting->lightMatrix[1][0] = KAWAI_READ_S16(params, 20);
        lighting->lightMatrix[1][1] = KAWAI_READ_S16(params, 22);
        lighting->lightMatrix[1][2] = KAWAI_READ_S16(params, 24);
        lighting->lightMatrix[2][0] = KAWAI_READ_S16(params, 26);
        lighting->lightMatrix[2][1] = KAWAI_READ_S16(params, 28);
        lighting->lightMatrix[2][2] = KAWAI_READ_S16(params, 30);
        return 1;
    case KAWAI_RUN:
        lightParams = g_KawaiWork.params;
        lightParams[0] = lighting->ambient[0];
        lightParams[1] = lighting->ambient[1];
        lightParams[2] = lighting->ambient[2];
        lightParams[KAWAI_LIGHT_COLOR(0)] = lighting->lightColors[0][0];
        lightParams[KAWAI_LIGHT_COLOR(0) + 1] = lighting->lightColors[0][1];
        lightParams[KAWAI_LIGHT_COLOR(0) + 2] = lighting->lightColors[0][2];
        lightParams[KAWAI_LIGHT_COLOR(1)] = lighting->lightColors[1][0];
        lightParams[KAWAI_LIGHT_COLOR(1) + 1] = lighting->lightColors[1][1];
        lightParams[KAWAI_LIGHT_COLOR(1) + 2] = lighting->lightColors[1][2];
        lightParams[KAWAI_LIGHT_COLOR(2)] = lighting->lightColors[2][0];
        lightParams[KAWAI_LIGHT_COLOR(2) + 1] = lighting->lightColors[2][1];
        lightParams[KAWAI_LIGHT_COLOR(2) + 2] = lighting->lightColors[2][2];
        KAWAI_WRITE_S16(lightParams, KAWAI_LIGHT_DIR(0, 0), lighting->lightMatrix[0][0]);
        KAWAI_WRITE_S16(lightParams, KAWAI_LIGHT_DIR(0, 1), lighting->lightMatrix[0][1]);
        KAWAI_WRITE_S16(lightParams, KAWAI_LIGHT_DIR(0, 2), lighting->lightMatrix[0][2]);
        KAWAI_WRITE_S16(lightParams, KAWAI_LIGHT_DIR(1, 0), lighting->lightMatrix[1][0]);
        KAWAI_WRITE_S16(lightParams, KAWAI_LIGHT_DIR(1, 1), lighting->lightMatrix[1][1]);
        KAWAI_WRITE_S16(lightParams, KAWAI_LIGHT_DIR(1, 2), lighting->lightMatrix[1][2]);
        KAWAI_WRITE_S16(lightParams, KAWAI_LIGHT_DIR(2, 0), lighting->lightMatrix[2][0]);
        KAWAI_WRITE_S16(lightParams, KAWAI_LIGHT_DIR(2, 1), lighting->lightMatrix[2][1]);
        KAWAI_WRITE_S16(lightParams, KAWAI_LIGHT_DIR(2, 2), lighting->lightMatrix[2][2]);
        KawaiSetCustomLightToModelPkts(model, lightParams);
        break;
    }
    return 0;
}

static s32 KawaiColorFadeBelowLvl(FieldModel* model, u8* params) {
    u8* colorParams;
    s32 finished;
    FieldKawaiColorFadeBelowLvl* fade = &g_KawaiWork.data[params[1]].colorFadeBelowLvl;

    switch (params[0]) {
    case KAWAI_START:
        fade->r = KAWAI_READ_S16(params, 2);
        fade->g = KAWAI_READ_S16(params, 4);
        fade->b = KAWAI_READ_S16(params, 6);
        fade->level = KAWAI_READ_S16(params, 8);
        fade->targetR = KAWAI_READ_S16(params, 10);
        fade->targetG = KAWAI_READ_S16(params, 12);
        fade->targetB = KAWAI_READ_S16(params, 14);
        fade->targetLevel = KAWAI_READ_S16(params, 16);
        fade->stepR = KAWAI_READ_S16(params, 18);
        fade->stepG = KAWAI_READ_S16(params, 20);
        fade->stepB = KAWAI_READ_S16(params, 22);
        fade->stepLevel = KAWAI_READ_S16(params, 24);
        fade->flags = params[26];
        fade->finished = 0;
        return 1;
    case KAWAI_RUN:
        finished = 0;
        colorParams = g_KawaiWork.params;
        KAWAI_WRITE_S16(colorParams, 0, fade->r);
        KAWAI_WRITE_S16(colorParams, 2, fade->g);
        KAWAI_WRITE_S16(colorParams, 4, fade->b);
        KAWAI_WRITE_S16(colorParams, 6, fade->level);
        colorParams[8] = fade->flags;
        KawaiSetColorToPktsBelowLvl(model, colorParams);
        if (!fade->finished) {
            fade->r += fade->stepR;
            if ((fade->stepR >= 0 && fade->r >= fade->targetR) || (fade->stepR < 0 && fade->r <= fade->targetR)) {
                finished |= 1;
                fade->r = fade->targetR;
            }
            fade->g += fade->stepG;
            if ((fade->stepG >= 0 && fade->g >= fade->targetG) || (fade->stepG < 0 && fade->g <= fade->targetG)) {
                finished |= 2;
                fade->g = fade->targetG;
            }
            fade->b += fade->stepB;
            if ((fade->stepB >= 0 && fade->b >= fade->targetB) || (fade->stepB < 0 && fade->b <= fade->targetB)) {
                finished |= 4;
                fade->b = fade->targetB;
            }
            fade->level += fade->stepLevel;
            if ((fade->stepLevel >= 0 && fade->level >= fade->targetLevel) ||
                (fade->stepLevel < 0 && fade->level <= fade->targetLevel)) {
                finished |= 8;
                fade->level = fade->targetLevel;
            }
            if (finished == 0xF) {
                fade->finished++;
            }
            return 0;
        }
        break;
    }
    return 1;
}

static s32 KawaiSetLightingToModelPkts(FieldModel* model, u8* params) {
    u32 i;
    s16 light[4]; // position and reach
    MATRIX* color;
    MATRIX* partMatrices = MODEL_MATRICES(model);
    FieldModelPart* parts = (FieldModelPart*)(MODEL_DATA(model) + model->partsOffset);

    gte_SetBackColor(KAWAI_READ_S16(params, 14), KAWAI_READ_S16(params, 16), KAWAI_READ_S16(params, 18));
    color = (MATRIX*)getScratchAddr(128);
    color->m[0][0] = KAWAI_READ_S16(params, 8) << 4;
    color->m[1][0] = KAWAI_READ_S16(params, 10) << 4;
    color->m[2][0] = KAWAI_READ_S16(params, 12) << 4;
    color->m[0][1] = 0;
    color->m[1][1] = 0;
    color->m[2][1] = 0;
    color->m[0][2] = 0;
    color->m[1][2] = 0;
    color->m[2][2] = 0;
    gte_SetColorMatrix(color);
    color->m[1][0] = 0;
    color->m[1][1] = 0;
    color->m[1][2] = 0;
    color->m[2][0] = 0;
    color->m[2][1] = 0;
    color->m[2][2] = 0;
    gte_SetLightMatrix(color);
    light[0] = KAWAI_READ_S16(params, 0);
    light[1] = KAWAI_READ_S16(params, 2);
    light[2] = KAWAI_READ_S16(params, 4);
    light[3] = KAWAI_READ_S16(params, 6);
    for (i = 0; i < model->partCount; i++) {
        if (parts[i].visible) {
            gte_SetRotMatrix(&partMatrices[parts[i].boneIndex]);
            gte_SetTransMatrix(&partMatrices[parts[i].boneIndex]);
            KawaiSetLightingToPartPkts(&parts[i], light);
        }
    }
    return 1;
}

// The tests of the tag are always true, as in KawaiSetVertexColorFromLighting.
static void KawaiSetLightingToPartPkts(FieldModelPart* part, s16* light) {
    MATRIX* matrix;
    VECTOR* transformed;
    SVECTOR* lightVectors;
    SVECTOR* vertices;
    SVECTOR* vector;
    SVECTOR* normalTable;
    u8* packets;
    u8* polygons;
    u32 counts, count, i, j;
    s16 lightX, lightY, lightZ;
    s32 dx, dy, dz, distance, attenuation;

    lightVectors = (SVECTOR*)getScratchAddr(16);
    matrix = (MATRIX*)getScratchAddr(8);
    transformed = (VECTOR*)getScratchAddr(0);
    vector = (SVECTOR*)getScratchAddr(0);
    normalTable = g_KawaiNormals;
    vertices = (SVECTOR*)(PART_DATA(part) + 4);
    count = part->vertexCount;
    light[3]++; // once for every part, not every model
    lightX = light[0];
    lightY = light[1];
    lightZ = light[2];
    for (i = 0; i < count; i++) {
        gte_ldv0(&vertices[i]);
        gte_rt();
        gte_stlvnl(transformed);
        dx = lightX - transformed->vx;
        dy = lightY - transformed->vy;
        dz = lightZ - transformed->vz;
        distance = SquareRoot0(dx * dx + dy * dy + dz * dz) + 2;
        setVector(&lightVectors[i], (dx << 12) / distance, (dy << 12) / distance, (dz << 12) / distance);
        attenuation = light[3] - distance;
        if (attenuation < 0) {
            attenuation = 0;
        }
        lightVectors[i].pad = (attenuation << 12) / light[3]; // Pad stores attenuation.
    }

    gte_ReadRotMatrix(matrix);
    TransposeMatrix(matrix, (MATRIX*)getScratchAddr(0));
    gte_SetRotMatrix((MATRIX*)getScratchAddr(0));
    gte_SetTransMatrix((MATRIX*)getScratchAddr(0));
    packets = PART_PACKETS(part);
    polygons = PART_DATA(part) + part->polygonsOffset;
    if (g_KawaiBufferIndex[0]) {
        packets += PART_PACKET_SIZE(part);
    }
    counts = *(u32*)&part->polyGT4Count;
    count = counts & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_GT4), polygons += sizeof(FieldModelPolyGT4)) {
        POLY_GT4* poly = (POLY_GT4*)packets;
        if (getlen(poly)) {
            FieldModelPolyGT4* source = (FieldModelPolyGT4*)polygons;
            u8 code = getcode(poly);
            u8* output;
            for (j = 0, output = &poly->r0; j < 4; output += 12, j++) {
                SVECTOR* lightVector = &lightVectors[source->vertexIndices[j]];
                setVector(vector, (lightVector->vx * lightVector->pad) >> 12,
                          (lightVector->vy * lightVector->pad) >> 12, (lightVector->vz * lightVector->pad) >> 12);
                gte_ldv0(vector);
                gte_rtv0();
                gte_stsv(vector);
                gte_ldsvllrow0(vector);
                gte_NormalColorCol(&normalTable[source->colors[j].normalIndex], &source->colors[j], output);
            }
            setcode(poly, code);
        }
    }
    count = (counts & 0xFF00) >> 8;
    for (i = 0; i < count; i++, packets += sizeof(POLY_GT3), polygons += sizeof(FieldModelPolyGT3)) {
        POLY_GT3* poly = (POLY_GT3*)packets;
        if (getlen(poly)) {
            FieldModelPolyGT3* source = (FieldModelPolyGT3*)polygons;
            u8 code = getcode(poly);
            u8* output;
            for (j = 0, output = &poly->r0; j < 3; output += 12, j++) {
                SVECTOR* lightVector = &lightVectors[source->vertexIndices[j]];
                setVector(vector, (lightVector->vx * lightVector->pad) >> 12,
                          (lightVector->vy * lightVector->pad) >> 12, (lightVector->vz * lightVector->pad) >> 12);
                gte_ldv0(vector);
                gte_rtv0();
                gte_stsv(vector);
                gte_ldsvllrow0(vector);
                gte_NormalColorCol(&normalTable[source->colors[j].normalIndex], &source->colors[j], output);
            }
            setcode(poly, code);
        }
    }
    count = (counts >> 16) & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_FT4), polygons += sizeof(FieldModelPolyFT4)) {
        POLY_FT4* poly = (POLY_FT4*)packets;
        if (getlen(poly)) {
            FieldModelPolyFT4* source = (FieldModelPolyFT4*)polygons;
            u8 code = getcode(poly);
            u8* output = &poly->r0;
            SVECTOR* lightVector = &lightVectors[source->vertexIndices[0]];
            setVector(vector, (lightVector->vx * lightVector->pad) >> 12, (lightVector->vy * lightVector->pad) >> 12,
                      (lightVector->vz * lightVector->pad) >> 12);
            gte_ldv0(vector);
            gte_rtv0();
            gte_stsv(vector);
            gte_ldsvllrow0(vector);
            gte_NormalColorCol(&normalTable[source->color.normalIndex], &source->color, output);
            setcode(poly, code);
        }
    }
    count = counts >> 24;
    for (i = 0; i < count; i++, packets += sizeof(POLY_FT3), polygons += sizeof(FieldModelPolyFT3)) {
        POLY_FT3* poly = (POLY_FT3*)packets;
        if (getlen(poly)) {
            FieldModelPolyFT3* source = (FieldModelPolyFT3*)polygons;
            u8 code = getcode(poly);
            u8* output = &poly->r0;
            SVECTOR* lightVector = &lightVectors[source->vertexIndices[0]];
            setVector(vector, (lightVector->vx * lightVector->pad) >> 12, (lightVector->vy * lightVector->pad) >> 12,
                      (lightVector->vz * lightVector->pad) >> 12);
            gte_ldv0(vector);
            gte_rtv0();
            gte_stsv(vector);
            gte_ldsvllrow0(vector);
            gte_NormalColorCol(&normalTable[source->color.normalIndex], &source->color, output);
            setcode(poly, code);
        }
    }
    counts = *(u32*)&part->polyF3Count;
    count = counts & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_F3), polygons += sizeof(FieldModelPolyF3)) {
        POLY_F3* poly = (POLY_F3*)packets;
        if (getlen(poly)) {
            FieldModelPolyF3* source = (FieldModelPolyF3*)polygons;
            u8 code = getcode(poly);
            u8* output = &poly->r0;
            SVECTOR* lightVector = &lightVectors[source->vertexIndices[0]];
            setVector(vector, (lightVector->vx * lightVector->pad) >> 12, (lightVector->vy * lightVector->pad) >> 12,
                      (lightVector->vz * lightVector->pad) >> 12);
            gte_ldv0(vector);
            gte_rtv0();
            gte_stsv(vector);
            gte_ldsvllrow0(vector);
            gte_NormalColorCol(&normalTable[source->color.normalIndex], &source->color, output);
            setcode(poly, code);
        }
    }
    count = (counts & 0xFF00) >> 8;
    for (i = 0; i < count; i++, packets += sizeof(POLY_F4), polygons += sizeof(FieldModelPolyF4)) {
        POLY_F4* poly = (POLY_F4*)packets;
        if (getlen(poly)) {
            FieldModelPolyF4* source = (FieldModelPolyF4*)polygons;
            u8 code = getcode(poly);
            u8* output = &poly->r0;
            SVECTOR* lightVector = &lightVectors[source->vertexIndices[0]];
            setVector(vector, (lightVector->vx * lightVector->pad) >> 12, (lightVector->vy * lightVector->pad) >> 12,
                      (lightVector->vz * lightVector->pad) >> 12);
            gte_ldv0(vector);
            gte_rtv0();
            gte_stsv(vector);
            gte_ldsvllrow0(vector);
            gte_NormalColorCol(&normalTable[source->color.normalIndex], &source->color, output);
            setcode(poly, code);
        }
    }
    count = (counts >> 16) & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_G3), polygons += sizeof(FieldModelPolyG3)) {
        POLY_G3* poly = (POLY_G3*)packets;
        if (getlen(poly)) {
            FieldModelPolyG3* source = (FieldModelPolyG3*)polygons;
            u8 code = getcode(poly);
            u8* output;
            for (j = 0, output = &poly->r0; j < 3; output += 8, j++) {
                SVECTOR* lightVector = &lightVectors[source->vertexIndices[j]];
                setVector(vector, (lightVector->vx * lightVector->pad) >> 12,
                          (lightVector->vy * lightVector->pad) >> 12, (lightVector->vz * lightVector->pad) >> 12);
                gte_ldv0(vector);
                gte_rtv0();
                gte_stsv(vector);
                gte_ldsvllrow0(vector);
                gte_NormalColorCol(&normalTable[source->colors[j].normalIndex], &source->colors[j], output);
            }
            setcode(poly, code);
        }
    }
    count = counts >> 24;
    for (i = 0; i < count; i++, packets += sizeof(POLY_G4), polygons += sizeof(FieldModelPolyG4)) {
        POLY_G4* poly = (POLY_G4*)packets;
        if (getlen(poly)) {
            FieldModelPolyG4* source = (FieldModelPolyG4*)polygons;
            u8 code = getcode(poly);
            u8* output;
            for (j = 0, output = &poly->r0; j < 4; output += 8, j++) {
                SVECTOR* lightVector = &lightVectors[source->vertexIndices[j]];
                setVector(vector, (lightVector->vx * lightVector->pad) >> 12,
                          (lightVector->vy * lightVector->pad) >> 12, (lightVector->vz * lightVector->pad) >> 12);
                gte_ldv0(vector);
                gte_rtv0();
                gte_stsv(vector);
                gte_ldsvllrow0(vector);
                gte_NormalColorCol(&normalTable[source->colors[j].normalIndex], &source->colors[j], output);
            }
            setcode(poly, code);
        }
    }
}

static s32 KawaiSetSplashToPktsBelowLvl(FieldModel* model, u8* params) {
    s32 slot = params[1];
    FieldKawaiSplash* splash = &g_KawaiWork.data[slot].splash;

    switch (params[0]) {
    case KAWAI_START:
        splash->level = KAWAI_READ_S16(params, 2);
        splash->r = KAWAI_READ_S16(params, 4);
        splash->g = KAWAI_READ_S16(params, 6);
        splash->b = KAWAI_READ_S16(params, 8);
        splash->frame = 0;
        splash->timer = 0;
        splash->flags = params[10];
        KawaiInitSplashPkts(model, slot);
        break;
    case KAWAI_RUN: {
        FieldRenderData* renderData = g_FieldCurrentRenderData;
        u8* colorParams = g_KawaiWork.params;

        KAWAI_WRITE_S16(colorParams, 0, splash->r);
        KAWAI_WRITE_S16(colorParams, 2, splash->g);
        KAWAI_WRITE_S16(colorParams, 4, splash->b);
        KAWAI_WRITE_S16(colorParams, 6, splash->level);
        colorParams[8] = splash->flags;
        KawaiSetColorToPktsBelowLvl(model, colorParams);
        // No splashes while standing. The slot is the number of the model, not of the entity: the wrong entity is asked
        // once an entry of the loader is not used.
        if (g_FieldEntity[slot].activeAnimId != ANIM_STAND) {
            MATRIX m;
            SVECTOR v;
            DVECTOR xy;
            s32 i, last;
            FieldModelBone* bones;
            FieldSplashEntry* entries;
            s32 buffer;

            last = model->boneCount;
            bones = (FieldModelBone*)MODEL_DATA(model);
            m.m[0][0] = m.m[1][1] = m.m[2][2] = 4096;
            buffer = g_KawaiBufferIndex[0];
            entries = &g_FieldKawaiSplashEntries[slot * FIELD_SPLASH_SLOTS];
            m.t[0] = m.t[1] = m.t[2] = 0;
            m.m[0][1] = m.m[0][2] = m.m[1][0] = m.m[1][2] = m.m[2][0] = m.m[2][1] = 0;
            for (i = 1; i < last; i++) {
                FieldSplashEntry* entry = &entries[i];
                if (bones[i].hasPart) {
                    SVECTOR* base;
                    SVECTOR* tip;
                    s32* otz;
                    s32 ratio;

                    gte_SetRotMatrix(&MODEL_MATRICES(model)[i]);
                    gte_SetTransMatrix(&MODEL_MATRICES(model)[i]);
                    base = (SVECTOR*)getScratchAddr(128);
                    tip = (SVECTOR*)getScratchAddr(130);
                    otz = (s32*)getScratchAddr(132);
                    v.vx = 0;
                    v.vy = 0;
                    v.vz = 0;
                    gte_ldv0(&v);
                    gte_rtps();
                    gte_stsv(base);
                    gte_stsz(&otz[0]);
                    v.vx = 0;
                    v.vy = 0;
                    v.vz = ~entry->boneLength; // FieldModelBone.length - 1
                    gte_ldv0(&v);
                    gte_rtps();
                    gte_stsv(tip);
                    gte_stsz(&otz[1]);
                    // The bone goes through the water or ends less than 1/8 of its length before it: the splash is
                    // where its line crosses the surface.
                    if (tip->vz != base->vz &&
                        (u32)(ratio = ((splash->level - base->vz) << 12) / (tip->vz - base->vz)) < 4608) {
                        s16 size;

                        entry->visible = 1;
                        entry->position.vz = splash->level;
                        entry->position.vx = ((ratio * (tip->vx - base->vx)) >> 12) + base->vx;
                        entry->position.vy = ((ratio * (tip->vy - base->vy)) >> 12) + base->vy;
                        gte_SetRotMatrix(MODEL_MATRICES(model));
                        gte_SetTransMatrix(MODEL_MATRICES(model));
                        v.vx = entry->position.vx;
                        v.vy = entry->position.vy;
                        v.vz = entry->position.vz;
                        gte_ldv0(&v);
                        gte_rtps();
                        gte_stsxy(&xy);
                        gte_stsz(&otz[2]);
                        size = -(otz[2] * 20 / 2048);
                        size += 40;
                        if (size < 8) {
                            size = 8;
                        }
                        // Written this way for the same code: entry->poly[buffer].x0 adds in another order.
                        (buffer + entry->poly)->x0 = xy.vx - size / 2;
                        entry->poly[buffer].y0 = xy.vy - size / 2;
                        entry->poly[buffer].x1 = xy.vx - size / 2 + size;
                        entry->poly[buffer].y1 = xy.vy - size / 2;
                        entry->poly[buffer].x2 = xy.vx - size / 2;
                        entry->poly[buffer].y2 = xy.vy - size / 2 + size;
                        entry->poly[buffer].x3 = xy.vx - size / 2 + size;
                        entry->poly[buffer].y3 = xy.vy - size / 2 + size;
                        entry->poly[buffer].u0 = splash->frame * 32;
                        entry->poly[buffer].v0 = 144;
                        entry->poly[buffer].u1 = splash->frame * 32 + 32;
                        entry->poly[buffer].v1 = 144;
                        entry->poly[buffer].u2 = splash->frame * 32;
                        entry->poly[buffer].v2 = 176;
                        entry->poly[buffer].u3 = splash->frame * 32 + 32;
                        entry->poly[buffer].v3 = 176;
                    } else {
                        entry->visible = 0;
                    }
                    {
                        s32 depth, scale;

                        depth = (otz[0] + otz[1]) >> 1;
                        scale = entry->boneLength;
                        depth -= scale;
                        if (depth > 0) {
                            ratio *= scale; // nothing uses it afterwards
                        }
                        // The comparison binds first: the depth becomes 0 instead of a bit nearer.
                        if ((otz[2] -= scale / 8 < 0)) {
                            otz[2] = 0;
                        }
                    }
                    if (entry->visible == 1) {
                        addPrim(&renderData->ot[otz[2]], &entry->poly[buffer]);
                    }
                }
            }
        }
        break;
    }
    }
    if (++splash->timer >= 3) {
        splash->timer = 0;
        if (++splash->frame >= 4) {
            splash->frame = 0;
        }
    }
    return 0;
}

static void KawaiInitSplashPkts(FieldModel* model, s32 slot) {
    FieldSplashEntry* entries;
    FieldModelBone* bones;
    u16 clut, tpage;
    s32 i, last;

    entries = &g_FieldKawaiSplashEntries[slot * FIELD_SPLASH_SLOTS];
    clut = getClut(704, 432);
    tpage = getTPage(1, 0, 704, 256);
    bones = (FieldModelBone*)MODEL_DATA(model);
    // Goes on past the bones of the model; the last slot is already the first one of the next model.
    last = FIELD_SPLASH_SLOTS + 1;
    for (i = 1; i < last; i++) {
        FieldSplashEntry* entry = &entries[i];
        setPolyFT4(&entry->poly[0]);
        setPolyFT4(&entry->poly[1]);
        entry->poly[1].b0 = 128;
        entry->poly[0].b0 = 128;
        entry->poly[1].g0 = 128;
        entry->poly[0].g0 = 128;
        entry->poly[1].r0 = 128;
        entry->poly[0].r0 = 128;
        entry->poly[1].clut = clut;
        entry->poly[0].clut = clut;
        entry->poly[1].tpage = tpage;
        entry->poly[0].tpage = tpage;
        setVector(&entry->position, 0, 0, 0);
        setSemiTrans(&entry->poly[0], 1);
        setSemiTrans(&entry->poly[1], 1);
        entry->boneLength = -bones[i].length;
        entry->visible = 0;
    }
}

static s32 KawaiSetPartAttribute(FieldModel* model, u8* params) {
    s32 count = params[0];
    s32 i;
    s32 partId;
    FieldModelPart* parts;

    if (count > 0) {
        parts = (FieldModelPart*)(MODEL_DATA(model) + model->partsOffset);
        for (i = 0; i < count; i++) {
            partId = params[i * 2 + 1];
            if (partId < model->partCount) {
                parts[partId].visible = params[i * 2 + 2];
            }
        }
    }
    return 1;
}

#endif
#if !defined(KAWAI_PART) || KAWAI_PART == KAWAI_PART_CLIP
KAWAI_SHARED s32 KawaiClipByPlane(FieldModel* model, u8* params) {
    KawaiClipPlane* plane;
    MATRIX* partMatrices;

    plane = &g_KawaiWork.data[params[1]].clipPlane;
    switch (params[0]) {
    case KAWAI_START: {
        u32 i;
        FieldModelPart* parts;
        SVECTOR* normal = (SVECTOR*)getScratchAddr(128);
        SVECTOR* unit = (SVECTOR*)getScratchAddr(130);
        SVECTOR* anchor = (SVECTOR*)getScratchAddr(132);
        SVECTOR* reference = (SVECTOR*)getScratchAddr(134);
        SVECTOR* axis = (SVECTOR*)getScratchAddr(136);
        SVECTOR* unitAxis = (SVECTOR*)getScratchAddr(138);
        s16 cosine;
        s16 sine;
        s32 xx, yy, zz, xy, xz, yz, xs, ys, zs;
        s32 complement;

        plane->normal[0] = KAWAI_READ_S16(params, 2);
        plane->normal[1] = KAWAI_READ_S16(params, 4);
        plane->normal[2] = KAWAI_READ_S16(params, 6);
        plane->distance = KAWAI_READ_S16(params, 8);
        setVector(normal, plane->normal[0], plane->normal[1], plane->normal[2]);
        normal->pad = 0;
        VectorNormalSS(normal, unit);
        plane->unitNormal[0] = unit->vx;
        plane->unitNormal[1] = unit->vy;
        plane->unitNormal[2] = unit->vz;
        if (unit->vz) {
            anchor->vy = 0;
            anchor->vx = 0;
            anchor->vz = (plane->distance << 12) / unit->vz;
        } else if (unit->vy) {
            anchor->vz = 0;
            anchor->vx = 0;
            anchor->vy = (plane->distance << 12) / unit->vy;
        } else if (unit->vx) {
            anchor->vz = 0;
            anchor->vy = 0;
            anchor->vx = (plane->distance << 12) / unit->vx;
        } else {
            return 1;
        }
        plane->anchor[0] = anchor->vx;
        plane->anchor[1] = anchor->vy;
        plane->anchor[2] = anchor->vz;
        setVector(reference, 0, 0, 4096);
        cosine = (unit->vx * reference->vx + unit->vy * reference->vy + unit->vz * reference->vz) / 4096;
        setVector(axis, (unit->vy * reference->vz - reference->vy * unit->vz) / 4096,
                  (reference->vx * unit->vz - unit->vx * reference->vz) / 4096,
                  (unit->vx * reference->vy - reference->vx * unit->vy) / 4096);
        sine = SquareRoot0(axis->vx * axis->vx + axis->vy * axis->vy + axis->vz * axis->vz);
        VectorNormalSS(axis, unitAxis);
        if (!unitAxis->vx && !unitAxis->vy && !unitAxis->vz) {
            plane->rotation[0][0] = 4096;
            plane->rotation[0][1] = 0;
            plane->rotation[0][2] = 0;
            plane->rotation[1][0] = 0;
            plane->rotation[1][1] = 4096;
            plane->rotation[1][2] = 0;
            plane->rotation[2][0] = 0;
            plane->rotation[2][1] = 0;
            plane->rotation[2][2] = 4096;
        } else {
            xx = unitAxis->vx * unitAxis->vx;
            yy = unitAxis->vy * unitAxis->vy;
            zz = unitAxis->vz * unitAxis->vz;
            xy = unitAxis->vx * unitAxis->vy;
            xz = unitAxis->vx * unitAxis->vz;
            yz = unitAxis->vy * unitAxis->vz;
            xs = unitAxis->vx * sine;
            ys = unitAxis->vy * sine;
            zs = unitAxis->vz * sine;
            complement = 4096 - cosine;
            plane->rotation[0][0] = (xx + cosine * ((4096 * 4096 - xx) / 4096)) / 4096;
            plane->rotation[0][1] = ((xy / 4096) * complement - zs) / 4096;
            plane->rotation[0][2] = ((xz / 4096) * complement + ys) / 4096;
            plane->rotation[1][0] = ((xy / 4096) * complement + zs) / 4096;
            plane->rotation[1][1] = (yy + cosine * ((4096 * 4096 - yy) / 4096)) / 4096;
            plane->rotation[1][2] = ((yz / 4096) * complement - xs) / 4096;
            plane->rotation[2][0] = ((xz / 4096) * complement - ys) / 4096;
            plane->rotation[2][1] = ((yz / 4096) * complement + xs) / 4096;
            plane->rotation[2][2] = (zz + cosine * ((4096 * 4096 - zz) / 4096)) / 4096;
        }
        parts = (FieldModelPart*)(MODEL_DATA(model) + model->partsOffset);
        for (i = 0; i < model->partCount; i++) {
            parts[i].visible = 0;
        }
        break;
    }
    case KAWAI_RUN: {
        u32 i;
        FieldModelPart* parts;
        SVECTOR* normal = (SVECTOR*)getScratchAddr(128);
        MATRIX* translation = (MATRIX*)getScratchAddr(130);
        MATRIX* rotation = (MATRIX*)getScratchAddr(138);
        MATRIX* transpose = (MATRIX*)getScratchAddr(146);
        MATRIX* toPlane = (MATRIX*)getScratchAddr(154);
        MATRIX* fromPlane = (MATRIX*)getScratchAddr(162);

        parts = (FieldModelPart*)(MODEL_DATA(model) + model->partsOffset);
        partMatrices = MODEL_MATRICES(model);
        translation->m[0][0] = translation->m[1][1] = translation->m[2][2] = 4096;
        translation->t[0] = translation->t[1] = translation->t[2] = 0;
        translation->m[0][1] = translation->m[0][2] = translation->m[1][0] = translation->m[1][2] =
            translation->m[2][0] = translation->m[2][1] = 0;
        rotation->t[0] = rotation->t[1] = rotation->t[2] = 0;
        transpose->t[0] = transpose->t[1] = transpose->t[2] = 0;
        setVector(normal, plane->unitNormal[0], plane->unitNormal[1], plane->unitNormal[2]);
        normal->pad = 0;
        for (i = 0; i < model->partCount; i++) {
            translation->t[0] = -plane->anchor[0];
            translation->t[1] = -plane->anchor[1];
            translation->t[2] = -plane->anchor[2];
            rotation->m[0][0] = plane->rotation[0][0];
            rotation->m[0][1] = plane->rotation[0][1];
            rotation->m[0][2] = plane->rotation[0][2];
            rotation->m[1][0] = plane->rotation[1][0];
            rotation->m[1][1] = plane->rotation[1][1];
            rotation->m[1][2] = plane->rotation[1][2];
            rotation->m[2][0] = plane->rotation[2][0];
            rotation->m[2][1] = plane->rotation[2][1];
            rotation->m[2][2] = plane->rotation[2][2];
            gte_CompMatrix(translation, &partMatrices[parts[i].boneIndex], toPlane);
            gte_CompMatrix(rotation, toPlane, toPlane);
            translation->t[0] = plane->anchor[0];
            translation->t[1] = plane->anchor[1];
            translation->t[2] = plane->anchor[2];
            TransposeMatrix(rotation, transpose);
            gte_CompMatrix(partMatrices, translation, fromPlane);
            gte_CompMatrix(fromPlane, transpose, fromPlane);
            KawaiRenderClippedPart(&parts[i], normal, toPlane, fromPlane);
        }
        return 0;
    }
    }
    return 1;
}

static void KawaiRenderClippedPart(FieldModelPart* part, SVECTOR* normal, MATRIX* toPlane, MATRIX* fromPlane) {
    FieldRenderData* renderData;
    KawaiClippedVertex* vertices;
    u8* data;
    u8* packets;
    u32 counts;
    u32 count;
    u32 i;
    s32 reverse;

    renderData = g_FieldCurrentRenderData;
    gte_SetRotMatrix(toPlane);
    gte_SetTransMatrix(toPlane);
    data = PART_DATA(part) + 4;
    count = part->vertexCount;
    vertices = g_KawaiClippedVertices;
    // This normal is not turned to +z, see KawaiClipByPlane: the side to keep has a negative z.
    reverse = !normal->vx && !normal->vy && normal->vz == -4096;
    for (i = 0; i < count; i++) {
        gte_ldv0(data);
        gte_rtv0tr();
        data += sizeof(SVECTOR);
        gte_stsv(&vertices[i].position);
        if (reverse) {
            if (vertices[i].position.vz > 0) {
                vertices[i].position.vz = 0;
            }
        } else if (vertices[i].position.vz < 0) {
            vertices[i].position.vz = 0;
        }
    }
    gte_SetRotMatrix(fromPlane);
    gte_SetTransMatrix(fromPlane);
    for (i = 0; i < count; i++) {
        gte_ldv0(&vertices[i].position);
        gte_rtps();
        gte_stsxy(&vertices[i].screen);
        gte_stsz(&vertices[i].depth);
    }
    packets = PART_PACKETS(part);
    if (g_KawaiBufferIndex[0]) {
        packets += PART_PACKET_SIZE(part);
    }
    counts = *(u32*)&part->polyGT4Count;
    count = counts & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_GT4), data += sizeof(FieldModelPolyGT4)) {
        POLY_GT4* polygon = (POLY_GT4*)packets;
        u32 indices = *(u32*)data;
        KawaiClippedVertex* v0 = &vertices[indices & 0xFF];
        KawaiClippedVertex* v1 = &vertices[(indices & 0xFF00) >> 8];
        KawaiClippedVertex* v2 = &vertices[(indices >> 16) & 0xFF];
        KawaiClippedVertex* v3 = &vertices[indices >> 24];
        s32 facing;
        s32 screen0 = v0->screen;
        s32 screen1 = v1->screen;
        s32 screen2 = v2->screen;
        s32 screen3 = v3->screen;

        gte_ldsxy3(screen0, screen1, screen2);
        gte_nclip();
        *(s32*)&polygon->x0 = screen0;
        *(s32*)&polygon->x1 = screen1;
        *(s32*)&polygon->x2 = screen2;
        *(s32*)&polygon->x3 = screen3;
        gte_rdMAC0(facing);
        if (facing <= 0 || (!v0->position.vz && !v1->position.vz && !v2->position.vz && !v3->position.vz)) {
            setaddr(polygon, 0);
        } else {
            addPrim(&renderData->ot[(v0->depth + v1->depth + v2->depth + v3->depth) >> 4], polygon);
        }
    }
    count = (counts & 0xFF00) >> 8;
    for (i = 0; i < count; i++, packets += sizeof(POLY_GT3), data += sizeof(FieldModelPolyGT3)) {
        POLY_GT3* polygon = (POLY_GT3*)packets;
        u32 indices = *(u32*)data;
        KawaiClippedVertex* v0 = &vertices[indices & 0xFF];
        KawaiClippedVertex* v1 = &vertices[(indices & 0xFF00) >> 8];
        KawaiClippedVertex* v2 = &vertices[(indices >> 16) & 0xFF];
        s32 facing;
        u32 depth;
        s32 screen0 = v0->screen;
        s32 screen1 = v1->screen;
        s32 screen2 = v2->screen;

        gte_ldsxy3(screen0, screen1, screen2);
        gte_nclip();
        *(s32*)&polygon->x0 = screen0;
        *(s32*)&polygon->x1 = screen1;
        *(s32*)&polygon->x2 = screen2;
        gte_rdMAC0(facing);
        if (facing <= 0 || (!v0->position.vz && !v1->position.vz && !v2->position.vz)) {
            setaddr(polygon, 0);
        } else {
            gte_ldsz3(v0->depth, v1->depth, v2->depth);
            gte_avsz3();
            gte_rdOTZ(depth);
            addPrim(&renderData->ot[depth], polygon);
        }
    }
    count = (counts >> 16) & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_FT4), data += sizeof(FieldModelPolyFT4)) {
        POLY_FT4* polygon = (POLY_FT4*)packets;
        u32 indices = *(u32*)data;
        KawaiClippedVertex* v0 = &vertices[indices & 0xFF];
        KawaiClippedVertex* v1 = &vertices[(indices & 0xFF00) >> 8];
        KawaiClippedVertex* v2 = &vertices[(indices >> 16) & 0xFF];
        KawaiClippedVertex* v3 = &vertices[indices >> 24];
        s32 facing;
        s32 screen0 = v0->screen;
        s32 screen1 = v1->screen;
        s32 screen2 = v2->screen;
        s32 screen3 = v3->screen;

        gte_ldsxy3(screen0, screen1, screen2);
        gte_nclip();
        *(s32*)&polygon->x0 = screen0;
        *(s32*)&polygon->x1 = screen1;
        *(s32*)&polygon->x2 = screen2;
        *(s32*)&polygon->x3 = screen3;
        gte_rdMAC0(facing);
        if (facing <= 0 || (!v0->position.vz && !v1->position.vz && !v2->position.vz && !v3->position.vz)) {
            setaddr(polygon, 0);
        } else {
            addPrim(&renderData->ot[(v0->depth + v1->depth + v2->depth + v3->depth) >> 4], polygon);
        }
    }
    count = counts >> 24;
    for (i = 0; i < count; i++, packets += sizeof(POLY_FT3), data += sizeof(FieldModelPolyFT3)) {
        POLY_FT3* polygon = (POLY_FT3*)packets;
        u32 indices = *(u32*)data;
        KawaiClippedVertex* v0 = &vertices[indices & 0xFF];
        KawaiClippedVertex* v1 = &vertices[(indices & 0xFF00) >> 8];
        KawaiClippedVertex* v2 = &vertices[(indices >> 16) & 0xFF];
        s32 facing;
        u32 depth;
        s32 screen0 = v0->screen;
        s32 screen1 = v1->screen;
        s32 screen2 = v2->screen;

        gte_ldsxy3(screen0, screen1, screen2);
        gte_nclip();
        *(s32*)&polygon->x0 = screen0;
        *(s32*)&polygon->x1 = screen1;
        *(s32*)&polygon->x2 = screen2;
        gte_rdMAC0(facing);
        if (facing <= 0 || (!v0->position.vz && !v1->position.vz && !v2->position.vz)) {
            setaddr(polygon, 0);
        } else {
            gte_ldsz3(v0->depth, v1->depth, v2->depth);
            gte_avsz3();
            gte_rdOTZ(depth);
            addPrim(&renderData->ot[depth], polygon);
        }
    }
    counts = *(u32*)&part->polyF3Count;
    count = counts & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_F3), data += sizeof(FieldModelPolyF3)) {
        POLY_F3* polygon = (POLY_F3*)packets;
        u32 indices = *(u32*)data;
        KawaiClippedVertex* v0 = &vertices[indices & 0xFF];
        KawaiClippedVertex* v1 = &vertices[(indices & 0xFF00) >> 8];
        KawaiClippedVertex* v2 = &vertices[(indices >> 16) & 0xFF];
        s32 facing;
        u32 depth;
        s32 screen0 = v0->screen;
        s32 screen1 = v1->screen;
        s32 screen2 = v2->screen;

        gte_ldsxy3(screen0, screen1, screen2);
        gte_nclip();
        *(s32*)&polygon->x0 = screen0;
        *(s32*)&polygon->x1 = screen1;
        *(s32*)&polygon->x2 = screen2;
        gte_rdMAC0(facing);
        if (facing <= 0 || (!v0->position.vz && !v1->position.vz && !v2->position.vz)) {
            setaddr(polygon, 0);
        } else {
            gte_ldsz3(v0->depth, v1->depth, v2->depth);
            gte_avsz3();
            gte_rdOTZ(depth);
            addPrim(&renderData->ot[depth], polygon);
        }
    }
    count = (counts & 0xFF00) >> 8;
    for (i = 0; i < count; i++, packets += sizeof(POLY_F4), data += sizeof(FieldModelPolyF4)) {
        POLY_F4* polygon = (POLY_F4*)packets;
        u32 indices = *(u32*)data;
        KawaiClippedVertex* v0 = &vertices[indices & 0xFF];
        KawaiClippedVertex* v1 = &vertices[(indices & 0xFF00) >> 8];
        KawaiClippedVertex* v2 = &vertices[(indices >> 16) & 0xFF];
        KawaiClippedVertex* v3 = &vertices[indices >> 24];
        s32 facing;
        s32 screen0 = v0->screen;
        s32 screen1 = v1->screen;
        s32 screen2 = v2->screen;
        s32 screen3 = v3->screen;

        gte_ldsxy3(screen0, screen1, screen2);
        gte_nclip();
        *(s32*)&polygon->x0 = screen0;
        *(s32*)&polygon->x1 = screen1;
        *(s32*)&polygon->x2 = screen2;
        *(s32*)&polygon->x3 = screen3;
        gte_rdMAC0(facing);
        // Unlike GT4 and FT4, v3 is not part of this test.
        if (facing <= 0 || (!v0->position.vz && !v1->position.vz && !v2->position.vz)) {
            setaddr(polygon, 0);
        } else {
            addPrim(&renderData->ot[(v0->depth + v1->depth + v2->depth + v3->depth) >> 4], polygon);
        }
    }
    count = (counts >> 16) & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_G3), data += sizeof(FieldModelPolyG3)) {
        POLY_G3* polygon = (POLY_G3*)packets;
        u32 indices = *(u32*)data;
        KawaiClippedVertex* v0 = &vertices[indices & 0xFF];
        KawaiClippedVertex* v1 = &vertices[(indices & 0xFF00) >> 8];
        KawaiClippedVertex* v2 = &vertices[(indices >> 16) & 0xFF];
        s32 facing;
        u32 depth;
        s32 screen0 = v0->screen;
        s32 screen1 = v1->screen;
        s32 screen2 = v2->screen;

        gte_ldsxy3(screen0, screen1, screen2);
        gte_nclip();
        *(s32*)&polygon->x0 = screen0;
        *(s32*)&polygon->x1 = screen1;
        *(s32*)&polygon->x2 = screen2;
        gte_rdMAC0(facing);
        if (facing <= 0 || (!v0->position.vz && !v1->position.vz && !v2->position.vz)) {
            setaddr(polygon, 0);
        } else {
            gte_ldsz3(v0->depth, v1->depth, v2->depth);
            gte_avsz3();
            gte_rdOTZ(depth);
            addPrim(&renderData->ot[depth], polygon);
        }
    }
    count = counts >> 24;
    for (i = 0; i < count; i++, packets += sizeof(POLY_G4), data += sizeof(FieldModelPolyG4)) {
        POLY_G4* polygon = (POLY_G4*)packets;
        u32 indices = *(u32*)data;
        KawaiClippedVertex* v0 = &vertices[indices & 0xFF];
        KawaiClippedVertex* v1 = &vertices[(indices & 0xFF00) >> 8];
        KawaiClippedVertex* v2 = &vertices[(indices >> 16) & 0xFF];
        KawaiClippedVertex* v3 = &vertices[indices >> 24];
        s32 facing;
        s32 screen0 = v0->screen;
        s32 screen1 = v1->screen;
        s32 screen2 = v2->screen;
        s32 screen3 = v3->screen;

        gte_ldsxy3(screen0, screen1, screen2);
        gte_nclip();
        *(s32*)&polygon->x0 = screen0;
        *(s32*)&polygon->x1 = screen1;
        *(s32*)&polygon->x2 = screen2;
        *(s32*)&polygon->x3 = screen3;
        gte_rdMAC0(facing);
        // Unlike GT4 and FT4, v3 is not part of this test.
        if (facing <= 0 || (!v0->position.vz && !v1->position.vz && !v2->position.vz)) {
            setaddr(polygon, 0);
        } else {
            addPrim(&renderData->ot[(v0->depth + v1->depth + v2->depth + v3->depth) >> 4], polygon);
        }
    }
}

#endif
#ifndef KAWAI_PART

static s32 KawaiDirectionalColorGradient(FieldModel* model, u8* params) {
    FieldKawaiGradient* gradient = &g_KawaiWork.data[params[1]].gradient;

    switch (params[0]) {
    case KAWAI_START:
        gradient->r = KAWAI_READ_U16(params, 2);
        gradient->g = KAWAI_READ_U16(params, 4);
        gradient->b = KAWAI_READ_U16(params, 6);
        gradient->level = KAWAI_READ_U16(params, 8);
        gradient->targetR = KAWAI_READ_U16(params, 10);
        gradient->targetG = KAWAI_READ_U16(params, 12);
        gradient->targetB = KAWAI_READ_U16(params, 14);
        gradient->targetLevel = KAWAI_READ_U16(params, 16);
        gradient->flags = params[18];
        if ((gradient->flags & GRADIENT_AXIS_Z) && (gradient->flags & GRADIENT_VIEW)) {
            gradient->level = -gradient->level;
            gradient->targetLevel = -gradient->targetLevel;
        }
        break;
    case KAWAI_RUN: {
        SVECTOR axis;
        s32 unused[12]; // room in the stack frame
        FieldModelPart* parts;
        u32 i;
        u32 count;
        MATRIX* matrix;

        count = model->partCount;
        parts = (FieldModelPart*)(MODEL_DATA(model) + model->partsOffset);
        KAWAI_GRADIENT_R = gradient->r;
        KAWAI_GRADIENT_G = gradient->g;
        KAWAI_GRADIENT_B = gradient->b;
        KAWAI_GRADIENT_LEVEL = gradient->level;
        KAWAI_GRADIENT_TARGET_R = gradient->targetR;
        KAWAI_GRADIENT_TARGET_G = gradient->targetG;
        KAWAI_GRADIENT_TARGET_B = gradient->targetB;
        KAWAI_GRADIENT_TARGET_LEVEL = gradient->targetLevel;
        KAWAI_GRADIENT_FLAGS = gradient->flags;
        for (i = 0; i < count; i++) {
            matrix = (MATRIX*)getScratchAddr(0);
            if (KAWAI_GRADIENT_FLAGS & GRADIENT_VIEW) {
                gte_CompMatrix(MODEL_MATRICES(model), &MODEL_MATRICES(model)[parts[i].boneIndex], matrix);
            } else {
                // Word by word: assigning the MATRIX gives other code.
                s32* dst = (s32*)matrix;
                s32* src = (s32*)&MODEL_MATRICES(model)[parts[i].boneIndex];
                dst[0] = src[0];
                dst[1] = src[1];
                dst[2] = src[2];
                dst[3] = src[3];
                dst[4] = src[4];
                dst[5] = src[5];
                dst[6] = src[6];
                dst[7] = src[7];
            }
            switch (KAWAI_GRADIENT_FLAGS & GRADIENT_AXIS) {
            case GRADIENT_AXIS_X:
                axis.vx = matrix->m[0][0];
                axis.vy = matrix->m[0][1];
                axis.vz = matrix->m[0][2];
                matrix->t[0] -= KAWAI_GRADIENT_LEVEL;
                gte_ldv0(&axis);
                gte_ldtr(matrix->t[0], matrix->t[0], matrix->t[0]);
                break;
            case GRADIENT_AXIS_Y:
                if (!(KAWAI_GRADIENT_FLAGS & GRADIENT_VIEW)) {
                    matrix->t[1] -= KAWAI_GRADIENT_LEVEL;
                } else {
                    matrix->m[1][0] = -matrix->m[1][0];
                    matrix->m[1][1] = -matrix->m[1][1];
                    matrix->m[1][2] = -matrix->m[1][2];
                    matrix->t[1] = -matrix->t[1] - KAWAI_GRADIENT_LEVEL;
                }
                axis.vx = matrix->m[1][0];
                axis.vy = matrix->m[1][1];
                axis.vz = matrix->m[1][2];
                gte_ldv0(&axis);
                gte_ldtr(matrix->t[1], matrix->t[1], matrix->t[1]);
                break;
            case GRADIENT_AXIS_Z:
                if (!(KAWAI_GRADIENT_FLAGS & GRADIENT_VIEW)) {
                    matrix->t[2] -= KAWAI_GRADIENT_LEVEL;
                } else {
                    matrix->m[2][0] = -matrix->m[2][0];
                    matrix->m[2][1] = -matrix->m[2][1];
                    matrix->m[2][2] = -matrix->m[2][2];
                    matrix->t[2] = -matrix->t[2] - KAWAI_GRADIENT_LEVEL;
                }
                axis.vx = matrix->m[2][0];
                axis.vy = matrix->m[2][1];
                axis.vz = matrix->m[2][2];
                gte_ldv0(&axis);
                gte_ldtr(matrix->t[2], matrix->t[2], matrix->t[2]);
                break;
            }
            KawaiGradientColor(&parts[i]);
        }
        return 0;
    }
    }
    return 1;
}

typedef struct {
    s32 inside; // the vertex is past the start of the gradient
    s32 ratio;  // how far, 4096 is the end of it
} KawaiGradientVertex;

// Three vertices go through the GTE at once as the rows of the rotation matrix; the axis is in V0. This sets the rows
// of the first two, which w0 to w3 hold.
#define gte_LoadTwoVertices()                                                                                          \
    do {                                                                                                               \
        gte_ctc2(w0, 0);                                                                                               \
        gte_ctc2((w1 & 0xFFFF) | (w2 << 16), 1);                                                                       \
        gte_ctc2((w2 >> 16) | (w3 << 16), 2);                                                                          \
    } while (0)

// The third of three vertices becomes the last row, as gte_ldsvrtrow0 of the SDK does it for the first.
#define gte_ldsvrtrow2(vertices)                                                                                       \
    do {                                                                                                               \
        gte_ctc2(GteLoadW(GTE_AT(vertices, 16)), 3);                                                                   \
        gte_ctc2(GteLoadW(GTE_AT(vertices, 20)), 4);                                                                   \
    } while (0)

#define gte_ldIR3x(r, g, b)                                                                                            \
    gte_mtc2(r, 9);                                                                                                    \
    gte_mtc2(g, 10);                                                                                                   \
    gte_mtc2(b, 11)
#define gte_stIR3x(r, g, b)                                                                                            \
    gte_mfc2(r, 9);                                                                                                    \
    gte_mfc2(g, 10);                                                                                                   \
    gte_mfc2(b, 11)

// For polygons with one colour. A bug of the original: the caller takes this number, -2 to 2, for a coordinate.
// Where it is 0 the polygon keeps its colour, the others are coloured as if they were near the coordinate 0.
#define SUM_INSIDE3(vertices, indices)                                                                                 \
    ((vertices)[(indices) & 0xFF].inside + (vertices)[((indices) >> 8) & 0xFF].inside +                                \
     (vertices)[((indices) >> 16) & 0xFF].inside - 2)
#define SUM_INSIDE4(vertices, indices)                                                                                 \
    ((vertices)[(indices) & 0xFF].inside + (vertices)[((indices) >> 8) & 0xFF].inside +                                \
     (vertices)[((indices) >> 16) & 0xFF].inside + (vertices)[(indices) >> 24].inside - 2)

static void KawaiGradientColor(FieldModelPart* part) {
    u32 i, j;
    u32 count;
    SVECTOR* positions;
    u8* packets;
    u8* polygons;
    u32 counts;
    u32 color;
    u32 indices;
    u8 code;
    s32 r, g, b;
    s32 blendR, blendG, blendB;
    s32 distance;
    KawaiGradientVertex* vertices;
    u32 w0;
    u32 w1;
    u32 w2;
    u32 w3;
    u32* data;
    s16 level;
    s16 range;

    count = part->vertexCount;
    i = 0;
    vertices = (KawaiGradientVertex*)getScratchAddr(0);
    level = KAWAI_GRADIENT_LEVEL;
    range = KAWAI_GRADIENT_TARGET_LEVEL - level;
    data = (u32*)PART_DATA(part);
    w0 = data[1];
    w1 = data[2];
    w2 = data[3];
    w3 = data[4];
    positions = (SVECTOR*)(data + 1);
    for (; i < count / 3; i++) {
        s32 vertex = i * 3;
        u32* words;

        gte_LoadTwoVertices();
        gte_ldsvrtrow2(&positions[vertex]);
        gte_rt();
        words = (u32*)&positions[vertex + 3];
        w0 = words[0];
        w1 = words[1];
        w2 = words[2];
        w3 = words[3];
        gte_rdMAC1(distance);
        vertices[vertex].inside = distance < 0;
        vertices[vertex].ratio = (distance << 12) / range;
        vertex++;
        gte_rdMAC2(distance);
        vertices[vertex].inside = distance < 0;
        vertices[vertex].ratio = (distance << 12) / range;
        vertex++;
        gte_rdMAC3(distance);
        vertices[vertex].inside = distance < 0;
        vertices[vertex].ratio = (distance << 12) / range;
    }
    for (i *= 3; i < count; i++) {
        gte_ldsvrtrow0(&positions[i]);
        gte_rt();
        gte_rdMAC1(distance);
        vertices[i].inside = distance < 0;
        vertices[i].ratio = (distance << 12) / range;
    }

    packets = PART_PACKETS(part);
    polygons = PART_DATA(part) + part->polygonsOffset;
    if (g_KawaiBufferIndex[0]) {
        packets += PART_PACKET_SIZE(part);
    }
    gte_lddp(16);
    r = KAWAI_GRADIENT_R << 4;
    g = KAWAI_GRADIENT_G << 4;
    b = KAWAI_GRADIENT_B << 4;
    // The casts here and to s16 below are needed for the same code.
    gte_SetFarColor((s32)KAWAI_GRADIENT_TARGET_R, (s32)KAWAI_GRADIENT_TARGET_G, (s32)KAWAI_GRADIENT_TARGET_B);
    counts = *(u32*)&part->polyGT4Count;
    count = counts & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_GT4), polygons += sizeof(FieldModelPolyGT4)) {
        if (IS_PACKET_LINKED(packets)) {
            indices = *(u32*)polygons;
            code = packets[PACKET_CODE];
            for (j = 0; j < 4; j++) {
                u32 vertex = (indices >> (j * 8)) & 0xFF;
                color = ((u32*)polygons)[j + 1];
                if ((s16)vertices[vertex].inside) {
                    gte_lddp(vertices[vertex].ratio);
                    gte_ldIR3x(r, g, b);
                    gte_intpl();
                    gte_stIR3x(blendR, blendG, blendB);
                    gte_lddp(16);
                    gte_ldMAC1((s32)(s16)blendR);
                    gte_ldMAC2((s32)(s16)blendG);
                    gte_ldMAC3((s32)(s16)blendB);
                    gte_LoadPackedColor(color);
                    gte_gpl0();
                    gte_strgb(packets + PACKET_COLOR + j * 12);
                } else {
                    *(u32*)(packets + PACKET_COLOR + j * 12) = color;
                }
            }
            packets[PACKET_CODE] = code;
        }
    }
    count = (counts & 0xFF00) >> 8;
    for (i = 0; i < count; i++, packets += sizeof(POLY_GT3), polygons += sizeof(FieldModelPolyGT3)) {
        if (IS_PACKET_LINKED(packets)) {
            indices = *(u32*)polygons;
            code = packets[PACKET_CODE];
            for (j = 0; j < 3; j++) {
                u32 vertex = (indices >> (j * 8)) & 0xFF;
                color = ((u32*)polygons)[j + 1];
                if ((s16)vertices[vertex].inside) {
                    gte_lddp(vertices[vertex].ratio);
                    gte_ldIR3x(r, g, b);
                    gte_intpl();
                    gte_stIR3x(blendR, blendG, blendB);
                    gte_lddp(16);
                    gte_ldMAC1((s32)(s16)blendR);
                    gte_ldMAC2((s32)(s16)blendG);
                    gte_ldMAC3((s32)(s16)blendB);
                    gte_LoadPackedColor(color);
                    gte_gpl0();
                    gte_strgb(packets + PACKET_COLOR + j * 12);
                } else {
                    *(u32*)(packets + PACKET_COLOR + j * 12) = color;
                }
            }
            packets[PACKET_CODE] = code;
        }
    }
    count = (counts >> 16) & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_FT4), polygons += sizeof(FieldModelPolyFT4)) {
        if (IS_PACKET_LINKED(packets)) {
            s32 sum;
            s32 blendR, blendG, blendB;

            indices = *(u32*)polygons;
            code = packets[PACKET_CODE];
            sum = SUM_INSIDE4(vertices, indices);
            if (sum) {
                gte_lddp(((sum - level) << 12) / range);
                gte_ldIR3x(r, g, b);
                gte_intpl();
                gte_stIR3x(blendR, blendG, blendB);
                gte_lddp(16);
                gte_ldMAC1((s32)(s16)blendR);
                gte_ldMAC2((s32)(s16)blendG);
                gte_ldMAC3((s32)(s16)blendB);
                color = *(u32*)(polygons + 4);
                gte_LoadPackedColor(color);
                gte_gpl0();
                gte_strgb(packets + PACKET_COLOR);
            } else {
                *(u32*)(packets + PACKET_COLOR) = *(u32*)(polygons + 4);
            }
            packets[PACKET_CODE] = code;
        }
    }
    count = counts >> 24;
    for (i = 0; i < count; i++, packets += sizeof(POLY_FT3), polygons += sizeof(FieldModelPolyFT3)) {
        if (IS_PACKET_LINKED(packets)) {
            s16 sum;

            indices = *(u32*)polygons;
            code = packets[PACKET_CODE];
            sum = SUM_INSIDE3(vertices, indices);
            if (sum) {
                gte_lddp(((sum - level) << 12) / range);
                gte_ldIR3x(r, g, b);
                gte_intpl();
                gte_stIR3x(blendR, blendG, blendB);
                gte_lddp(16);
                gte_ldMAC1((s32)(s16)blendR);
                gte_ldMAC2((s32)(s16)blendG);
                gte_ldMAC3((s32)(s16)blendB);
                color = *(u32*)(polygons + 4);
                gte_LoadPackedColor(color);
                gte_gpl0();
                gte_strgb(packets + PACKET_COLOR);
            } else {
                *(u32*)(packets + PACKET_COLOR) = *(u32*)(polygons + 4);
            }
            packets[PACKET_CODE] = code;
        }
    }
    counts = *(u32*)&part->polyF3Count;
    count = counts & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_F3), polygons += sizeof(FieldModelPolyF3)) {
        if (IS_PACKET_LINKED(packets)) {
            s16 sum;

            indices = *(u32*)polygons;
            code = packets[PACKET_CODE];
            sum = SUM_INSIDE3(vertices, indices);
            if (sum) {
                gte_lddp(((sum - level) << 12) / range);
                gte_ldIR3x(r, g, b);
                gte_intpl();
                gte_stIR3x(blendR, blendG, blendB);
                gte_lddp(16);
                gte_ldMAC1((s32)(s16)blendR);
                gte_ldMAC2((s32)(s16)blendG);
                gte_ldMAC3((s32)(s16)blendB);
                color = *(u32*)(polygons + 4);
                gte_LoadPackedColor(color);
                gte_gpl0();
                gte_strgb(packets + PACKET_COLOR);
            } else {
                *(u32*)(packets + PACKET_COLOR) = *(u32*)(polygons + 4);
            }
            packets[PACKET_CODE] = code;
        }
    }
    count = (counts & 0xFF00) >> 8;
    for (i = 0; i < count; i++, packets += sizeof(POLY_F4), polygons += sizeof(FieldModelPolyF4)) {
        if (IS_PACKET_LINKED(packets)) {
            s16 sum;

            indices = *(u32*)polygons;
            code = packets[PACKET_CODE];
            sum = SUM_INSIDE4(vertices, indices);
            if (sum) {
                gte_lddp(((sum - level) << 12) / range);
                gte_ldIR3x(r, g, b);
                gte_intpl();
                gte_stIR3x(blendR, blendG, blendB);
                gte_lddp(16);
                gte_ldMAC1((s32)(s16)blendR);
                gte_ldMAC2((s32)(s16)blendG);
                gte_ldMAC3((s32)(s16)blendB);
                color = *(u32*)(polygons + 4);
                gte_LoadPackedColor(color);
                gte_gpl0();
                gte_strgb(packets + PACKET_COLOR);
            } else {
                *(u32*)(packets + PACKET_COLOR) = *(u32*)(polygons + 4);
            }
            packets[PACKET_CODE] = code;
        }
    }
    count = (counts >> 16) & 0xFF;
    for (i = 0; i < count; i++, packets += sizeof(POLY_G3), polygons += sizeof(FieldModelPolyG3)) {
        if (IS_PACKET_LINKED(packets)) {
            indices = *(u32*)polygons;
            code = packets[PACKET_CODE];
            for (j = 0; j < 3; j++) {
                u32 vertex = indices & 0xFF;
                indices >>= 8;
                if ((s16)vertices[vertex].inside) {
                    u32 red, green, blue;

                    gte_lddp(vertices[vertex].ratio);
                    gte_ldIR3x(r, g, b);
                    gte_intpl();
                    color = ((u32*)polygons)[j + 1];
                    red = (color << 4) & 0xFF0;
                    gte_lddp(1);
                    green = (color >> 4) & 0xFF0;
                    blue = (color >> 12) & 0xFF0;
                    gte_LoadMAC(red, green, blue);
                    gte_gpl0();
                    gte_strgb(packets + PACKET_COLOR + j * 8);
                } else {
                    color = ((u32*)polygons)[j + 1];
                    *(u32*)(packets + PACKET_COLOR + j * 8) = color;
                }
            }
            packets[PACKET_CODE] = code;
        }
    }
    count = counts >> 24;
    for (i = 0; i < count; i++, packets += sizeof(POLY_G4), polygons += sizeof(FieldModelPolyG4)) {
        if (IS_PACKET_LINKED(packets)) {
            indices = *(u32*)polygons;
            code = packets[PACKET_CODE];
            for (j = 0; j < 4; j++) {
                u32 vertex = indices & 0xFF;
                indices >>= 8;
                if ((s16)vertices[vertex].inside) {
                    gte_lddp(vertices[vertex].ratio);
                    gte_ldIR3x(r, g, b);
                    gte_intpl();
                    color = ((u32*)polygons)[j + 1];
                    gte_lddp(1);
                    gte_LoadMAC((color << 4) & 0xFF0, (color >> 4) & 0xFF0, (color >> 12) & 0xFF0);
                    gte_gpl0();
                    gte_strgb(packets + PACKET_COLOR + j * 8);
                } else {
                    color = ((u32*)polygons)[j + 1];
                    *(u32*)(packets + PACKET_COLOR + j * 8) = color;
                }
            }
            packets[PACKET_CODE] = code;
        }
    }
}

// The light waits, circles the model twice with a short break in between and starts again.
enum { POINT_LIGHT_WAIT, POINT_LIGHT_TURN1, POINT_LIGHT_BREAK, POINT_LIGHT_TURN2 };

static s32 KawaiAnimatedPointLight(FieldModel* model, u8* params) {
    FieldKawaiPointLight* light = &g_KawaiWork.data[params[1]].pointLight;

    switch (params[0]) {
    case KAWAI_START: {
        FieldModelPart* parts = (FieldModelPart*)(MODEL_DATA(model) + model->partsOffset);
        s32 i;

        for (i = 0; i < model->partCount; i++) {
            parts[i].visible = 0;
        }
        light->phase = 0;
        light->timer = 0;
        light->state = POINT_LIGHT_WAIT;
        light->r = 0;
        light->g = 0;
        light->b = 0;
        light->phaseStep = 16;
        light->waitFrames = 100;
        light->radius = 2048;
        light->xShift = 4;
        light->yShift = 4;
        light->zShift = 5;
        light->zPhaseShift = 0;
        light->zOffset = 0;
        // Orbit, speed and reach depend on the model, which is told by the size of its parts.
        if (model->partCount == 1) {
            if (parts[0].vertexCount == 54 && parts[0].polyG4Count == 48) {
                light->phaseStep = 32;
                light->radius = 1024;
                light->waitFrames = 16;
                light->zShift = 9;
            } else if (parts[0].vertexCount == 30 && parts[0].polyG4Count >= 27) {
                light->radius = 512;
                light->xShift = 7;
                light->yShift = 7;
                light->zShift = 6;
                light->zOffset = 16;
            } else if ((parts[0].vertexCount == 34 &&
                        ((parts[0].polyG3Count >= 62 && parts[0].polyG3Count <= 63) || parts[0].polyG3Count == 59)) ||
                       (parts[0].vertexCount == 33 && parts[0].polyG3Count == 54)) {
                light->radius = 224;
                light->xShift = 6;
                light->yShift = 6;
                light->zShift = 7;
            } else if (parts[0].vertexCount == 72 && parts[0].polyG3Count == 140) {
                light->phaseStep = 32;
            } else if (parts[0].vertexCount == 40 && parts[0].polyG3Count == 36) {
                light->phaseStep = 12;
                light->radius = 1024;
                light->xShift = 7;
                light->yShift = 7;
                light->zShift = 7;
            }
        } else if (model->partCount == 4) {
            if (parts[0].vertexCount == 24 && parts[1].vertexCount == 32) {
                light->phaseStep = 24;
                light->radius = 1024;
                light->xShift = 5;
                light->yShift = 5;
                light->zShift = 6;
                light->zOffset = 40;
            } else if (parts[0].vertexCount == 16 && parts[1].vertexCount == 34) {
                light->phaseStep = 16;
                light->radius = 1024;
                light->xShift = 6;
                light->yShift = 6;
                light->zShift = 5;
                light->zOffset = 16;
            } else if (parts[0].vertexCount == 36 && parts[1].vertexCount == 36) {
                light->phaseStep = 8;
                light->radius = 2048;
                light->xShift = 6;
                light->yShift = 6;
                light->zShift = 5;
                light->zOffset = 64;
            }
        } else if (model->partCount >= 2 && model->partCount <= 3) {
            light->phaseStep = 24;
            light->radius = 1024;
            light->xShift = 5;
            light->yShift = 5;
            light->zShift = 5;
            light->zOffset = 16;
        }
        return 1;
    }
    case KAWAI_RUN: {
        u8* lightParams = g_KawaiWork.params;

        if (model->visible) {
            FieldModelPart* parts = (FieldModelPart*)(MODEL_DATA(model) + model->partsOffset);
            MATRIX* partMatrices = MODEL_MATRICES(model);
            SVECTOR* position;
            SVECTOR* transformed;
            MATRIX* matrix;
            s32 i;
            s32 scale;
            s32 radius;

            for (i = 0; i < model->partCount; i++) {
                gte_SetRotMatrix(&partMatrices[parts[i].boneIndex]);
                gte_SetTransMatrix(&partMatrices[parts[i].boneIndex]);
                KawaiDrawPart(&parts[i]);
            }
            position = (SVECTOR*)getScratchAddr(128);
            transformed = (SVECTOR*)getScratchAddr(130);
            matrix = (MATRIX*)getScratchAddr(132);
            if (model->scale > 512) {
                scale = model->scale / 512;
            } else {
                scale = 1;
            }
            position->vx = (g_FieldSinCosTable[(u8)light->phase][1] >> light->xShift) * scale;
            position->vy = (-g_FieldSinCosTable[(u8)light->phase][0] >> light->yShift) * scale;
            position->vz =
                ((g_FieldSinCosTable[(u8)(light->phase >> light->zPhaseShift)][0] >> light->zShift) + light->zOffset) *
                scale;
            position->vx += model->translationX;
            position->vy += model->translationY;
            position->vz += model->translationZ;
            matrix->m[0][0] = KAWAI_READ_S16(params, 2);
            matrix->m[0][1] = KAWAI_READ_S16(params, 4);
            matrix->m[0][2] = KAWAI_READ_S16(params, 6);
            matrix->m[1][0] = KAWAI_READ_S16(params, 8);
            matrix->m[1][1] = KAWAI_READ_S16(params, 10);
            matrix->m[1][2] = KAWAI_READ_S16(params, 12);
            matrix->m[2][0] = KAWAI_READ_S16(params, 14);
            matrix->m[2][1] = KAWAI_READ_S16(params, 16);
            matrix->m[2][2] = KAWAI_READ_S16(params, 18);
            matrix->t[0] = KAWAI_READ_S32(params, 20);
            matrix->t[1] = KAWAI_READ_S32(params, 24);
            matrix->t[2] = KAWAI_READ_S32(params, 28);
            gte_SetRotMatrix(matrix);
            gte_SetTransMatrix(matrix);
            gte_ldv0(position);
            gte_rt();
            gte_stsv(transformed);
            radius = light->radius * scale;
            KAWAI_WRITE_S16(lightParams, 0, transformed->vx);
            KAWAI_WRITE_S16(lightParams, 2, transformed->vy);
            KAWAI_WRITE_S16(lightParams, 4, transformed->vz);
            KAWAI_WRITE_S16(lightParams, 6, radius);
            KAWAI_WRITE_S16(lightParams, 8, light->r);
            KAWAI_WRITE_S16(lightParams, 10, light->g);
            KAWAI_WRITE_S16(lightParams, 12, light->b);
            KAWAI_WRITE_S16(lightParams, 14, 192);
            KAWAI_WRITE_S16(lightParams, 16, 192);
            KAWAI_WRITE_S16(lightParams, 18, 192);
            for (i = 0; i < model->partCount; i++) {
                parts[i].visible = 1;
            }
            if (model->partCount == 4) {
                if (parts[0].vertexCount == 24 && parts[1].vertexCount == 32) {
                    parts[3].visible = 0;
                    parts[0].visible = 0;
                } else if (parts[0].vertexCount == 16 && parts[1].vertexCount == 34) {
                    parts[2].visible = 0;
                    parts[0].visible = 0;
                } else if (parts[0].vertexCount == 36 && parts[1].vertexCount == 36) {
                    parts[1].visible = 0;
                    parts[0].visible = 0;
                }
            }
            KawaiSetLightingToModelPkts(model, lightParams);
            for (i = 0; i < model->partCount; i++) {
                parts[i].visible = 0;
            }
            switch (light->state) {
            case POINT_LIGHT_WAIT:
                if (++light->timer >= light->waitFrames) {
                    light->r = 1024;
                    light->g = 1024;
                    light->b = 1024;
                    light->phase = 0;
                    light->state = POINT_LIGHT_TURN1;
                }
                break;
            case POINT_LIGHT_TURN1:
                light->phase += light->phaseStep;
                if (light->phase >= 288) {
                    light->timer = 0;
                    light->r = 0;
                    light->g = 0;
                    light->b = 0;
                    light->state = POINT_LIGHT_BREAK;
                }
                break;
            case POINT_LIGHT_BREAK:
                if (++light->timer >= 10) {
                    light->r = 1024;
                    light->g = 1024;
                    light->b = 1024;
                    light->phase = 0;
                    light->state = POINT_LIGHT_TURN2;
                }
                break;
            case POINT_LIGHT_TURN2:
                light->phase += light->phaseStep;
                if (light->phase >= 288) {
                    light->timer = 0;
                    light->r = 0;
                    light->g = 0;
                    light->b = 0;
                    light->state = POINT_LIGHT_WAIT;
                }
                break;
            }
        }
        return 0;
    }
    }
    return 0;
}
#endif
