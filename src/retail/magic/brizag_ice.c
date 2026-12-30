//! PSYQ=3.3 CC1=2.6.3
#include "brizag.h"
#include "draw_model.h"

extern MagicIceEffect g_BattleEffectSlots[];

// The ice fades in as a whole; from RISE_FRAME or BURST_FRAME on its pieces are drawn.
#define RISE_FADE_FRAMES 8
#define RISE_FRAME 11
#define BURST_FADE_FRAMES 2
#define BURST_FRAME 2
#define RISE_HIT_FRAME 15
#define RISE_FRAMES 33
#define BURST_HIT_FRAME 8
#define BURST_FRAMES 34
#define BRIGHTEN_FRAME 23 // of the stage

#define PLACE_ICE()                                                                                                    \
    angles.vx = 0;                                                                                                     \
    angles.vy = 0;                                                                                                     \
    angles.vz = 0;                                                                                                     \
    PLACE_MODEL(angles, matrix, scale, effect->pos, effect->scale)

#define DRAW_WHOLE_ICE(level)                                                                                          \
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicIce, MODEL_DEPTH_CUE | MODEL_SEMI_TRANS, level, BLEND_ADD, 0);                \
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer)

// Comes apart from the top down: the pieces rise and fade.
void MagicDrawRisingIce(void) {
    SVECTOR angles;
    MATRIX matrix;
    VECTOR scale;
    MagicIceEffect* effect = CURRENT_EFFECT;
    s16 level;
    s32 i;

    SetFarColor(0, 0, 0);
    if (effect->frame < RISE_FRAME) {
        PLACE_ICE();
        if (effect->frame < RISE_FADE_FRAMES) {
            level = 0x1000 - effect->frame * (0x1000 / RISE_FADE_FRAMES);
            if (level < 0) {
                level = 0;
            }
        } else {
            level = 0;
        }
        DRAW_WHOLE_ICE(level);
    } else {
        ICE_WORK->model = g_MagicIce;
        ICE_WORK->otLen = 12;
        ICE_WORK->age = 3;
        ICE_WORK->ot = g_CurrentDb->ot;
        ICE_WORK->prim = g_MagicPrimBuffer;
        ICE_WORK->view = g_BattleWorldView.m;
        ICE_WORK->scale.vx = ICE_WORK->scale.vy = ICE_WORK->scale.vz = effect->scale;
        ICE_WORK->pos = effect->pos;
        g_MagicPrimBuffer = MagicAddRising(ICE_WORK, effect->frame - 5);
    }
    if (effect->frame < BRIGHTEN_FRAME) {
        level = 0x800;
    } else {
        level = 0x800 - (effect->frame - BRIGHTEN_FRAME) * 204;
        if (level < 0) {
            level = 0;
        }
    }
    if (effect->frame >= RISE_FRAMES) {
        level = 0;
        effect->startFrame = EFFECT_DONE;
    }
    g_BattleStageTint.level = level;
    if (!g_BattlePaused) {
        if (effect->frame == RISE_HIT_FRAME) {
            HIT_TARGETS();
        }
        effect->frame++;
    }
}

// Bursts in all directions.
void MagicDrawBurstingIce(void) {
    SVECTOR angles;
    MATRIX matrix;
    VECTOR scale;
    MagicIceEffect* effect = CURRENT_EFFECT;
    s16 level;
    s32 i;

    SetFarColor(0, 0, 0);
    if (effect->frame < BURST_FRAME) {
        PLACE_ICE();
        if (effect->frame < BURST_FADE_FRAMES) {
            level = 0x1000 - effect->frame * (0x1000 / BURST_FADE_FRAMES);
            if (level < 0) {
                level = 0;
            }
        } else {
            level = 0;
        }
        DRAW_WHOLE_ICE(level);
    } else {
        ICE_WORK->model = g_MagicIce;
        ICE_WORK->otLen = 12;
        ICE_WORK->ot = g_CurrentDb->ot;
        ICE_WORK->prim = g_MagicPrimBuffer;
        ICE_WORK->view = g_BattleWorldView.m;
        ICE_WORK->scale.vx = ICE_WORK->scale.vy = ICE_WORK->scale.vz = effect->scale;
        ICE_WORK->pos = effect->pos;
        g_MagicPrimBuffer = MagicAddBurst(ICE_WORK, effect->frame - BURST_FRAME);
    }
    if (effect->frame < BRIGHTEN_FRAME) {
        level = 0x800;
    } else {
        level = 0x800 - (effect->frame - BRIGHTEN_FRAME) * 204;
        if (level < 0) {
            level = 0;
        }
    }
    if (effect->frame >= BURST_FRAMES) {
        level = 0;
        effect->startFrame = EFFECT_DONE;
    }
    g_BattleStageTint.level = level;
    if (!g_BattlePaused) {
        if (effect->frame == BURST_HIT_FRAME) {
            HIT_TARGETS();
        }
        effect->frame++;
    }
}
