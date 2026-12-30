//! PSYQ=3.3 CC1=2.6.3
#include "world_actor.h"
#include "world_camera.h"
#include "world_chunk.h"
#include "world_light.h"
#include "world_model.h"
#include "world_render.h"
#include "world_terrain.h"
#include "../kawai_model.h"
#include <inline_o.h>

void MulRotMatrix0(MATRIX* m0, MATRIX* m1); // in no header of the library

// Water, forests and the marsh: what is below the ground is not drawn
#define TERRAINS_HIDING_FEET 0x060400FA

void WorldCreateShadowPacket(POLY_FT4* shadow, RECT* rect) {
    s32 i;

    if (shadow != NULL && rect != NULL) {
        for (i = 0; i < 2; i++) {
            setPolyFT4(shadow);
            setSemiTrans(shadow, 1);
            shadow->r0 = shadow->g0 = shadow->b0 = 32;
            shadow->clut = getClut(64, 499);
            shadow->tpage = getTPage(0, 2, 576, 256);
            shadow->u0 = shadow->u2 = rect->x;
            shadow->v0 = shadow->v1 = rect->y;
            shadow->u1 = shadow->u3 = rect->x + rect->w;
            shadow->v2 = shadow->v3 = rect->y + rect->h;
            shadow++;
        }
    }
}

void WorldDrawGroundQuad(s16 halfX, s16 halfZ, s16 y, s16 angle, POLY_FT4* prim, s32 offsetY) {
    SVECTOR v[4];
    SVECTOR rotation;
    SVECTOR position;
    MATRIX turned;
    MATRIX m;
    s32 sz0;
    s32 sz1;
    s32 sz2;
    s32 minz;
    s32 minz2;

    position.vx = GROUND_X(prim);
    position.vy = -g_WorldCameraTargetHeight;
    position.vz = GROUND_Z(prim);
    WorldSetTranslationVectorInViewSpace(&position);
    v[1].vx = v[3].vx = halfX;
    v[2].vz = v[3].vz = halfZ;
    v[0].vx = v[2].vx = -halfX;
    v[0].vz = v[1].vz = -halfZ;
    v[0].vy = v[1].vy = v[2].vy = v[3].vy = y;
    rotation.vx = rotation.vz = 0;
    rotation.vy = angle;
    RotMatrix(&rotation, &turned);
    MulRotMatrix0(&turned, &m);
    SetRotMatrix(&m);
    gte_ldv3(&v[0], &v[1], &v[2]);
    gte_rtpt();
    gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
    gte_stsz3(&sz0, &sz1, &sz2);
    minz = sz0;
    if (sz1 < minz) {
        minz = sz1;
    }
    if (sz2 < minz) {
        minz = sz2;
    }
    sz0 = minz;
    gte_ldv0(&v[3]);
    gte_rtps();
    gte_stsxy2(&prim->x3);
    prim->y0 = offsetY + prim->y0;
    prim->y1 = offsetY + prim->y1;
    prim->y2 = offsetY + prim->y2;
    prim->y3 = offsetY + prim->y3;
    gte_stsz(&sz1);
    minz2 = sz0;
    if (sz1 < sz0) {
        minz2 = sz1;
    }
    sz0 = minz2 >> 4;
    if (sz0 >= 0 && sz0 < WORLD_OT_SIZE) {
        addPrim(&g_WorldOt[sz0], prim);
    }
}

// The higher above the ground, the smaller and lighter the shadow
void WorldActorDrawShadow(WorldActor* actor) {
    POLY_FT4* shadow;
    s32 size;
    s16 width;

    size = 32 - ((actor->pos.vy - actor->drawnGround) >> 8);
    if (size < 0) {
        size = 0;
    }
    shadow = &actor->shadow[WorldGetCurrRenderBufferId()];
    shadow->r0 = shadow->g0 = shadow->b0 = size;
    size = 100 - ((actor->pos.vy - actor->drawnGround) >> 6);
    switch (actor->model) {
    case MODEL_WILD_CHOCOBO:
    case MODEL_CHOCOBO:
    case MODEL_FIRST_CHOCOBO:
    case MODEL_SECOND_CHOCOBO:
        size = size * 3u / 2;
        width = size;
        break;
    case MODEL_HIGHWIND:
        width = size * 2;
        size = size * 6;
        break;
    case MODEL_ULTIMATE_WEAPON:
        width = size * 6;
        size = size * 12;
        break;
    default:
        width = size;
        break;
    }
    WorldDrawGroundQuad(width, size, actor->drawnGround,
                        actor->angle + (actor->turn + HALF_TURN) + WorldGetCameraRoll() * 4, shadow, 0);
}

void WorldShowAllModelParts(FieldModel* model) {
    FieldModelPart* part;
    s32 i;

    part = (FieldModelPart*)(model->partsOffset + MODEL_DATA(model));
    if (part == NULL) {
        return;
    }
    for (i = 0; i < model->partCount; i++) {
        part->visible = 1;
        part++;
    }
}

// Ruby Weapon and Emerald Weapon came after the first release
#ifdef RETAIL_JP
#define IS_ALWAYS_CLIPPED(model) 0
#define IS_LATER_SUNKEN(model) 0
#else
#define IS_ALWAYS_CLIPPED(model) ((model) == MODEL_RUBY_WEAPON)
#define IS_LATER_SUNKEN(model) ((model) == MODEL_EMERALD_WEAPON)
#endif

// Copies word by word, unlike the assignment of the structure
#define COPY_MATRIX(to, from)                                                                                          \
    {                                                                                                                  \
        s32* target = (s32*)(to);                                                                                      \
        s32* source = (s32*)(from);                                                                                    \
        target[0] = source[0];                                                                                         \
        target[1] = source[1];                                                                                         \
        target[2] = source[2];                                                                                         \
        target[3] = source[3];                                                                                         \
        target[4] = source[4];                                                                                         \
        target[5] = source[5];                                                                                         \
        target[6] = source[6];                                                                                         \
        target[7] = source[7];                                                                                         \
    }

void WorldUpdateModelByAnimationFrame(FieldModel* model, WorldActor* actor, s16 animation, s16 frame,
                                      SVECTOR* rotation) {
    MATRIX m;
    MATRIX identity;
    u8* packet;
    u8 id;
    s32 terrain;
    s32 light;

    packet = PACKET;
    id = 255;
    if (actor != NULL) {
        id = actor->model;
    }
    WorldSetModelTransformMatrix(model, rotation, &m, id == WorldGetModelIdFromPcEntity());
    terrain = actor != NULL ? TERRAIN(actor->walkmesh) : 0;
    model->kawaiType = KAWAI_NONE;
    if (((TERRAINS_HIDING_FEET >> terrain) & 1 && WorldGetMapId() != WORLD_MAP_UNDERWATER && id != MODEL_HIGHWIND &&
         id != MODEL_NEVER_SINKS) ||
        IS_ALWAYS_CLIPPED(id)) {
        model->kawaiType = KAWAI_CLIP_PLANE;
    }
    if (actor != NULL && actor->kawaiType == KAWAI_CLIP_PLANE && model->kawaiType <= 0) {
        WorldShowAllModelParts(model);
    }
    if (actor != NULL) {
        actor->kawaiType = model->kawaiType;
    }
    if (model->kawaiType > 0) {
        if (model->kawaiType == KAWAI_COLOR_BELOW_LEVEL || model->kawaiType == KAWAI_COLOR_FADE_BELOW_LEVEL ||
            model->kawaiType == KAWAI_SPLASH || model->kawaiType == KAWAI_COLOR_GRADIENT ||
            model->kawaiType == KAWAI_CLIP_PLANE) {
            // These effects need the parts in the space of the model
            identity.m[0][0] = identity.m[1][1] = identity.m[2][2] = 0x1000;
            identity.t[0] = identity.t[1] = identity.t[2] = 0;
            identity.m[0][1] = identity.m[0][2] = identity.m[1][0] = identity.m[1][2] = identity.m[2][0] =
                identity.m[2][1] = 0;
            PACKET_BONES = KAWAI_MOVE_BONES | KAWAI_PLACE_MODEL;
            KawaiBuildBoneMatrices(model, &identity, animation, frame);
            COPY_MATRIX(MODEL_MATRICES(model), &m);
        } else {
            PACKET_BONES = KAWAI_MOVE_BONES | KAWAI_PLACE_MODEL;
            KawaiBuildBoneMatrices(model, &m, animation, frame);
        }
    } else {
        PACKET_BONES = KAWAI_MOVE_BONES | KAWAI_PLACE_MODEL;
        KawaiBuildBoneMatrices(model, &m, animation, frame);
    }
    if (actor != NULL && model->kawaiType == KAWAI_CLIP_PLANE) {
        // KAWAI_START in the first slot: the normal of the plane, which is the ground, and its distance
        packet[0] = 0;
        packet[1] = 0;
        KAWAI_WRITE_S16(packet, 2, 0);
        KAWAI_WRITE_S16(packet, 4, 1);
        KAWAI_WRITE_S16(packet, 6, 0);
        KAWAI_WRITE_S16(packet, 8, -((actor->pos.vy - actor->ground + actor->offsetY) >> 2));
        KawaiClipByPlane(model, packet);
        // KAWAI_RUN
        packet[0] = 1;
        packet[1] = 0;
        packet[2] = 0;
        packet[3] = 0;
        packet[4] = 0;
        packet[5] = 0;
        packet[6] = 0;
        packet[7] = 0;
        packet[8] = 0;
        packet[9] = 0;
        KawaiClipByPlane(model, packet);
    }
    if (id == 17 || id == 18 || id == 26 || id == 27 || id == 28 || IS_LATER_SUNKEN(id)) {
        // Under water: darker far away, lit from above
        light = 255 - ((m.t[2] - 4000) >> 3);
        if (light < 0) {
            light = 0;
        } else if (light > 255) {
            light = 255;
        }
        packet[0] = 32;
        packet[1] = 32;
        packet[2] = 48;
        packet[3] = light;
        packet[4] = light;
        packet[5] = light;
        packet[6] = 0;
        packet[7] = 0;
        packet[8] = 0;
        packet[9] = 0;
        packet[10] = 0;
        packet[11] = 0;
        KAWAI_WRITE_S16(packet, 12, 0);
        KAWAI_WRITE_S16(packet, 14, -4096);
        KAWAI_WRITE_S16(packet, 16, 0);
        KAWAI_WRITE_S16(packet, 18, 0);
        KAWAI_WRITE_S16(packet, 20, 0);
        KAWAI_WRITE_S16(packet, 22, 0);
        KAWAI_WRITE_S16(packet, 24, 0);
        KAWAI_WRITE_S16(packet, 26, 0);
        KAWAI_WRITE_S16(packet, 28, 0);
        KawaiSetCustomLightToModelPkts(model, packet);
        WorldSetGteColourSettings();
    }
    KawaiDrawModel(model);
}

void WorldApplyModelLightingById(s16 id, s16 color) {
    FieldModel* model;
    SVECTOR* rgb;
    u8* packet;
    u8* buffer;
    s32 i;

    model = WorldGetModelDataByModelId(id);
    if (model == NULL) {
        return;
    }
    packet = PACKET;
    model->kawaiType = KAWAI_COLOR;
    for (i = 0, rgb = &g_WorldModelColors[color], buffer = g_KawaiBufferIndex; i < 2; i++) {
        KAWAI_WRITE_S16(packet, 0, rgb->vx);
        KAWAI_WRITE_S16(packet, 2, rgb->vy);
        KAWAI_WRITE_S16(packet, 4, rgb->vz);
        packet[6] = KAWAI_COLOR_ALL;
        KawaiAddColorToModel(model, packet);
        *buffer = *buffer == 0;
    }
}
