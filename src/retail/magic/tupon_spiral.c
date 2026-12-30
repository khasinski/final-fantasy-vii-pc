//! PSYQ=3.3 CC1=2.6.3
#include "tupon.h"

extern TuponEffect g_BattleEffectSlots[];

// One spiral band of the column: it turns, sinks and shrinks for 15 frames, and spreads out when the column ends.
void MagicDrawTuponSpiral(void) {
    TuponEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 t = frame + effect->startFrame;
    s32 scale;

    if (t >= COLUMN_FRAMES) {
        t -= COLUMN_FRAMES;
        if (t < COLUMN_FADE_FRAMES) {
            t = (t << 12) / COLUMN_FADE_FRAMES;
            g_MagicSpiralModel.color = t;
            scale = (effect->scale * (((TuponEaseOut(t, 3) * 0x1000) >> 12) + 0x1000)) >> 12;
            g_MagicSpiralWork->scale.vx = g_MagicSpiralWork->scale.vz = scale;
            g_MagicSpiralWork->scale.vy = effect->scale;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    } else {
        t = frame;
        if (t < 5) {
            t = (t << 12) / 5;
            g_MagicSpiralModel.color = 0x1000 - t;
        } else {
            t -= 5;
            if (t < 5) {
                g_MagicSpiralModel.color = 0;
            } else {
                t = frame - 10;
                if (t < 5) {
                    t = (t << 12) / 5;
                    g_MagicSpiralModel.color = t;
                } else {
                    effect->startFrame = EFFECT_DONE;
                    return;
                }
            }
        }
        t = (effect->frame << 12) / 15;
        scale = (effect->scale * (((t * -0x800) >> 12) + 0x1000)) >> 12;
        g_MagicSpiralWork->scale.vx = g_MagicSpiralWork->scale.vy = g_MagicSpiralWork->scale.vz = scale;
    }
    g_MagicSpiralWork->rotation.vx = effect->rotX << 4;
    g_MagicSpiralWork->rotation.vy = effect->rotY << 4;
    g_MagicSpiralWork->rotation.vz = effect->rotZ << 4;
    RotMatrixYXZ(&g_MagicSpiralWork->rotation, &g_MagicSpiralWork->matrix);
    ScaleMatrix(&g_MagicSpiralWork->matrix, &g_MagicSpiralWork->scale);
    g_MagicSpiralWork->matrix.t[0] = effect->pos.vx;
    g_MagicSpiralWork->matrix.t[1] = effect->pos.vy;
    g_MagicSpiralWork->matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_MagicView, &g_MagicSpiralWork->matrix, &g_MagicSpiralWork->matrix);
    SetRotMatrix(&g_MagicSpiralWork->matrix);
    SetTransMatrix(&g_MagicSpiralWork->matrix);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicSpiralModel, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
        effect->pos.vy += effect->velocity.vy;
        effect->rotY += 16;
    }
}

// Spawns spirals at a rate that grows for 60 frames, from one in two frames to one in every frame, and keeps it for 25
// more.
void MagicSpawnTuponSpirals(void) {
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
            rate = ((t * 0x80) >> 12) + 0x80;
            height = t;
            size = ((height * 0xC00) >> 12) + 0x400;
        } else {
            frame -= COLUMN_GROW_FRAMES;
            if (frame < 25) {
                rate = ONE_PIECE;
                height = 0x1000;
                size = 0x1000;
            } else {
                effect->startFrame = EFFECT_DONE;
                return;
            }
        }
        for (ADD_FRACTION(rate, effect->frame); rate >= ONE_PIECE; rate -= ONE_PIECE) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawTuponSpiral)];
            child->startFrame = effect->frame;
            angle = rand() & 0xFFF;
            radius = rand() % 300;
            child->pos.vx = (radius * rsin(angle)) >> 12;
            child->pos.vy = ((rand() % 4000 - 8000) * height) >> 12;
            child->pos.vz = (radius * rcos(angle)) >> 12;
            child->velocity.vy = ((rand() % 20 + 30) * height) >> 12;
            child->rotX = (rand() % 64 - 32) >> 4;
            child->rotY = rand();
            child->rotZ = (rand() % 64 - 32) >> 4;
            child->scale = ((rand() % 512 + 0x700) * size) >> 12;
        }
        effect->frame++;
    }
}
