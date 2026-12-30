//! PSYQ=3.3 CC1=2.6.3

#include "clock.h"
#include "draw_model.h"

#define HAND_DELAY 15

extern s32 g_MagicClockHandModel[];

// The hand shrinks from double size as it sweeps, leaving fading images behind.
void MagicDrawClockHand(void) {
    MagicClockEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    SVECTOR heading;
    SVECTOR offset;
    MATRIX m;
    MATRIX view;
    ModelRenderDesc* desc;
    VECTOR scale;
    s32 angle;
    s32 size;
    s32 i;

    if (effect->frame < HAND_DELAY) {
        if (!g_BattlePaused) {
            effect->frame++;
        }
        return;
    }
    rotation.vx = 0;
    rotation.vy = effect->heading;
    rotation.vz = effect->angle;
    RotMatrix(&rotation, &m);
    heading.vx = 0;
    heading.vy = effect->heading;
    heading.vz = 0;
    RotMatrix(&heading, &view);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = -effect->distance;
    ApplyMatrix(&view, &offset, (VECTOR*)m.t);
    m.t[0] += effect->pos.vx;
    m.t[1] += effect->pos.vy;
    m.t[2] += effect->pos.vz;
    scale.vx = scale.vy = scale.vz = effect->scale;
    ScaleMatrix(&m, &scale);
    CompMatrix(&g_BattleWorldView.m, &m, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    desc = SCRATCH_MODEL;
    SET_MODEL_DESC(desc, g_MagicClockHandModel, MODEL_DEPTH_CUE | MODEL_NO_CULL, 0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(desc, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    desc->flags = MODEL_DEPTH_CUE | MODEL_NO_CULL | MODEL_SEMI_TRANS;
    for (i = 0; i < HAND_IMAGES; i++) {
        angle = g_MagicClockTrailAngles[i] + (effect->frame - HAND_DELAY) * 256;
        if (angle >= 2048 && angle < 4096) {
            rotation.vz = angle;
            RotMatrix(&rotation, &m);
            size = effect->growth + scale.vx;
            if (size > effect->maxScale) {
                size = effect->maxScale;
            }
            scale.vx = scale.vy = scale.vz = size;
            ScaleMatrix(&m, &scale);
            CompMatrix(&g_BattleWorldView.m, &m, &view);
            SetRotMatrix(&view);
            SetTransMatrix(&view);
            SetFarColor(0, 0, 0);
            desc->color = g_MagicClockTrailFades[i];
            g_MagicPrimBuffer = BattleModelAddPrims(desc, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
        }
    }
    if (effect->frame >= CLOCK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->frame < HAND_DELAY + HAND_SWEEP_FRAMES) {
            effect->angle += 256;
            effect->scale -= effect->growth;
        }
        if (effect->frame >= CLOCK_STRIKE_FRAME) {
            effect->angle += 128;
            effect->scale -= effect->shrink;
            effect->distance -= effect->approach;
        }
        effect->frame++;
    }
}
