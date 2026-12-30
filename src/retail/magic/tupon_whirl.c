//! PSYQ=3.3 CC1=2.6.3
#include "tupon.h"

extern TuponEffect g_BattleEffectSlots[];

// One flat ring of wind that turns around the column. Its velocity is its rotation.
void MagicDrawTuponWhirl(void) {
    TuponEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 t = frame + effect->startFrame;
    s32 scale;

    if (t >= COLUMN_FRAMES) {
        t -= COLUMN_FRAMES;
        if (t < COLUMN_FADE_FRAMES) {
            t = (t << 12) / COLUMN_FADE_FRAMES;
            g_MagicWhirlModel.color = t;
            scale = (effect->scale * (((TuponEaseOut(t, 3) * 0x1000) >> 12) + 0x1000)) >> 12;
            g_MagicWhirlWork->scale.vx = g_MagicWhirlWork->scale.vz = scale;
            g_MagicWhirlWork->scale.vy = 0x400;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    } else {
        t = frame;
        if (t < 10) {
            t = (t << 12) / 10;
            g_MagicWhirlModel.color = 0x1000 - t;
        } else {
            t -= 10;
            if (t < 10) {
                g_MagicWhirlModel.color = 0;
            } else {
                t -= 10;
                if (t < 10) {
                    t = (t << 12) / 10;
                    g_MagicWhirlModel.color = t;
                } else {
                    effect->startFrame = EFFECT_DONE;
                    return;
                }
            }
        }
        g_MagicWhirlWork->scale.vx = g_MagicWhirlWork->scale.vz = effect->scale;
        g_MagicWhirlWork->scale.vy = 0x400;
    }
    RotMatrixYXZ(&effect->velocity, &g_MagicWhirlWork->matrix);
    g_MagicWhirlWork->matrix.t[0] = effect->pos.vx;
    g_MagicWhirlWork->matrix.t[1] = effect->pos.vy;
    g_MagicWhirlWork->matrix.t[2] = effect->pos.vz;
    ScaleMatrix(&g_MagicWhirlWork->matrix, &g_MagicWhirlWork->scale);
    CompMatrix(&g_MagicView, &g_MagicWhirlWork->matrix, &g_MagicWhirlWork->matrix);
    SetRotMatrix(&g_MagicWhirlWork->matrix);
    SetTransMatrix(&g_MagicWhirlWork->matrix);
    g_BattlePrim = BattleModelAddPrims(&g_MagicWhirlModel, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
        effect->velocity.vy += 0x40;
    }
}

// Spawns rings at a rate that grows for 60 frames, from one in 16 frames to one in 4, and then for 25 more.
void MagicSpawnTuponWhirl(void) {
    TuponEffect* effect = CURRENT_EFFECT;
    TuponEffect* child;
    s32 frame;
    s32 t;
    s32 rate;
    s32 height;
    s32 size;
    s32 angle;
    s32 radius;

    if (!g_BattlePaused) {
        frame = effect->frame;
        if (frame < COLUMN_GROW_FRAMES) {
            t = (frame << 12) / COLUMN_GROW_FRAMES;
            rate = ((t * 0x30) >> 12) + 0x10;
            height = t;
            size = ((t * 0xC00) >> 12) + 0x400;
        } else {
            frame -= COLUMN_GROW_FRAMES;
            if (frame < 25) {
                rate = 0x40;
                height = 0x1000;
                size = 0x1000;
            } else {
                effect->startFrame = EFFECT_DONE;
                return;
            }
        }
        for (ADD_FRACTION(rate, effect->frame); rate >= ONE_PIECE; rate -= ONE_PIECE) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawTuponWhirl)];
            child->startFrame = effect->frame;
            angle = rand() & 0xFFF;
            radius = rand() % 200;
            child->pos.vx = (radius * rsin(angle)) >> 12;
            child->pos.vy = ((rand() % 4000 - 8000) * height) >> 12;
            child->pos.vz = (radius * rcos(angle)) >> 12;
            child->velocity.vx = 0;
            child->velocity.vy = rand() & 0xFFF;
            child->velocity.vz = 0;
            child->scale = ((rand() % 592 + 0x600) * size) >> 12;
        }
        effect->frame++;
    }
}
