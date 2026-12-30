//! PSYQ=3.3 CC1=2.6.3
#include "nadare.h"

#include "shards_sort.c"

// From FALL_FRAME on two more shards start to fall in each frame. They darken while they fall.
void MagicDropShards(void) {
    MagicAvalancheEffect* effect = CURRENT_EFFECT;
    MagicShardPtr faces;
    s32 shard;
    s16 i;

    if (!g_BattlePaused) {
        if (effect->frame == FALL_FRAME) {
            BattlePlaySoundAtActor(0x18A, -1, AKAO_PAN_CENTER);
        }
        if (effect->frame >= FALL_FRAME) {
            if (g_MagicNextShard != SHARD_COUNT) {
                for (i = 0; i < FALLS_PER_FRAME; i++) {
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
                    g_MagicShardOffsets[i].vy += 40;
                    if (faces.face[i].grey != 0) {
                        faces.face[i].grey -= 0x10;
                    }
                }
            }
        }
        effect->frame++;
        if (effect->frame == ICE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawIceMist(void) {
    MagicAvalancheEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x2000, 0);
    g_MagicIceMist.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicIceMist, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vy += 80;
        effect->frame++;
        if (effect->frame >= g_MagicIceMistFrames) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The ice around a target, which falls apart from below. The mist starts higher in each frame, like the shards.
void MagicDrawIce(void) {
    MATRIX view;
    MATRIX spin;
    MagicAvalancheEffect* effect = CURRENT_EFFECT;
    MagicAvalancheEffect* mist;
    s16 frame;
    s16 angle;

    RotMatrixYXZ(&g_MagicIceAngles, &view);
    ScaleMatrix(&view, &g_MagicIceScale);
    view.t[0] = effect->pos.vx;
    view.t[1] = effect->pos.vy;
    view.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &view, &view);
    RotMatrixYXZ(&g_MagicIceAngles, &spin);
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = MagicAddScatteredPrims(&g_MagicIce, (ScatterBucket*)g_CurrentDb->ot, 12, g_MagicPrimBuffer,
                                               g_MagicShardOffsets, &view, &spin);
    if (!g_BattlePaused) {
        if (effect->frame >= FALL_FRAME && effect->frame < FALL_FRAME + SHARD_COUNT / FALLS_PER_FRAME) {
            frame = effect->frame - FALL_FRAME;
            mist = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawIceMist)];
            angle = rand() % 0x1000;
            mist->pos.vx = effect->pos.vx + (rsin(angle) * 700 >> 12);
            mist->pos.vz = effect->pos.vz + (rcos(angle) * 700 >> 12);
            mist->pos.vy = -frame * 90 + rand() % 400 - 200;
        }
        effect->frame++;
        if (effect->frame == ICE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawSnow(void) {
    MagicAvalancheEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x3000, 0);
    g_MagicSnow.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSnow, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vy -= 100;
        effect->pos.vz += g_MagicSide * 900;
        effect->frame++;
        if (effect->frame >= g_MagicSnowFrames) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
