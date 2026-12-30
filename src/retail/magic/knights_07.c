//! PSYQ=3.3 CC1=2.6.3
#include "knights_attack.h"

extern ModelRenderDesc g_MagicCastFlash;
extern SVECTOR g_MagicCastFlashPos;
extern ModelRenderDesc g_MagicCastBurst;
extern ScaleWork* g_MagicCastBurstWork;
extern SVECTOR g_MagicKnight7Orbit;
extern KnightTrailDesc g_MagicTrail7A;
extern KnightTrailDesc g_MagicTrail7B;
extern KnightOrbitWork* g_MagicKnight7Work;

void MagicDrawCastFlash(void) {
    KnightEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 ease;
    s16 scale;

    if (frame < 10) {
        ease = MagicEaseCamera((frame << 12) / 10, 0x1FF);
        scale = LERP(0x3000, 0x100, ease);
    } else if ((frame -= 10) < 10) {
        ease = MagicEaseCamera((frame << 12) / 10, 0);
        scale = LERP(0x100, 0, ease);
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    MagicSetSpriteMatrix(&g_MagicCastFlashPos, scale, -1000);
    g_BattlePrim = BattleModelAddPrims(&g_MagicCastFlash, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// Spikes in all directions that grow and fade out.
void MagicDrawCastBurst(void) {
    KnightEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;

    if (frame >= 10) {
        frame -= 10;
        if (frame < 10) {
            if (frame == 0) {
                g_MagicCastBurst.flags |= MODEL_SEMI_TRANS;
            }
            g_MagicCastBurst.color = (frame << 12) / 10;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }
    g_MagicCastBurstWork->scale.vx = g_MagicCastBurstWork->scale.vy = g_MagicCastBurstWork->scale.vz =
        LERP(0, 0x1400, MagicEaseCamera((effect->frame << 12) / 20, 0x2F0));
    RotMatrixYXZ(&effect->rot, &g_MagicCastBurstWork->matrix);
    g_MagicCastBurstWork->matrix.t[0] = g_MagicCastBurstWork->matrix.t[1] = g_MagicCastBurstWork->matrix.t[2] = 0;
    ScaleMatrix(&g_MagicCastBurstWork->matrix, &g_MagicCastBurstWork->scale);
    CompMatrix(&g_MagicView, &g_MagicCastBurstWork->matrix, &g_MagicCastBurstWork->matrix);
    SetRotMatrix(&g_MagicCastBurstWork->matrix);
    SetTransMatrix(&g_MagicCastBurstWork->matrix);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicCastBurst, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        applyVector(&effect->rot, 0, 0, 0, +=); // no spin
        effect->frame++;
    }
}

void MagicCastKnight7(void) {
    KnightEffect* effect = CURRENT_EFFECT;
    KnightEffect* burst;

    if (!g_BattlePaused) {
        if (effect->frame == 0) {
            BattleEffectRegister(MagicDrawCastFlash);
        }
        if (effect->frame == 10) {
            burst = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawCastBurst)];
            burst->rot.vx = burst->rot.vy = burst->rot.vz = 0;
        }
        if (effect->frame == 20) {
            MagicQueueKnightDamage();
        }
        if (effect->frame == 20) {
            effect->startFrame = EFFECT_DONE;
        }
        effect->frame++;
    }
}

s32 MagicUpdateKnight7(void) {
    KnightEffect* effect = CURRENT_EFFECT;
    KnightModel* knight = effect->knight;
    s32 frame;
    s32 t;
    s32 ease;
    s32 radius;
    s32 angle;

    if (effect->frame != 0) {
        MagicDrawKnight(knight);
    } else {
        MagicSpawnSwordTrail(knight, 71, &g_MagicTrail7A);
        MagicSpawnSwordTrail(knight, 71, &g_MagicTrail7B);
    }
    if (!g_BattlePaused) {
        if (effect->frame == 30) {
            BattleEffectRegister(MagicCastKnight7);
        }
        frame = effect->frame;
        if (frame < 15) {
            if (frame == 0) {
                knight->aim = KNIGHT_AIM_POINT;
                knight->rot.vx = 0;
                knight->rot.vy = 0;
                knight->rot.vz = 15000;
            }
            t = (frame << 12) / 15;
            angle = LERP(0, 0x600, MagicEaseCamera(t, -0x1FF));
            radius = 5000;
            knight->tilt.vz = LERP(-0x400, 0, t);
            ease = MagicEaseCamera(t, -0x1FF);
            knight->scale = LERP(8, 0x1000, ease);
            knight->fade = 0x1000 - ease;
        } else if ((frame -= 15) < 31) {
            if (frame == 0) {
                knight->scale = 0x1000;
                knight->fade = 0;
                knight->tilt.vz = 0;
            }
            if (frame >= 16) {
                t = ((frame - 15) << 12) / 16;
                knight->tilt.vy = LERP(0, 0x800, t);
                knight->tilt.vx = LERP(0, 0x300, t);
            }
            angle = 0x600;
            radius = 5000;
        } else if ((frame -= 31) < 25) {
            t = (frame << 12) / 25;
            ease = MagicEaseCamera(t, 0x2FF);
            angle = 0x600;
            radius = LERP(5000, 10000, ease);
            ease = MagicEaseCamera(t, -0x1FF);
            knight->scale = LERP(0x1000, 8, ease);
            knight->fade = ease;
        } else {
            effect->startFrame = EFFECT_DONE;
            return 0;
        }
        PLACE_ON_ORBIT(knight, &g_MagicKnight7Orbit, g_MagicKnight7Work, angle, radius, 0x800, 15000);
        MagicStepKnightSkeleton(knight);
        effect->frame++;
    }
    return 0;
}
