//! PSYQ=3.3 CC1=2.6.3
#include "../kawai_model.h"
#include "world_animations.h"
#include "world_math.h"
#include <host/enhancements.h>
#include "world_render.h"
#include <libetc.h>

typedef struct {
    u32 size; // in bytes, with this header
    RECT rect;
    u32 data[1];
} WorldImage;

#define SCREEN_CENTER_X 160

void WorldPrimitivesInit(void) {
    POLY_GT3* triangle;
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < MAX_TRIANGLES; j++) {
            triangle = &g_WorldBuffers[i].triangles[j];
            setPolyGT3(triangle);
        }
        SetDrawMode(&g_WorldDrawModes[i], 0, 1, 0, NULL);
    }
    WorldCreateSkyboxOverlayRenderBuffers();
}

void WorldPrepareForRender(void) {
    s32 x;
    s32 y;

    WorldSetRenderBuffers();
    SetGeomScreen(g_WorldScreenDistance);
    if (g_WorldShaking) {
        x = (WorldRandom() >> 6) + SCREEN_CENTER_X - 2;
        y = (WorldRandom() >> 6) - 2;
        SetGeomOffset(x, y + g_WorldScreenShift);
    } else {
        SetGeomOffset(SCREEN_CENTER_X, g_WorldScreenShift);
    }
    g_WorldKawaiParam0 = 12;
    g_KawaiOt = g_WorldOt;
    ClearOTagR(g_WorldOt, WORLD_OT_SIZE);
}

void WorldRenderAll(s16 frames) {
    s32 far = WORLD_OT_FAR;
    u32 i;
    WorldImage* image;
    s32 skip;
    u32* base;
    WorldTextureAnimation* animation;

    addPrim(&g_WorldOt[far], &g_WorldDrawModes[WorldGetCurrRenderBufferId()]);
    if (g_WorldSkyVisible) {
        addPrim(&g_WorldOt[far], WorldGetSkyboxOverlayCurrRenderBuffer());
        addPrim(&g_WorldOt[far], WorldGetSkyDrawMode());
    }
    VSync(1);
    animation = g_WorldTextureAnimations.list.items;
    for (i = 0; i < g_WorldTextureAnimations.list.count; i++) {
        skip = (animation->size >> 2) * (VSync(-1) / animation->duration % animation->frames);
        base = g_WorldTextureAnimations.words + skip;
        image = (WorldImage*)(base + (animation->offset >> 2));
        animation++;
        LoadImage(&image->rect, image->data);
    }
    DrawSync(0);
    HostInterpolationPreparePresent(frames >= 2 ? g_WorldBuffer->draw.clip.y : -1);
    VSync(frames - (frames == 1));
    ResetGraph(1);
    PutDrawEnv(&g_WorldBuffer->draw);
    PutDispEnv(&g_WorldBuffer->display);
    HostInterpolationBeginFrame();
    DrawOTag(&g_WorldOt[far]);
}

void WorldSetShaking(s32 on) { g_WorldShaking = on; }

// NULL while the sky is hidden
OT_TYPE* WorldGetSkyOt(void) {
    if (!g_WorldSkyVisible) {
        return NULL;
    }
    return &g_WorldOt[WORLD_OT_FAR];
}
