//! PSYQ=3.3 CC1=2.6.3
#include "reito.h"

extern s16 g_MagicNextShard;
extern SVECTOR g_MagicIceAngles;
extern VECTOR g_MagicIceScale;
extern ModelRenderDesc g_MagicIce;
extern s32* g_MagicIceModels[9]; // the last one is empty
extern ModelRenderDesc g_MagicWind;

// The ice grows around the target, then falls apart from below.
void MagicDrawIce(void) {
    MATRIX view;
    MATRIX local;
    MagicFreezeEffect* effect = CURRENT_EFFECT;
    MagicShardPtr faces;
    s32 shard;
    s16 i;

    RotMatrixYXZ(&g_MagicIceAngles, &view);
    ScaleMatrix(&view, &g_MagicIceScale);
    view.t[0] = effect->pos.vx;
    view.t[1] = effect->pos.vy;
    view.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &view, &view);
    SetFarColor(0, 0, 0);
    if (effect->frame < FALL_FRAME) {
        SetRotMatrix(&view);
        SetTransMatrix(&view);
        g_MagicIce.model = g_MagicIceModels[effect->frame < 16 ? effect->frame >> 1 : 7];
        g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicIce, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    } else {
        RotMatrixYXZ(&g_MagicIceAngles, &local);
        g_MagicPrimBuffer = MagicAddScatteredPrims(&g_MagicIce, (ScatterBucket*)g_CurrentDb->ot, 12, g_MagicPrimBuffer,
                                                   g_MagicShardOffsets, &view, &local);
    }
    if (!g_BattlePaused) {
        if (effect->frame >= FALL_FRAME) {
            // Original bug: the shards are shared, so with several targets they fall faster
            if (g_MagicNextShard != SHARD_COUNT) {
                for (i = 0; i < 4; i++) {
                    shard = g_MagicShardOrder[g_MagicNextShard];
                    g_MagicNextShard++;
                    g_MagicShardFalls[shard] = 1;
                }
            }
            faces.bytes = (u8*)g_MagicIceVertices;
            faces.count++;
            faces.bytes += g_MagicIceSize;
            for (i = 0; i < SHARD_COUNT; i++) {
                if (g_MagicShardFalls[i] == 1) {
                    g_MagicShardOffsets[i].vy += 20;
                    if (faces.face[i].grey != 0) {
                        faces.face[i].grey -= 0x10;
                    }
                }
            }
        }
        effect->frame++;
        if (effect->frame == 60) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Two layers of wind turning against each other come down on the target.
void MagicDrawWind(void) {
    MATRIX matrix;
    MATRIX view; // unused: the view replaces the matrix in place
    SVECTOR angles;
    VECTOR scale;
    MagicFreezeEffect* effect = CURRENT_EFFECT;
    MagicFreezeEffect* spark;
    s16 i;

    angles.vx = angles.vz = 0;
    angles.vy = effect->frame << 8;
    RotMatrixYXZ(&angles, &matrix);
    scale.vy = 0x3000;
    // Original bug: the 0x2000, added before the shift, makes next to no difference; the same twice below
    scale.vx = scale.vz = (rsin(effect->frame << 7) * 0x4000 + 0x2000) >> 12;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicWind, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    angles.vx = angles.vz = 0;
    angles.vy = -effect->frame << 8;
    RotMatrixYXZ(&angles, &matrix);
    scale.vx = scale.vz = (rsin(effect->frame << 7) * 0x3000 + 0x2000) >> 12;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicWind, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vy += 190;
        for (i = 0; i < 3; i++) {
            spark = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawOrbitSpark)];
            spark->pos.vx = effect->pos.vx;
            spark->pos.vz = effect->pos.vz;
            spark->pos.vy = effect->pos.vy;
            spark->angle = rand() % 0x1000;
            spark->radius = (rsin(effect->frame << 7) * 800 + 400) >> 12;
        }
        effect->frame++;
        if (effect->frame == 15) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
