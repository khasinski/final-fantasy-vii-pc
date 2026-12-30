//! PSYQ=3.3 CC1=2.6.3
#include "knights_attack.h"

typedef struct {
    SVECTOR pos;
    SVECTOR velocity;
    SVECTOR spread;
    MATRIX mat;
} KnightSparkWork;

extern SVECTOR g_MagicSpinSpherePos[4];
extern KnightSparkWork* g_MagicHandSparkWork;
extern KnightTrailDesc g_MagicTrail3A;
extern KnightTrailDesc g_MagicTrail3B;
extern VectorWork* g_MagicKnight3Work;
s32 g_MagicKnight3Radius;
s32 g_MagicKnight3Angle;

// Sparks fly from the hand of the knight, then spheres and star circles open.
void MagicCastKnight3(void) {
    KnightEffect* effect = CURRENT_EFFECT;
    KnightEffect* child;
    s32 i;

    if (!g_BattlePaused) {
        if (effect->frame >= 0 && effect->frame < 5) {
            BattleComputeRelativeMatrix(&g_MagicView, &g_MagicKnightModels[0].bones[HAND_BONE].m,
                                        &g_MagicHandSparkWork->mat);
            g_MagicHandSparkWork->pos.vx = g_MagicHandSparkWork->pos.vy = 0;
            g_MagicHandSparkWork->pos.vz = g_MagicKnightModels[0].boneLens[HAND_BONE];
            ApplyMatrixSV(&g_MagicHandSparkWork->mat, &g_MagicHandSparkWork->pos, &g_MagicHandSparkWork->pos);
            g_MagicHandSparkWork->pos.vx += g_MagicHandSparkWork->mat.t[0];
            g_MagicHandSparkWork->pos.vy += g_MagicHandSparkWork->mat.t[1];
            g_MagicHandSparkWork->pos.vz += g_MagicHandSparkWork->mat.t[2];
            g_MagicHandSparkWork->velocity.vx = -g_MagicHandSparkWork->pos.vx / 16;
            g_MagicHandSparkWork->velocity.vy = -g_MagicHandSparkWork->pos.vy / 16;
            g_MagicHandSparkWork->velocity.vz = -g_MagicHandSparkWork->pos.vz / 16;
            for (i = 0; i < 5; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSparkle)];
                child->pos = g_MagicHandSparkWork->pos;
                g_MagicHandSparkWork->spread.vx = rand() % 64 - 32;
                g_MagicHandSparkWork->spread.vy = rand() % 64 - 32;
                g_MagicHandSparkWork->spread.vz = rand() % 64 - 32;
                RotMatrixYXZ(&g_MagicHandSparkWork->spread, &g_MagicHandSparkWork->mat);
                ApplyMatrixSV(&g_MagicHandSparkWork->mat, &g_MagicHandSparkWork->velocity, &child->rot);
            }
        }
        if (effect->frame >= 15 && effect->frame < 27) {
            if ((effect->frame - 15) % 3 == 0) {
                i = (effect->frame - 15) / 3;
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSpinSphere)];
                child->pos.vx = g_MagicSpinSpherePos[i].vx;
                child->pos.vy = g_MagicSpinSpherePos[i].vy;
                child->pos.vz = g_MagicSpinSpherePos[i].vz;
                child->rot.vx = rand() & 0xFFF;
                child->rot.vy = rand() & 0xFFF;
                child->rot.vz = rand() & 0xFFF;
            }
        }
        if (effect->frame == 15 || effect->frame == 20 || effect->frame == 25) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawStarCircle)];
            child->rot.vx = 0x200;
            child->rot.vy = 0x400;
            child->rot.vz = rand() % 512 - 256;
        }
        if (effect->frame == 20) {
            MagicQueueKnightDamage();
        }
        if (effect->frame == 25) {
            effect->startFrame = EFFECT_DONE;
        }
        effect->frame++;
    }
}

s32 MagicUpdateKnight3(void) {
    KnightEffect* effect = CURRENT_EFFECT;
    KnightModel* knight = effect->knight;
    s32 frame;
    s32 t;
    s32 ease;

    if (effect->frame != 0) {
        MagicDrawKnight(knight);
    } else {
        MagicSpawnSwordTrail(knight, 68, &g_MagicTrail3A);
        MagicSpawnSwordTrail(knight, 68, &g_MagicTrail3B);
        knight->flags |= KNIGHT_IN_VIEW;
    }
    if (!g_BattlePaused) {
        if (effect->frame == 26) {
            BattleEffectRegister(MagicCastKnight3);
        }
        frame = effect->frame;
        if (frame < 15) {
            if (frame == 0) {
                knight->aim = KNIGHT_AIM_POINT;
                knight->rot.vx = 0;
                knight->rot.vy = -500;
                knight->rot.vz = 15000;
                knight->tilt.vy = -0x300;
            }
            t = MagicEaseCamera((frame << 12) / 15, 0x1FF);
            g_MagicKnight3Radius = LERP(8000, 6000, t);
            g_MagicKnight3Angle = LERP(0x300, 0x380, t);
            knight->scale = t;
            knight->fade = 0x1000 - t;
        } else if ((frame -= 15) < 28) {
            if (frame == 0) {
                knight->scale = 0x1000;
                knight->fade = 0;
            }
            g_MagicKnight3Angle = 0x380;
            g_MagicKnight3Radius = 6000;
        } else if ((frame -= 28) < 25) {
            if (frame == 0) {
                knight->aim = KNIGHT_AIM_DIRECTION;
                knight->rot.vx = 0 - knight->pos.vx;
                knight->rot.vy = -500 - knight->pos.vy;
                knight->rot.vz = 15000 - knight->pos.vz;
            }
            t = (frame << 12) / 25;
            ease = MagicEaseCamera(t, -0x3C0);
            g_MagicKnight3Angle = LERP(0x380, 0x600, ease);
            g_MagicKnight3Radius = LERP(6000, 10000, ease);
            knight->tilt.vy = LERP(-0x400, 0, ease);
            ease = MagicEaseCamera(t, -0x4FF);
            knight->scale = LERP(0x1000, 0, ease);
            knight->fade = ease;
        } else {
            effect->startFrame = EFFECT_DONE;
            return 0;
        }
        g_MagicKnight3Work->vector.vx = -0x380;
        g_MagicKnight3Work->vector.vy = 0x400;
        g_MagicKnight3Work->vector.vz = -0x400;
        RotMatrixYXZ(&g_MagicKnight3Work->vector, &g_MagicKnight3Work->matrix);
        g_MagicKnight3Work->vector.vx = (rcos(g_MagicKnight3Angle) * g_MagicKnight3Radius) >> 12;
        g_MagicKnight3Work->vector.vy = (rsin(g_MagicKnight3Angle) * g_MagicKnight3Radius) >> 12;
        g_MagicKnight3Work->vector.vz = 0;
        ApplyMatrixSV(&g_MagicKnight3Work->matrix, &g_MagicKnight3Work->vector, &g_MagicKnight3Work->vector);
        knight->pos.vx = g_MagicKnight3Work->vector.vx;
        knight->pos.vy = g_MagicKnight3Work->vector.vy - 500;
        knight->pos.vz = g_MagicKnight3Work->vector.vz + 15000;
        MagicStepKnightSkeleton(knight);
        effect->frame++;
    }
    return 0;
}
