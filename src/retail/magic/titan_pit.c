//! PSYQ=3.3 CC1=2.6.3
#include "titan.h"
#include "titan_shards.h"

#define GROUND_VERTICES 101

extern SpriteRenderDesc g_MagicPuff;
SVECTOR g_MagicFlatVertices[GROUND_VERTICES];
MATRIX g_MagicGroundMatrix;
extern ModelRenderDesc g_MagicGround;
extern ModelRenderDesc g_MagicPit;

#define RISE_FRAMES 10
#define WHOLE_FRAMES 15 // with RISE_FRAMES
#define FADE_STEP 99

typedef struct {
    VECTOR world;
    s32 flag;
    SVECTOR pos;
} PuffWork;

#define PUFF_WORK ((PuffWork*)PSX_SCRATCHPAD(0x300))

// One puff of dust
void MagicDrawPuff(void) {
    MagicTitanEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, effect->scale, -128);
    g_MagicPuff.frameIndex = effect->frame;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicPuff, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame >= (u8)g_MagicPuffFrames.frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Five puffs around the middle of the pit, 500 to 1999 away from it.
void MagicAddPuffs(void) {
    VECTOR* world = &PUFF_WORK->world;
    s32* flag = &PUFF_WORK->flag;
    SVECTOR* pos = &PUFF_WORK->pos;
    MagicTitanEffect* puff;
    s32 radius;
    s32 angle;
    s32 i;

    SetRotMatrix(&g_MagicView);
    SetTransMatrix(&g_MagicView);
    pos->vy = 0;
    for (i = 0; i < 5; i++) {
        puff = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPuff)];
        radius = rand() % 1500 + 500;
        angle = rand() & 0xFFF;
        pos->vx = radius * rsin(angle) >> 12;
        pos->vz = radius * rcos(angle) >> 12;
        RotTrans(pos, world, flag);
        puff->pos.vx = world->vx;
        puff->pos.vy = world->vy;
        puff->pos.vz = world->vz;
        puff->scale = rand() % 20480 + 12288;
    }
}

// The slot's velocity.vx is the part that the flat shape still has in the ground, velocity.vy its next step. It ends
// below 0: the ground swells to half more than g_MagicStoneVertices. Then a quarter of its stones comes loose in each
// of four frames. They fly up, fall back to the ground, where they go on turning and sliding along z, and fade.
void MagicBreakGround(void) {
    MATRIX* matrix = SCRATCH_MATRIX;
    MagicTitanEffect* effect = CURRENT_EFFECT;
    SVECTOR* vertices;
    s32 frame;
    s32 i;

    if (effect->frame == 0) {
        vertices = MODEL_VERTICES(g_MagicGroundModel);
        for (i = 0; i < GROUND_VERTICES; i++) {
            g_MagicFlatVertices[i] = vertices[i];
        }
        effect->velocity.vx = 0x1000;
        effect->velocity.vy = 0x500;
    }
    CompMatrix(&g_MagicView, &g_MagicGroundMatrix, matrix);
    CompMatrix(&g_BattleWorldView.m, matrix, matrix);
    frame = effect->frame;
    if (frame < WHOLE_FRAMES) {
        SetRotMatrix(matrix);
        SetTransMatrix(matrix);
        g_BattlePrim = BattleModelAddPrims(&g_MagicGround, g_CurrentDb->ot, 12, g_BattlePrim);
    } else if ((frame -= WHOLE_FRAMES) < 60) {
        SetFarColor(0, 0, 0);
        g_BattlePrim = MagicAddLandingShards(&g_MagicGround, g_CurrentDb->ot, 12, g_BattlePrim, matrix, g_MagicStones);
        SetRotMatrix(matrix);
        SetTransMatrix(matrix);
        g_BattlePrim = BattleModelAddPrims(&g_MagicPit, OT_BACK, 0, g_BattlePrim);
        BattleAddDrawModePrim(OT_BACK, BLEND_SUBTRACT);
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    if (!g_BattlePaused) {
        frame = effect->frame;
        if (frame < RISE_FRAMES) {
            effect->velocity.vx -= effect->velocity.vy;
            effect->velocity.vy -= 0x94;
            vertices = MODEL_VERTICES(g_MagicGroundModel);
            for (i = 0; i < GROUND_VERTICES; i++) {
                LoadAverageShort12(&g_MagicFlatVertices[i], &g_MagicStoneVertices[i], effect->velocity.vx,
                                   0x1000 - effect->velocity.vx, &vertices[i]);
            }
        } else if ((frame -= RISE_FRAMES) < WHOLE_FRAMES - RISE_FRAMES) {
            // It stays raised.
        } else {
            frame -= WHOLE_FRAMES - RISE_FRAMES;
            if (frame < 41) {
                MagicAddPuffs();
            }
            if (frame < 4) {
                for (i = frame; i < STONES; i += 4) {
                    g_MagicStones[i].fade = FADE_STEP;
                }
            }
            for (i = 0; i < STONES; i++) {
                if (g_MagicStones[i].fade != 0) {
                    g_MagicStones[i].pos.vx += g_MagicStones[i].velocity.vx;
                    g_MagicStones[i].pos.vy += g_MagicStones[i].velocity.vy;
                    g_MagicStones[i].pos.vz += g_MagicStones[i].velocity.vz;
                    g_MagicStones[i].velocity.vy += 50;
                    g_MagicStones[i].rotation.vx += g_MagicStones[i].spin.vx;
                    g_MagicStones[i].rotation.vy += g_MagicStones[i].spin.vy;
                    g_MagicStones[i].rotation.vz += g_MagicStones[i].spin.vz;
                    if (g_MagicStones[i].fade < SHARD_FADE_END) {
                        g_MagicStones[i].fade += FADE_STEP;
                    }
                }
            }
        }
        effect->frame++;
    }
}
