//! PSYQ=3.3

#include "highway_private.h"

void HighwayKawaiModelsInit(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 count;

    g_HighwayModelInitCounter0 = 0;
    g_HighwayModelInitCounter1 = 0;
    g_HighwayModelInitCounter2 = 0;
    g_HighwayKawaiPktCursor = (u8*)HIGHWAY_KAWAI_PACKET_ADDR;
    g_HighwayKawai = (FieldModelFile*)HIGHWAY_KAWAI_ADDR;
    g_HighwayKawaiModels = MODEL_LIST(g_HighwayKawai);
    for (i = 0; i < g_HighwayKawai->count; i++) {
        g_HighwayKawaiPktCursor = KawaiInitModel(&g_HighwayKawaiModels[i], g_HighwayKawaiPktCursor, i);
        g_HighwayKawaiModels[i].visible = 0;
        g_HighwayKawaiStates[i].lastAnimation = g_HighwayKawaiModels[i].animationCount - 1;
        // 256 is a full turn.
        g_HighwayKawaiModels[i].rotationX = 256 / 4;
        g_HighwayKawaiModels[i].rotationY = 0;
        g_HighwayKawaiModels[i].rotationZ = 256 / 2;
    }
    for (i = 0; i < g_HighwayKawai->count; i++) {
        for (k = LEN(g_HighwayKawaiStates[i].lastFrame) - 1; k >= 0; k--) {
            g_HighwayKawaiStates[i].lastFrame[k] = 0;
        }
        count = g_HighwayKawaiModels[i].animationCount;
        for (j = 0; j < count; j++) {
            g_HighwayKawaiAnim = &GET_ANIMATIONS(&g_HighwayKawaiModels[i])[j];
            g_HighwayKawaiStates[i].lastFrame[j] = g_HighwayKawaiAnim->frameCount - 1;
        }
        g_HighwayKawaiStates[i].m.t[0] = 0;
        g_HighwayKawaiStates[i].m.t[1] = 0;
        g_HighwayKawaiStates[i].m.t[2] = 0;
        g_HighwayKawaiStates[i].unused98 = 0;
        g_HighwayKawaiStates[i].unused9C = 0;
        g_HighwayKawaiStates[i].animation = 0;
        g_HighwayKawaiStates[i].frame = 0;
        g_HighwayKawaiStates[i].unusedA8 = 0;
        g_HighwayKawaiStates[i].flash = 0;
        g_HighwayKawaiStates[i].applyFlash = 0;
    }
}

// Add a grey to the colours of a model.
#define LIGHT_MODEL(model, grey)                                                                                       \
    {                                                                                                                  \
        KAWAI_WRITE_S16(g_HighwayKawaiLight, 0, grey);                                                                 \
        KAWAI_WRITE_S16(g_HighwayKawaiLight, 2, grey);                                                                 \
        KAWAI_WRITE_S16(g_HighwayKawaiLight, 4, grey);                                                                 \
        g_HighwayKawaiLight[6] = KAWAI_COLOR_ALL;                                                                      \
        KawaiAddColorToModel(model, g_HighwayKawaiLight);                                                              \
    }

void HighwayKawaiModelsUpdate(void) {
    HighwayKawaiState* state;
    s32 i;

    state = g_HighwayKawaiStates;
    for (i = 0; i < g_HighwayKawai->count; i++, state++) {
        *getScratchAddr(0) = KAWAI_MOVE_BONES | KAWAI_PLACE_MODEL;
        KawaiBuildBoneMatrices(&g_HighwayKawaiModels[i], &state->m, state->animation, state->frame);
    }
    state = g_HighwayKawaiStates;
    for (i = 0; i < g_HighwayKawai->count; i++, state++) {
        if (state->applyFlash == 1) {
            LIGHT_MODEL(&g_HighwayKawaiModels[i], state->flash);
            state->applyFlash = 0;
        }
        if (state->flash > 0) {
            state->flash -= HIGHWAY_FLASH_FADE;
            LIGHT_MODEL(&g_HighwayKawaiModels[i], state->flash);
            if (state->flash < 0) {
                state->flash = 0;
            }
            state->applyFlash = 1;
        }
    }
    for (i = 0; i < g_HighwayKawai->count; i++) {
        KawaiDrawModel(&g_HighwayKawaiModels[i]);
    }
}
