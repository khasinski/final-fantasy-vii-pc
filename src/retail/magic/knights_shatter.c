//! PSYQ=3.3 CC1=2.6.3
#include "knights.h"
#include "knights_shatter.h"
#include "model_prims.h"

// All faces of the model. Original bug: only its 244 triangles become shards, the 29 quads are never drawn.
#define SHARD_COUNT 273
#define SHARD_ROWS 25

// One face of the dome that breaks.
typedef struct {
    s16 row;  // counted from the bottom, the rows start one after the other
    s16 size; // along z while it tilts, along x when it flies
    s16 shrink;
    s16 pad06;
    SVECTOR pos;
    SVECTOR vel;
    SVECTOR rot;
    SVECTOR spin;
} KnightPiece;

typedef struct {
    KnightPiece shards[SHARD_COUNT];
    MATRIX mats[SHARD_COUNT];
    u32 colors[SHARD_COUNT];
    OT_TYPE ot[2][0x1000];
} KnightShardBuffer;

extern EffectSlot g_BattleEffectSlots[];
KnightShardBuffer g_MagicShardBuffer;
KnightPiece* g_MagicShards;
OT_TYPE (*g_MagicShardOt)[0x1000];

void MagicInitShards(void) {
    VECTOR edgeA;
    VECTOR edgeB;
    VECTOR normal;
    u8* data;
    ModelFacePtr face;
    KnightPiece* shard;
    SVECTOR* a;
    SVECTOR* b;
    SVECTOR* c;
    s32 count;
    s32 i;
    s32 speed;

    g_MagicShards = g_MagicShardBuffer.shards;
    g_MagicShardMats = g_MagicShardBuffer.mats;
    g_MagicShardColors = g_MagicShardBuffer.colors;
    g_MagicShardOt = g_MagicShardBuffer.ot;
    data = MODEL_POOL(g_MagicShatterDomeModel);
    face.list = (s16*)(data + g_MagicShatterDomeModel[0]);
    count = *face.list;
    face.list += 2;
    shard = g_MagicShards;
    for (i = 0; i < count; i++) {
        a = MODEL_VERTEX(data, face.ft3->v0);
        b = MODEL_VERTEX(data, face.ft3->v1);
        c = MODEL_VERTEX(data, face.ft3->v2);
        shard->pos.vx = (a->vx + b->vx + c->vx) / 3;
        shard->pos.vy = (a->vy + b->vy + c->vy) / 3;
        shard->pos.vz = (a->vz + b->vz + c->vz) / 3;
        edgeA.vx = a->vx - b->vx;
        edgeA.vy = a->vy - b->vy;
        edgeA.vz = a->vz - b->vz;
        edgeB.vx = b->vx - c->vx;
        edgeB.vy = b->vy - c->vy;
        edgeB.vz = b->vz - c->vz;
        OuterProduct0(&edgeA, &edgeB, &normal);
        while (TOO_LONG_TO_NORMALIZE(normal.vx) || TOO_LONG_TO_NORMALIZE(normal.vy) ||
               TOO_LONG_TO_NORMALIZE(normal.vz)) {
            normal.vx >>= 1;
            normal.vy >>= 1;
            normal.vz >>= 1;
        }
        VectorNormal(&normal, &normal);
        speed = rand() % 500 + 1000;
        shard->vel.vx = (speed * normal.vx) >> 12;
        shard->vel.vy = (speed * normal.vy) >> 12;
        shard->vel.vz = (speed * normal.vz) >> 12;
        shard->row = SHARD_ROWS - (shard->pos.vy + 12300) / 984;
        shard->rot.vx = 0;
        shard->rot.vy = 0;
        shard->rot.vz = 0;
        shard->spin.vx = rand() % 16 - 8;
        shard->spin.vy = rand() % 16 - 8;
        shard->spin.vz = rand() % 16 - 8;
        shard->size = 0x1000;
        shard->shrink = rand() % 20 + 4;
        shard++;
        face.ft3++;
        g_MagicShardColors[i] = F3_CODE_TRANS | 0xFFFFFF;
    }
}

// The rows of the dome tilt one after the other, the lowest first.
void MagicShakeShards(MATRIX* view, s32 frame) {
    KnightPiece* shard = g_MagicShards;
    MATRIX* mat = g_MagicShardMats;
    s32 i;

    for (i = 0; i < SHARD_COUNT; shard++, mat++, i++) {
        if (!g_BattlePaused) {
            if (shard->row >= frame && shard->row < frame + 5) {
                shard->rot.vx += shard->spin.vx;
                shard->rot.vy += shard->spin.vy;
                shard->rot.vz += shard->spin.vz;
                shard->size -= shard->shrink;
            }
        }
        RotMatrix(&shard->rot, &g_MagicShardWaveWork->matrix);
        g_MagicShardWaveWork->matrix.t[0] = shard->pos.vx;
        g_MagicShardWaveWork->matrix.t[1] = shard->pos.vy;
        g_MagicShardWaveWork->matrix.t[2] = shard->pos.vz;
        g_MagicShardWaveWork->scale.vx = g_MagicShardWaveWork->scale.vy = 0x1000;
        g_MagicShardWaveWork->scale.vz = shard->size;
        ScaleMatrix(&g_MagicShardWaveWork->matrix, &g_MagicShardWaveWork->scale);
        CompMatrix(view, &g_MagicShardWaveWork->matrix, mat);
    }
}

// The pieces fly outwards, the highest row first, get slower, rise and fade in 30 frames.
void MagicFlyShards(MATRIX* view, s32 frame, s32 scale) {
    KnightPiece* shard = g_MagicShards;
    MATRIX* mat = g_MagicShardMats;
    s32 i;
    s32 age;
    u32 color;
    u32 code;

    for (i = 0; i < SHARD_COUNT; shard++, mat++, i++) {
        if (!g_BattlePaused) {
            if (SHARD_ROWS - shard->row < frame) {
                shard->pos.vx += shard->vel.vx;
                shard->pos.vy += shard->vel.vy;
                shard->pos.vz += shard->vel.vz;
                shard->vel.vx = (shard->vel.vx * 15) >> 4;
                shard->vel.vy = ((shard->vel.vy * 15) >> 4) - 10;
                shard->vel.vz = (shard->vel.vz * 15) >> 4;
                shard->rot.vx += shard->spin.vx;
                shard->rot.vy += shard->spin.vy;
                shard->rot.vz += shard->spin.vz;
                age = frame - (SHARD_ROWS - shard->row);
                if (age < 30) {
                    color = 0xFF - (age << 8) / 30;
                    code = (color << 8) | F3_CODE_TRANS;
                    color = color | code | (color << 16);
                } else {
                    color = F3_CODE_TRANS;
                }
                g_MagicShardColors[i] = color;
            }
        }
        RotMatrix(&shard->rot, &g_MagicShardFlyWork->matrix);
        g_MagicShardFlyWork->matrix.t[0] = shard->pos.vx;
        g_MagicShardFlyWork->matrix.t[1] = shard->pos.vy;
        g_MagicShardFlyWork->matrix.t[2] = shard->pos.vz;
        g_MagicShardFlyWork->scale.vx = (shard->size * scale) >> 12;
        g_MagicShardFlyWork->scale.vy = scale;
        g_MagicShardFlyWork->scale.vz = scale;
        ScaleMatrix(&g_MagicShardFlyWork->matrix, &g_MagicShardFlyWork->scale);
        CompMatrix(view, &g_MagicShardFlyWork->matrix, mat);
    }
}

// The dark space of the knights breaks and the stage behind it can be seen again. The units that fell are drawn in
// front of the shards, in the ordering tables of this effect.
void MagicDrawShatter(void) {
    EffectSlot* effect = CURRENT_EFFECT;
    s32 i;
    s32 frame;
    s32 t;

    if (effect->frame == 0) {
        MagicInitShards();
    }
    ClearOTagR(g_MagicShardOt[g_MagicShardPage], 0x1000);
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        if ((g_MagicFallingUnits >> i) & 1) {
            if ((g_BattleModels[i].specialFlags & BATTLE_MODEL_LOADED) &&
                !(g_MagicSavedFlags[i] & (BATTLE_MODEL_INACTIVE | BATTLE_MODEL_HIDDEN | BATTLE_MODEL_REMOVED))) {
                g_BattlePrim = MagicAddUnitPrims(i, g_MagicShardOt[g_MagicShardPage], 12, g_BattlePrim);
            }
        }
    }
    g_MagicShatterWork->rotation.vx = 0;
    g_MagicShatterWork->rotation.vy = 0x400;
    g_MagicShatterWork->rotation.vz = 0;
    RotMatrixYXZ(&g_MagicShatterWork->rotation, &g_MagicShatterWork->matrix);
    g_MagicShatterWork->matrix.t[0] = g_MagicShatterWork->matrix.t[2] = 0;
    g_MagicShatterWork->matrix.t[1] = -2000;
    CompMatrix(&g_MagicView, &g_MagicShatterWork->matrix, &g_MagicShatterWork->matrix);
    frame = effect->frame;
    if (frame < SHARD_SHAKE_FRAMES) {
        MagicShakeShards(&g_MagicShatterWork->matrix, frame);
        PRIM_WORD(g_MagicShardTiles[g_MagicShardPage].r0) = (PRIM_TILE | PRIM_TRANS) << 24 | 0x808080;
    } else if ((frame -= SHARD_SHAKE_FRAMES) < SHARD_FLIGHT_FRAMES) {
        if (frame == 0) {
            for (i = 0; i < SHARD_COUNT; i++) {
                g_MagicShards[i].spin.vx = rand() % 512 - 256;
                g_MagicShards[i].spin.vy = rand() % 512 - 256;
                g_MagicShards[i].spin.vz = rand() % 512 - 256;
            }
        }
        t = (frame << 12) / SHARD_FLIGHT_FRAMES;
        MagicFlyShards(&g_MagicShatterWork->matrix, frame, 0x1000);
        g_MagicShardTiles[g_MagicShardPage].r0 = g_MagicShardTiles[g_MagicShardPage].g0 =
            g_MagicShardTiles[g_MagicShardPage].b0 = ((FP12_ONE - t) * 0x80) >> 12;
        if (frame == SHARD_FLIGHT_FRAMES - 1) {
            effect->startFrame = EFFECT_DONE;
        }
    }
    BattleAddDrawModePrim(&g_MagicShardOt[g_MagicShardPage][0xFFE], BLEND_ADD);
    g_BattlePrim = MagicAddShards(&g_MagicShardRender, &g_MagicShardOt[g_MagicShardPage][0xFFE], 0, g_BattlePrim,
                                  g_MagicShardMats, g_MagicShardColors);
    BattleAddDrawModePrim(&g_MagicShardOt[g_MagicShardPage][0xFFE], BLEND_SUBTRACT);
    AddPrim(&g_MagicShardOt[g_MagicShardPage][0xFFE], &g_MagicShardTiles[g_MagicShardPage]);
    AddPrims(&g_CurrentDb->ot[1], &g_MagicShardOt[g_MagicShardPage][0xFFF], g_MagicShardOt[g_MagicShardPage]);
    g_MagicShardPage ^= 1;
    if (!g_BattlePaused) {
        effect->frame++;
    }
}
