//! PSYQ=3.3 CC1=2.6.3
#include "model_prims.h"
#include "deadsef.h"

// Every face of the actor becomes a shard. One after the other, in the order of their z, they come loose, drift
// along z while they narrow to a streak and turn white, and then fly off along z.
#define DRIFT_TIME 40 // of one shard, until it is white
#define LEAVE_TIME 20
#define ACTOR_LENGTH 3700 // along z
#define SPLIT_TIME 450    // between the first shard and the last one

typedef struct {
    VECTOR world[4];
    s32 flag;
} MagicSplitWork;

extern MagicSplitWork* g_MagicSplitWork;
extern ModelWork* g_MagicFallWork; // rotation: later the place of a shard relative to the actor
extern MATRIX* g_MagicActorView;
extern ModelRenderDesc g_MagicActorDesc;

#define CORNER(n, axis) g_MagicSplitWork->world[n].axis
#define CENTRE_3(axis) ((CORNER(0, axis) + CORNER(1, axis) + CORNER(2, axis)) / 3)
#define CENTRE_4(axis) ((CORNER(0, axis) + CORNER(1, axis) + CORNER(2, axis) + CORNER(3, axis)) / 4)

// Splits one of the four face lists of a model.
#define SPLIT_FACES(kind, numCorners, CENTRE)                                                                          \
    count = *face.list;                                                                                                \
    face.list += 2;                                                                                                    \
    for (i = 0; i < count; i++) {                                                                                      \
        vertices = &face.kind->v0;                                                                                     \
        for (j = 0; j < numCorners; j++) {                                                                             \
            RotTrans(MODEL_VERTEX(pool, vertices[j]), &g_MagicSplitWork->world[j], &g_MagicSplitWork->flag);           \
        }                                                                                                              \
        g_MagicShardPos[index].vx = CENTRE(vx);                                                                        \
        g_MagicShardPos[index].vy = CENTRE(vy);                                                                        \
        g_MagicShardPos[index].vz = CENTRE(vz);                                                                        \
        for (j = 0; j < numCorners; j++) {                                                                             \
            g_MagicShards[index].corners[j].vx = CORNER(j, vx) - g_MagicShardPos[index].vx;                            \
            g_MagicShards[index].corners[j].vy = CORNER(j, vy) - g_MagicShardPos[index].vy;                            \
            g_MagicShards[index].corners[j].vz = CORNER(j, vz) - g_MagicShardPos[index].vz;                            \
        }                                                                                                              \
        face.kind++;                                                                                                   \
        index++;                                                                                                       \
    }

// Finds the centre of every face, and the corners as seen from there. Returns the next free shard.
s32 MagicSplitModel(s32* model, s32 index) {
    ModelFacePtr face;
    s16* vertices;
    u8* pool;
    s32 count;
    s32 i;
    s32 j;

    pool = MODEL_POOL(model);
    face.list = (s16*)(pool + *model);
    SPLIT_FACES(ft3, 3, CENTRE_3)
    SPLIT_FACES(ft4, 4, CENTRE_4)
    SPLIT_FACES(g3, 3, CENTRE_3)
    SPLIT_FACES(g4, 4, CENTRE_4)
    return index;
}

void MagicSplitActor(void) {
    MATRIX matrix;
    BattleModel* actor = &g_BattleModels[DEAD_ACTOR];
    s32 index = 0;
    s32 delay;
    s32 i;

    for (i = 0; i < actor->numBones; i++) {
        if (actor->boneModels[i] != NULL) {
            BattleComputeRelativeMatrix(&g_BattleWorldView.m, &actor->bones[i].m, &matrix);
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            index = MagicSplitModel(actor->boneModels[i], index);
        }
    }
    for (i = 0; i < DEAD_SHARDS; i++) {
        delay = rand() % 200 + ACTOR_LENGTH;
        g_MagicShardStart[i].time = (g_MagicShardPos[i].vz + delay) * SPLIT_TIME / ACTOR_LENGTH;
        g_MagicShardStart[i].speed = -(rand() % 5);
        g_MagicShardFade[i] = 0;
    }
}

void MagicMoveShards(s32 now) {
    s32 i;
    s32 j;
    s32 time;

    g_MagicFallWork->rotation.vz = g_MagicFallWork->rotation.vx = g_MagicFallWork->rotation.vy = 0;
    RotMatrixYXZ(&g_MagicFallWork->rotation, &g_MagicFallWork->matrix);
    g_MagicFallWork->scale.vz = g_MagicFallWork->scale.vx = g_MagicFallWork->scale.vy = 0x1000;
    ScaleMatrix(&g_MagicFallWork->matrix, &g_MagicFallWork->scale);
    for (i = 0; i < DEAD_SHARDS; i++) {
        time = now - g_MagicShardStart[i].time;
        if (time >= 0) {
            if (time < DRIFT_TIME) {
                g_MagicShardStart[i].speed = (g_MagicShardStart[i].speed * 15 >> 4) - 5;
                g_MagicShardPos[i].vz += g_MagicShardStart[i].speed;
                g_MagicFallWork->rotation.vx = g_MagicShardPos[i].vx - g_MagicActorPos.vx;
                g_MagicFallWork->rotation.vy = g_MagicShardPos[i].vy - g_MagicActorPos.vy;
                ApplyMatrixSV(&g_MagicFallWork->matrix, &g_MagicFallWork->rotation, &g_MagicFallWork->rotation);
                g_MagicShardPos[i].vx = g_MagicFallWork->rotation.vx + g_MagicActorPos.vx;
                g_MagicShardPos[i].vy = g_MagicFallWork->rotation.vy + g_MagicActorPos.vy;
                for (j = 0; j < 4; j++) {
                    g_MagicShards[i].corners[j].vx = g_MagicShards[i].corners[j].vx * 15 >> 4;
                    g_MagicShards[i].corners[j].vy = g_MagicShards[i].corners[j].vy * 15 >> 4;
                }
                g_MagicShards[i].corners[0].vz += 20;
                g_MagicShards[i].corners[2].vz -= 20;
                g_MagicShardFade[i] = time * 0x1000 / DRIFT_TIME;
            } else if ((time -= DRIFT_TIME) < LEAVE_TIME) {
                g_MagicShardPos[i].vz -= 500;
            } else if (time == LEAVE_TIME) {
                for (j = 0; j < 4; j++) {
                    g_MagicShards[i].corners[j].vx = g_MagicShards[i].corners[j].vy = g_MagicShards[i].corners[j].vz =
                        0;
                }
            }
        }
    }
}

void MagicDrawShards(void) {
    MagicShard* shards;
    SVECTOR* places;
    s16* fades;
    MagicEffectSlot* effect = CURRENT_EFFECT;
    BattleModel* actor;
    s32 i;

    if (!g_BattlePaused) {
        MagicMoveShards(effect->frame);
    }
    shards = g_MagicShards;
    places = g_MagicShardPos;
    fades = g_MagicShardFade;
    CompMatrix(&g_BattleWorldView.m, &g_MagicActorMatrix, g_MagicActorView);
    SetRotMatrix(g_MagicActorView);
    SetTransMatrix(g_MagicActorView);
    SetFarColor(0xFF, 0xFF, 0xFF);
    actor = &g_BattleModels[DEAD_ACTOR];
    for (i = 0; i < actor->numBones; i++) {
        g_MagicActorDesc.model = actor->boneModels[i];
        if (g_MagicActorDesc.model != NULL) {
            g_BattlePrim =
                MagicAddShardPrims(&g_MagicActorDesc, g_CurrentDb->ot, 12, g_BattlePrim, &shards, &places, &fades);
        }
    }
    if (!g_BattlePaused) {
        g_MagicActorMatrix.t[2] -= 30;
        g_MagicLight.vz -= 30;
        effect->frame++;
        if (effect->frame >= SHARDS_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
