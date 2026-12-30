//! PSYQ=3.3 CC1=2.6.3
// Loads the models: one of the leader and a set for each state of the map. Nothing loads those of the other members.
#include "world_actor.h"
#include "world_light.h"
#include "world_model.h"
#include "world_movement.h"
#include "world_render.h"
#include "world_savemap.h"
#include "world_script.h"
#include "../kawai_model.h"

#define NOT_LOADED -1
#define MEMBERS_FILE 3  // follows those of the leaders
#define FIRST_MEMBER 13 // in g_WorldModelIndexes, the first model in the file of the members
#define MODEL_TRANSPARENT 24
#define CLEAR_LIGHT()                                                                                                  \
    KAWAI_WRITE_S16(packet, 0, 0);                                                                                     \
    KAWAI_WRITE_S16(packet, 2, 0);                                                                                     \
    KAWAI_WRITE_S16(packet, 4, 0);                                                                                     \
    packet[6] = KAWAI_COLOR_ALL

#define CHARACTER_FILE ((WorldModelPack*)WORLD_CHARACTER_FILE)
#define MODEL_FILE ((FieldModelFile*)WORLD_MODELS)

void WorldPackModelLoadFileCallback(void);
void WorldPcCharModelLoadFileCallback(void);

void WorldInitModelVariablesAndArray(void) {
    s32 i;

    for (i = 0; i < NUM_WORLD_MODELS; i++) {
        g_WorldModelIndexes[i] = NOT_LOADED;
        g_WorldModelsUnpacked[i] = 0;
    }
    g_WorldMemberModels = NULL;
    g_WorldMemberPackets = NULL;
    g_WorldMembersReady = 0;
    g_WorldModelsReady = 0;
    g_WorldCharacterReady = 0;
    g_WorldModelsUnused = 0;
    g_WorldMapDelay = 0;
    g_WorldCharacterModel = 0;
    g_WorldCharacterLoading = 0;
    g_WorldModelSet = 0;
    g_WorldHighwindRefitted = 0;
    g_KawaiClippedVertices = g_WorldClippedVertices;
}

void WorldCalculateBonesAndLighting(FieldModel* model) {
    MATRIX m;
    u8* packet;
    u8* buffer;

    packet = PACKET;
    m.m[0][0] = m.m[1][1] = m.m[2][2] = 0x1000;
    m.t[0] = m.t[1] = m.t[2] = 0;
    m.m[0][1] = m.m[0][2] = m.m[1][0] = m.m[1][2] = m.m[2][0] = m.m[2][1] = 0;
    PACKET_BONES = KAWAI_MOVE_BONES;
    KawaiBuildBoneMatrices(model, &m, 0, 0);
    // The background, the colours of three lights, then their directions
    packet[0] = 64;
    packet[1] = 64;
    packet[2] = 64;
    packet[3] = 110;
    packet[4] = 110;
    packet[5] = 110;
    packet[6] = 170;
    packet[7] = 170;
    packet[8] = 170;
    packet[9] = 60;
    packet[10] = 60;
    packet[11] = 60;
    KAWAI_WRITE_S16(packet, 12, -659);
    KAWAI_WRITE_S16(packet, 14, 411);
    KAWAI_WRITE_S16(packet, 16, 4034);
    KAWAI_WRITE_S16(packet, 18, 1536);
    KAWAI_WRITE_S16(packet, 20, -3349);
    KAWAI_WRITE_S16(packet, 22, -1839);
    KAWAI_WRITE_S16(packet, 24, -2920);
    KAWAI_WRITE_S16(packet, 26, -1474);
    KAWAI_WRITE_S16(packet, 28, -2484);
    packet[KAWAI_LIGHT_FORCE] = 0;
    KawaiLightingApplyToModel(model, packet);
    CLEAR_LIGHT();
    KawaiAddColorToModel(model, packet);
    buffer = g_KawaiBufferIndex;
    CLEAR_LIGHT();
    *buffer ^= 1;
    KawaiAddColorToModel(model, packet);
    *buffer ^= 1;
    WorldSetGteColourSettings();
}

void WorldLoadPcCharModelFile(s16 model) {
    if (!g_WorldCharacterLoading && WorldAddMutexPriority(LOADS_MODEL)) {
        g_WorldCharacterReady = 0;
        SysCdromStartLoadLzs(g_WorldCharacterFiles[model * 2 + FILE_SECTOR],
                             g_WorldCharacterFiles[model * 2 + FILE_SIZE], WORLD_CHARACTER_FILE,
                             WorldPcCharModelLoadFileCallback);
        SystemCdromReadChain();
        g_WorldCharacterLoading = 1;
    }
    g_WorldCharacterModel = model;
}

void WorldLoadPcCharModelIntoMemory(void) {
    FieldModel* model;

    WorldLoadTexturesToVram((WorldTextures*)SECTION(&CHARACTER_FILE->models, CHARACTER_FILE->textures));
    model = MODEL_LIST(&CHARACTER_FILE->header);
    KawaiInitModel(model, WORLD_CHARACTER_PACKETS, 0);
    WorldCalculateBonesAndLighting(model);
    g_WorldCharacterReady = 1;
    g_WorldModelIndexes[MODEL_CLOUD] = g_WorldModelIndexes[MODEL_TIFA] = g_WorldModelIndexes[MODEL_CID] = NOT_LOADED;
    g_WorldModelIndexes[g_WorldCharacterModel] = 0;
}

void WorldPcCharModelLoadFileCallback(void) {
    if (g_WorldCharacterLoading) {
        g_WorldCharacterLoading = 0;
        WorldRemoveMutexPriority(LOADS_MODEL);
        WorldLoadPcCharModelIntoMemory();
    }
}

void WorldLoadModelPacketsForSet(s16 set) {
    u8* packets;
    s32 i;
    s32 j;
    s8 index;
    FieldModel* model;
    FieldModelPart* parts;

    packets = (u8*)WORLD_MODEL_PACKETS;
    for (i = 0; i < MODEL_FILE->count; i++) {
        packets = KawaiInitModel(&MODEL_LIST(MODEL_FILE)[i], packets, i);
    }
    for (i = MODEL_HIGHWIND; i < NUM_MAP_MODELS; i++) {
        index = g_WorldModelNumbers[g_WorldModelSet][i];
        g_WorldModelIndexes[i] = index;
        if (index >= 0 && i == MODEL_TRANSPARENT) {
            model = &MODEL_LIST(MODEL_FILE)[g_WorldModelIndexes[MODEL_TRANSPARENT] - 1];
            parts = (FieldModelPart*)(model->partsOffset + MODEL_DATA(model));
            for (j = 0; j < model->partCount; j++) {
                WorldUpdatePartTransparency(&parts[j], 1);
            }
        }
    }
    g_WorldModelsReady = 1;
}

// Never called
void WorldMembersLoad(void) {
    if (g_WorldCharacterLoading) {
        return;
    }
    WorldAbortMapLoading();
    g_WorldMemberModels = (WorldModelPack*)WorldReserveMapBuffer(2);
    if (WorldAddMutexPriority(LOADS_MODEL)) {
        g_WorldCharacterLoading = 1;
        g_WorldMembersReady = 0;
        SysCdromStartLoadLzs(g_WorldCharacterFiles[MEMBERS_FILE * 2 + FILE_SECTOR],
                             g_WorldCharacterFiles[MEMBERS_FILE * 2 + FILE_SIZE], (u32*)g_WorldMemberModels,
                             WorldPackModelLoadFileCallback);
        SystemCdromReadChain();
    }
}

void WorldLoadPackModelsIntoMemory(void) {
    WorldModelPack* pack = g_WorldMemberModels;
    s32 i;
    s32 offset;

    g_WorldMembersReady = 1;
    offset = ((pack->textures >> 2) << 2) + 4;
    g_WorldMemberPackets = WORLD_MEMBER_PACKETS;
    for (i = MODEL_MEMBERS; i < NUM_WORLD_MODELS; i++) {
        g_WorldModelIndexes[i] = i - MODEL_MEMBERS + FIRST_MEMBER;
        if (g_WorldModelIndexes[i] >= 0 && i >= MODEL_FIRST_CHOCOBO && i < NUM_WORLD_MODELS) {
            WorldApplyModelLightingById(i, 0);
        }
    }
}

void WorldPackModelLoadFileCallback(void) {
    if (g_WorldCharacterLoading) {
        g_WorldCharacterLoading = 0;
        WorldRemoveMutexPriority(LOADS_MODEL);
        WorldLoadPackModelsIntoMemory();
    }
}

void WorldMembersRemove(void) {
    s32 i;

    if (g_WorldMembersReady) {
        g_WorldMembersReady = 0;
        g_WorldMapDelay = 3;
        for (i = 0; i < NUM_WORLD_MODELS; i++) {
            g_WorldModelsUnpacked[i] = 0;
        }
        for (i = MODEL_MEMBERS; i < NUM_WORLD_MODELS; i++) {
            g_WorldModelIndexes[i] = NOT_LOADED;
        }
    }
}

void WorldUpdateLoading(void) {
    if (g_WorldCharacterLoading) {
        SystemCdromReadChain();
    }
    if (g_WorldMembersReady && WorldHasMembers() == 0) {
        WorldMembersRemove();
    }
    if (g_WorldMapDelay && --g_WorldMapDelay == 0) {
        WorldResumeMapLoading();
    }
}

FieldModel* WorldGetModelDataByModelId(s16 id) {
    FieldModel* model;
    s32 index;

    if (id < 0 || id >= NUM_WORLD_MODELS) {
        id = 0;
    }
    if (g_WorldModelIndexes[id] < 0) {
        if (id < MODEL_HIGHWIND) {
            WorldLoadPcCharModelFile(id);
        } else if (id < NUM_MAP_MODELS) {
            return NULL;
        }
    }
    if (id < MODEL_HIGHWIND) {
        return g_WorldCharacterReady ? MODEL_LIST(&CHARACTER_FILE->header) : NULL;
    }
    if (id < NUM_MAP_MODELS) {
        return g_WorldModelsReady ? &MODEL_LIST(MODEL_FILE)[g_WorldModelIndexes[id] - 1] : NULL;
    }
    if (g_WorldMembersReady) {
        index = g_WorldModelIndexes[id] - FIRST_MEMBER;
        if (!g_WorldModelsUnpacked[id]) {
            model = &MODEL_LIST(&g_WorldMemberModels->header)[index];
            if (WorldGetModelTotalRenderPacketSize(model) + g_WorldMemberPackets > WORLD_PACKETS_END) {
                WorldDebugError(8);
            }
            g_WorldMemberPackets = KawaiInitModel(model, g_WorldMemberPackets, index);
            if (id < MODEL_FIRST_CHOCOBO) {
                WorldCalculateBonesAndLighting(model);
            }
            g_WorldModelsUnpacked[id] = 1;
        }
        return &MODEL_LIST(&g_WorldMemberModels->header)[index];
    }
    return NULL;
}

void WorldModelsLoad(s16 set) {
    g_WorldModelSet = set;
    WorldLoadModelPacketsForSet(set);
}
