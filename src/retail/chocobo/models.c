//! PSYQ=4.0 CC1=2.7.2
//! JP: PSYQ=3.3 CC1=2.7.2 UNROLL=true FORCE_ADDR=true
//! JP_INT,PAL_FR,PAL_DE,PAL_ES: PSYQ=4.0 CC1=2.7.2 O=0 g=false gcoff=false

#include <libetc.h>
#include "chocobo_retail.h"

#define MODEL_SCALE 640

// Prepares the models and tints the birds. The registers are visible in the builds without optimization.
void ChocoboInitModels(FieldModelData* data, s32 course) {
    register u32 i;
    register FieldModel* model;
    register u32 id;

    g_ChocoboNextPacket = g_HostPacketPool;
    // Neither is used: the light parameters and KawaiAddColorToModel overwrite both words.
    *getScratchAddr(0) = KAWAI_MOVE_BONES | KAWAI_PLACE_MODEL;
    KAWAI_PART_FLAGS = KAWAI_COLOR_ALL;
    for (i = 0; i < NUM_CHOCOBO; i++) {
        g_ChocoboRacers[i].mountModel = i;
        model = &MODEL_LIST(data)[i];
        model->scale = MODEL_SCALE;
        g_ChocoboNextPacket = KawaiInitModel(model, g_ChocoboNextPacket, i);
        if (Savemap.memory_bank_3[CHOCOBO_VAR_SPECIAL_RIVAL] && i == 1) {
            SET_MODEL_LIGHT(-100, -100, -100);
            g_KawaiBufferIndex[0] = 0;
            KawaiAddColorToModel(model, g_ChocoboLightParams);
            g_KawaiBufferIndex[0] = 1;
            KawaiAddColorToModel(model, g_ChocoboLightParams);
            g_ChocoboLightColors[i].r = g_ChocoboLightColors[i].g = g_ChocoboLightColors[i].b = 64;
        } else if (g_ChocoboPlayerRacing && i == 0) {
            s32 color = Savemap.memory_bank_3[CHOCOBO_VAR_COLOR];
            g_ChocoboLightColors[i] = g_ChocoboPlayerLight[color];
            SET_MODEL_LIGHT(g_ChocoboPlayerLight[color].r, g_ChocoboPlayerLight[color].g,
                            g_ChocoboPlayerLight[color].b);
            g_KawaiBufferIndex[0] = 0;
            KawaiAddColorToModel(model, g_ChocoboLightParams);
            SET_MODEL_LIGHT(g_ChocoboPlayerLightAlt[color].r, g_ChocoboPlayerLightAlt[color].g,
                            g_ChocoboPlayerLightAlt[color].b);
            g_KawaiBufferIndex[0] = 1;
            KawaiAddColorToModel(model, g_ChocoboLightParams);
        } else {
            g_ChocoboLightColors[i] = g_ChocoboMountLight[i];
            SET_MODEL_LIGHT(g_ChocoboMountLight[i].r, g_ChocoboMountLight[i].g, g_ChocoboMountLight[i].b);
            g_KawaiBufferIndex[0] = 0;
            KawaiAddColorToModel(model, g_ChocoboLightParams);
            SET_MODEL_LIGHT(g_ChocoboMountLight[i].r, g_ChocoboMountLight[i].g, g_ChocoboMountLight[i].b);
            g_KawaiBufferIndex[0] = 1;
            KawaiAddColorToModel(model, g_ChocoboLightParams);
        }
    }

    id = NUM_CHOCOBO;
    if (g_ChocoboPlayerRacing) {
        g_ChocoboRacers[0].riderModel = Savemap.memory_bank_3[CHOCOBO_VAR_RIDER] + MODEL_PLAYER;
        model = &MODEL_LIST(data)[Savemap.memory_bank_3[CHOCOBO_VAR_RIDER] + MODEL_PLAYER];
    } else {
        g_ChocoboRacers[0].riderModel = MODEL_JOCKEY;
        model = &MODEL_LIST(data)[MODEL_JOCKEY];
    }
    model->scale = MODEL_SCALE;
    g_ChocoboNextPacket = KawaiInitModel(model, g_ChocoboNextPacket, id++);
    if (Savemap.memory_bank_3[CHOCOBO_VAR_SPECIAL_RIVAL]) {
        g_ChocoboRacers[1].riderModel = MODEL_JOE;
        model = &MODEL_LIST(data)[MODEL_JOE];
    } else {
        g_ChocoboRacers[1].riderModel = MODEL_JOCKEY + 1;
        model = &MODEL_LIST(data)[MODEL_JOCKEY + 1];
    }
    model->scale = MODEL_SCALE;
    g_ChocoboNextPacket = KawaiInitModel(model, g_ChocoboNextPacket, id++);
    for (i = MODEL_JOCKEY + 2; i < MODEL_PROPS; i++) {
        g_ChocoboRacers[i - MODEL_JOCKEY].riderModel = i;
        model = &MODEL_LIST(data)[i];
        model->scale = MODEL_SCALE;
        g_ChocoboNextPacket = KawaiInitModel(model, g_ChocoboNextPacket, id++);
    }
    for (i = MODEL_PROPS; i < data->modelCount; i++) {
        model = &MODEL_LIST(data)[i];
        model->scale = MODEL_SCALE;
        g_ChocoboNextPacket = KawaiInitModel(model, g_ChocoboNextPacket, id++);
    }
    for (i = 0; i < data->modelCount; i++) {
        model = &MODEL_LIST(data)[i];
        model->rotationX = MODEL_UPRIGHT_X;
        model->translationY = 0;
        model->rotationZ = MODEL_UPRIGHT_Z;
    }
    for (i = 0; i < g_ChocoboTrack->propCount; i++) {
        FieldModelPart* parts;

        if (!(TRACK_PART(ChocoboTrackProp, props)[i].flags & PROP_SEMI_TRANS)) {
            continue;
        }
        model = &MODEL_LIST(data)[TRACK_PART(ChocoboTrackProp, props)[i].model];
        // Not used, like in the original: the builds without optimization compute it and store it in a local variable.
        parts = (FieldModelPart*)(MODEL_DATA(model) + model->partsOffset);
        *(u8*)getScratchAddr(0x80) = 0xFF;
        KawaiSetModelTransparency(model, (u8*)getScratchAddr(0x80));
    }
}
