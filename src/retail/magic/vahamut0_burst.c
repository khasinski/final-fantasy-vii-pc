//! PSYQ=3.3 CC1=2.6.3
#include "vahamut0.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR offset; // from pos, the middle: times 1.2 at first, then less and less
    SVECTOR rot;
    s16 pad1C[2];
} HOST_SLOT Vahamut0Streak;

// A streak that flies into the middle of the burst and gets shorter.
void MagicUpdateStreak(void) {
    Vahamut0Streak* effect = (Vahamut0Streak*)CURRENT_EFFECT;
    s32 t = (effect->frame << 12) / 10;
    s32 way = 0x12FF - MagicEaseCamera(t, 0);

    RotMatrixYXZ(&effect->rot, &g_MagicStreakWork->matrix);
    g_MagicStreakWork->matrix.t[0] = effect->pos.vx + ((effect->offset.vx * way) >> 12);
    g_MagicStreakWork->matrix.t[1] = effect->pos.vy + ((effect->offset.vy * way) >> 12);
    g_MagicStreakWork->matrix.t[2] = effect->pos.vz + ((effect->offset.vz * way) >> 12);
    g_MagicStreakWork->scale.vx = g_MagicStreakWork->scale.vz = 0x400;
    g_MagicStreakWork->scale.vy = ((FP12_ONE - t) * 0x5000) >> 12;
    ScaleMatrix(&g_MagicStreakWork->matrix, &g_MagicStreakWork->scale);
    CompMatrix(&g_MagicView, &g_MagicStreakWork->matrix, &g_MagicStreakWork->matrix);
    SetRotMatrix(&g_MagicStreakWork->matrix);
    SetTransMatrix(&g_MagicStreakWork->matrix);
    g_BattlePrim = BattleModelAddPrims(&g_MagicStreakModel, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame >= 10) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Starts eight streaks per frame, all across the line of sight. The rate is in 1/256 streaks.
void MagicSpawnStreaks(void) {
    Vahamut0Streak* effect = (Vahamut0Streak*)CURRENT_EFFECT;
    Vahamut0Streak* child;
    s32 rate;
    s32 angle;
    s32 distance;

    if (!g_BattlePaused) {
        rate = 8 * ONE_PIECE;
        ADD_FRACTION(rate, effect->frame);
        while (rate >= ONE_PIECE) {
            rate -= ONE_PIECE;
            child = (Vahamut0Streak*)&g_BattleEffectSlots[BattleEffectRegister(MagicUpdateStreak)];
            child->rot.vx = 0;
            child->rot.vy = 0;
            angle = rand() & 0xFFF;
            child->rot.vz = angle;
            distance = rand() % 600 + 1400;
            child->offset.vx = (distance * rsin(angle)) >> 12;
            child->offset.vy = (-distance * rcos(angle)) >> 12;
            child->offset.vz = 0;
            child->pos.vx = 0;
            child->pos.vy = -10000;
            child->pos.vz = -10000;
        }
        effect->frame++;
        if (effect->frame >= 35) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// A ring of light around the middle of the streaks: grows for 45 frames and fades after ten.
void MagicDrawFlareRing(void) {
    Vahamut0Effect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 scale;

    if (frame < 10) {
        g_MagicFlareModel.color = 0;
    } else {
        frame -= 10;
        if (frame < 35) {
            g_MagicFlareModel.color = (frame << 12) / 35;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }

    scale = (MagicEaseCamera((effect->frame << 12) / 45, 0) * 5) >> 3;
    MagicSetSpriteMatrix(&g_MagicFlarePos, scale, 0);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicFlareModel, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}
