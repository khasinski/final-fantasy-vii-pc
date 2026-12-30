#ifndef WORLD_MODEL_H
#define WORLD_MODEL_H

#include "world_private.h"

typedef struct {
    /* 0x00 */ u32 count;    // of the offsets
    /* 0x04 */ u32 models;   // offsets from here
    /* 0x08 */ u32 textures; // a size, then the images
    /* 0x0C */ FieldModelFile header;
} WorldModelPack;

s32 g_WorldBuggyPitch;
s32 g_WorldBuggyRoll;
s32 g_WorldCharacterLoading; // or of the members
s32 g_WorldHeightStep;

WorldModelPack* g_WorldMemberModels;
u8* g_WorldMemberPackets;
s8 g_WorldModelIndexes[NUM_WORLD_MODELS];
s8 g_WorldModelsUnpacked[NUM_WORLD_MODELS];
extern s8 g_WorldModelNumbers[][NUM_MAP_MODELS]; // for each set
s32 g_WorldModelSet;
s32 g_WorldModelsReady;
s32 g_WorldMembersReady;
s32 g_WorldModelsUnused; // only cleared
s32 g_WorldMapDelay;     // until the blocks of the map take the memory again
s32 g_WorldCharacterReady;
s32 g_WorldCharacterModel;
extern KawaiClippedVertex* g_KawaiClippedVertices;
KawaiClippedVertex g_WorldClippedVertices[128];

extern SVECTOR g_WorldModelColors[];

s16 g_WorldPlayerTilt;
s16 g_WorldPlayerTurn;
s16 g_WorldPlayerRoll;
s32 g_WorldBuggyAnimation;

// WORLD calls these parts of the field renderer directly. FIELD keeps the last two private.
s32 KawaiLightingApplyToModel(FieldModel* model, u8* params);
#ifndef KAWAI_PART
s32 KawaiClipByPlane(FieldModel* model, u8* params);
s32 KawaiSetCustomLightToModelPkts(FieldModel* model, u8* params);
#endif

// world_load.c
void WorldInitModelVariablesAndArray(void);
void WorldUpdateLoading(void);
FieldModel* WorldGetModelDataByModelId(s16 model);
void WorldModelsLoad(s16 set);

// world_model.c
void WorldCreateShadowPacket(POLY_FT4* shadow, RECT* rect);
void WorldDrawGroundQuad(s16 halfX, s16 halfZ, s16 y, s16 angle, POLY_FT4* prim, s32 offsetY);
void WorldActorDrawShadow(WorldActor* actor);
void WorldShowAllModelParts(FieldModel* model);
void WorldUpdateModelByAnimationFrame(FieldModel* model, WorldActor* actor, s16 animation, s16 frame,
                                      SVECTOR* rotation);
void WorldApplyModelLightingById(s16 id, s16 color);

// world_model_custom_light.c
s32 WorldGetModelTotalRenderPacketSize(FieldModel* model);

// world_model_light.c
void WorldUpdatePartTransparency(FieldModelPart* part, s32 on);

// world_model_packets.c
void WorldLoadTexturesToVram(WorldTextures* file);

// world_actor_draw.c
void WorldMoveActiveEntity(s32 dx, s32 dz);
void WorldPlayerSetTilt(s16 tilt, s16 turn, s16 roll);
s32 WorldGetHorizonCurveDrop(s32 x, s32 z);
void WorldGetBuggyTilt(SVECTOR* rotation);
void WorldPrepareEntities(void);
void WorldDrawActors(void);

#endif
