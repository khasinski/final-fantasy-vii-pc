//! PSYQ=3.3 G=0 COMM=true

#include "main/main_private.h"
#include <host/enhancements.h>

// Blending modes of GetTPage
enum {
    FADE_ADD = 1,
    FADE_SUBTRACT = 2,
};

static void SysFadeSetDrawMode(s32 abr) {
    u16 tpage;

    tpage = GetTPage(0, abr, 0, 0);
    SetDrawMode(&g_FadePrims[0].mode, 0, 0, tpage, NULL);
    SetDrawMode(&g_FadePrims[1].mode, 0, 0, tpage, NULL);
}

void SysFadeInitPoly(void) {
    s32 i;
    s32 j;

    for (i = 0; i < LEN(g_FadePrims); i++) {
        for (j = 0; j < LEN(g_FadePrims[i].tile); j++) {
            SetTile(&g_FadePrims[i].tile[j]);
            SetSemiTrans(&g_FadePrims[i].tile[j], 1);
            SetShadeTex(&g_FadePrims[i].tile[j], 1);
            setRGB0(&g_FadePrims[i].tile[j], 0, 0, 0);
            setWH(&g_FadePrims[i].tile[j], 160, 224);
        }
    }
    setXY0(&g_FadePrims[0].tile[0], 0, 0);
    setXY0(&g_FadePrims[0].tile[1], 160, 0);
    setXY0(&g_FadePrims[1].tile[0], 0, 0);
    setXY0(&g_FadePrims[1].tile[1], 160, 0);
}

void SysFadeCopyScreen(void) {
    HostInterpolationReset();
    // copy the shown buffer onto the other one
    MoveImage(&g_DispEnvs[g_RenderBufferIndex].disp, g_DispEnvs[(g_RenderBufferIndex + 1) & 1].disp.x,
              g_DispEnvs[(g_RenderBufferIndex + 1) & 1].disp.y);
    while (DrawSync(1)) {
    }
}

static void SysFadeSyncWidth(s32 buf) {
    if (HostWidescreen()) {
        setXY0(&g_FadePrims[buf].tile[0], -160, 0);
        setWH(&g_FadePrims[buf].tile[0], 320, 224);
        setXY0(&g_FadePrims[buf].tile[1], 160, 0);
        setWH(&g_FadePrims[buf].tile[1], 320, 224);
    } else {
        setXY0(&g_FadePrims[buf].tile[0], 0, 0);
        setWH(&g_FadePrims[buf].tile[0], 160, 224);
        setXY0(&g_FadePrims[buf].tile[1], 160, 0);
        setWH(&g_FadePrims[buf].tile[1], 160, 224);
    }
}

static void SysFadeSetPolyMonochrome(s32 level) {
    SysFadeSyncWidth(g_RenderBufferIndex);
    ClearOTagR(&g_FadeOT[g_RenderBufferIndex], 1);
    setRGB0(&g_FadePrims[g_RenderBufferIndex].tile[0], level, level, level);
    setRGB0(&g_FadePrims[g_RenderBufferIndex].tile[1], level, level, level);
    addPrim(&g_FadeOT[g_RenderBufferIndex], &g_FadePrims[g_RenderBufferIndex].tile[0]);
    addPrim(&g_FadeOT[g_RenderBufferIndex], &g_FadePrims[g_RenderBufferIndex].tile[1]);
    addPrim(&g_FadeOT[g_RenderBufferIndex], &g_FadePrims[g_RenderBufferIndex].mode);
}

// The colour is scaled by the fade level, out of 256.
static void SysFadeSetPolyRgbGradual(s16 r, s16 g, s16 b) {
    SysFadeSyncWidth(g_RenderBufferIndex);
    ClearOTagR(&g_FadeOT[g_RenderBufferIndex], 1);
    setRGB0(&g_FadePrims[g_RenderBufferIndex].tile[0], g_FieldState.fadeAdjust * r / 256,
            g_FieldState.fadeAdjust * g / 256, g_FieldState.fadeAdjust * b / 256);
    setRGB0(&g_FadePrims[g_RenderBufferIndex].tile[1], g_FieldState.fadeAdjust * r / 256,
            g_FieldState.fadeAdjust * g / 256, g_FieldState.fadeAdjust * b / 256);
    addPrim(&g_FadeOT[g_RenderBufferIndex], &g_FadePrims[g_RenderBufferIndex].tile[0]);
    addPrim(&g_FadeOT[g_RenderBufferIndex], &g_FadePrims[g_RenderBufferIndex].tile[1]);
    addPrim(&g_FadeOT[g_RenderBufferIndex], &g_FadePrims[g_RenderBufferIndex].mode);
}

static void SysFadeSetPolyRgbDirect(s16 r, s16 g, s16 b) {
    SysFadeSyncWidth(g_RenderBufferIndex);
    ClearOTagR(&g_FadeOT[g_RenderBufferIndex], 1);
    setRGB0(&g_FadePrims[g_RenderBufferIndex].tile[0], r, g, b);
    setRGB0(&g_FadePrims[g_RenderBufferIndex].tile[1], r, g, b);
    addPrim(&g_FadeOT[g_RenderBufferIndex], &g_FadePrims[g_RenderBufferIndex].tile[0]);
    addPrim(&g_FadeOT[g_RenderBufferIndex], &g_FadePrims[g_RenderBufferIndex].tile[1]);
    addPrim(&g_FadeOT[g_RenderBufferIndex], &g_FadePrims[g_RenderBufferIndex].mode);
}

static void SysFadeStepsDec(void) {
    g_FieldState.mapDisplayDisabled = 0;
    g_FieldState.fadeAdjust -= g_FieldState.fadeSpeed;
    if (g_FieldState.fadeAdjust <= 0 || g_FieldMoviePlaying == 1) {
        g_FieldState.fadeType = FFT_INSTANT;
        g_FieldState.fadeAdjust = 0;
    }
}

static void SysFadeStepsInc(void) {
    g_FieldState.mapDisplayDisabled = 0;
    g_FieldState.fadeAdjust += g_FieldState.fadeSpeed;
    if (g_FieldState.fadeAdjust > 255) {
        g_FieldState.fadeAdjust = 255;
    }
}

static s16 SysFadeColorInterpolate(s16 from, s16 to, s16 step, s16 numSteps) {
    return from + (s16)(to - from) * step / numSteps;
}

// For the NFADE opcode: fadeAdjust counts the steps, fadeSpeed is their number.
static void SysFadeSetPolyRgbInterpolate(void) {
    g_FieldState.mapDisplayDisabled = 0;
    g_FieldState.fadeAdjust++;
    if (g_FieldState.fadeAdjust >= g_FieldState.fadeSpeed) {
        g_FieldState.nFadeRedStart = g_FieldState.nFadeRedTarget;
        g_FieldState.nFadeGreenStart = g_FieldState.nFadeGreenTarget;
        g_FieldState.nFadeBlueStart = g_FieldState.nFadeBlueTarget;
        g_FieldState.fadeAdjust = g_FieldState.fadeSpeed;
    }
    g_FieldState.fadeRed = SysFadeColorInterpolate(g_FieldState.nFadeRedStart, g_FieldState.nFadeRedTarget,
                                                   g_FieldState.fadeAdjust, g_FieldState.fadeSpeed);
    g_FieldState.fadeGreen = SysFadeColorInterpolate(g_FieldState.nFadeGreenStart, g_FieldState.nFadeGreenTarget,
                                                     g_FieldState.fadeAdjust, g_FieldState.fadeSpeed);
    g_FieldState.fadeBlue = SysFadeColorInterpolate(g_FieldState.nFadeBlueStart, g_FieldState.nFadeBlueTarget,
                                                    g_FieldState.fadeAdjust, g_FieldState.fadeSpeed);
    SysFadeSetPolyRgbDirect(g_FieldState.fadeRed, g_FieldState.fadeGreen, g_FieldState.fadeBlue);
}

// Runs from the VSync callback. The fade of a field change takes 34 frames, the others 18.
void SysFadeBgUpdate(void) {
    if (g_BgFadeMode == FFT_SYS_FADE_TO_BLACK_FIELD_CHANGE) {
        g_FieldState.fadeAdjust++;
        if (g_FieldState.fadeAdjust == 34) {
            g_FieldState.fadeType = FFT_INSTANT;
            g_VSyncRenderMode = VSYNC_RENDER_NONE;
            g_BgFadeMode = FFT_INSTANT;
        }
        SysFadeSetDrawMode(FADE_SUBTRACT);
        SysFadeSetPolyMonochrome(16);
    } else {
        g_FieldState.fadeAdjust++;
        if (g_FieldState.fadeAdjust == 18) {
            g_FieldState.fadeType = FFT_INSTANT;
            g_VSyncRenderMode = VSYNC_RENDER_NONE;
            g_BgFadeMode = FFT_INSTANT;
        }
        SysFadeSetDrawMode(FADE_SUBTRACT);
        SysFadeSetPolyMonochrome(32);
    }
}

// Runs one frame of the current field fade.
void SysFadeUpdate(void) {
    switch (g_FieldState.fadeType) {
    case FFT_INSTANT:
        g_FieldState.mapDisplayDisabled = 0;
        g_FieldState.nFadeRedStart = 0;
        g_FieldState.nFadeGreenStart = 0;
        g_FieldState.nFadeBlueStart = 0;
        break;
    case FFT_INV4_TO_FIELD_SUB:
        SysFadeSetDrawMode(FADE_SUBTRACT);
        SysFadeStepsDec();
        SysFadeSetPolyRgbGradual(256 - g_FieldState.fadeRed, 256 - g_FieldState.fadeGreen, 256 - g_FieldState.fadeBlue);
        break;
    case FFT_FIELD_TO_INV4_SUB:
        SysFadeSetDrawMode(FADE_SUBTRACT);
        SysFadeStepsInc();
        SysFadeSetPolyRgbGradual(256 - g_FieldState.fadeRed, 256 - g_FieldState.fadeGreen, 256 - g_FieldState.fadeBlue);
        break;
    // Bug in the next two: a component of 0 gives 256, which is 0 in a byte, so nothing is subtracted.
    case FFT_INSTANT_INV1_SUB_HOLD_FIELD:
        SysFadeSetDrawMode(FADE_SUBTRACT);
        SysFadeStepsDec();
        SysFadeSetPolyRgbDirect(256 - g_FieldState.fadeRed, 256 - g_FieldState.fadeGreen, 256 - g_FieldState.fadeBlue);
        break;
    case FFT_INSTANT_INV1_SUB_HOLD_COLOR:
        SysFadeSetDrawMode(FADE_SUBTRACT);
        SysFadeStepsInc();
        SysFadeSetPolyRgbDirect(256 - g_FieldState.fadeRed, 256 - g_FieldState.fadeGreen, 256 - g_FieldState.fadeBlue);
        break;
    case FFT_SYS_FADE_TO_BLACK_FIELD_CHANGE:
        ++g_FieldState.fadeAdjust;
        if (g_FieldState.fadeAdjust == 34) {
            g_FieldState.fadeType = FFT_INSTANT;
            g_VSyncRenderMode = VSYNC_RENDER_NONE;
            break;
        }
        SysFadeSetDrawMode(FADE_SUBTRACT);
        SysFadeSetPolyMonochrome(16);
        break;
    case FFT_SYS_FADE_TO_BLACK_MENU:
        ++g_FieldState.fadeAdjust;
        if (g_FieldState.fadeAdjust == 18) {
            g_FieldState.fadeType = FFT_INSTANT;
            g_VSyncRenderMode = VSYNC_RENDER_NONE;
            break;
        }
        SysFadeSetDrawMode(FADE_SUBTRACT);
        SysFadeSetPolyMonochrome(32);
        break;
    case FFT_INSTANT_BLACK:
        g_FieldState.mapDisplayDisabled = 1;
        break;
    case FFT_STANDARD_TO_FIELD_ADD:
        SysFadeSetDrawMode(FADE_ADD);
        SysFadeStepsDec();
        SysFadeSetPolyRgbGradual(g_FieldState.fadeRed, g_FieldState.fadeGreen, g_FieldState.fadeBlue);
        break;
    case FFT_FIELD_TO_STANDARD_ADD:
        g_FieldState.mapDisplayDisabled = 0;
        SysFadeSetDrawMode(FADE_ADD);
        SysFadeStepsInc();
        SysFadeSetPolyRgbGradual(g_FieldState.fadeRed, g_FieldState.fadeGreen, g_FieldState.fadeBlue);
        break;
    case FFT_INSTANT_STANDARD_ADD_HOLD_FIELD:
        SysFadeSetDrawMode(FADE_ADD);
        SysFadeStepsDec();
        SysFadeSetPolyRgbDirect(g_FieldState.fadeRed, g_FieldState.fadeGreen, g_FieldState.fadeBlue);
        break;
    case FFT_INSTANT_STANDARD_ADD_HOLD_COLOR:
        g_FieldState.mapDisplayDisabled = 0;
        SysFadeSetDrawMode(FADE_ADD);
        SysFadeStepsInc();
        SysFadeSetPolyRgbDirect(g_FieldState.fadeRed, g_FieldState.fadeGreen, g_FieldState.fadeBlue);
        break;
    case FFT_FIELD_TO_STANDARD_ADD_HOLD_COLOR:
        SysFadeSetDrawMode(FADE_ADD);
        SysFadeSetPolyRgbInterpolate();
        break;
    case FFT_FIELD_TO_STANDARD_SUB_HOLD_COLOR:
        SysFadeSetDrawMode(FADE_SUBTRACT);
        SysFadeSetPolyRgbInterpolate();
        break;
    }
}
