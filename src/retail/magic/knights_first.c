//! PSYQ=3.3 CC1=2.6.3
#include "knights_attack.h"

extern KnightTrailDesc g_MagicFirstTrail;
extern KnightOrbitWork* g_MagicOrbitWork;
s32 g_MagicOrbitRadius;
s32 g_MagicOrbitAngle;

// The first knight comes on a circle, cuts and leaves on an ellipse.
void MagicUpdateFirstKnight(void) {
    KnightEffect* effect = CURRENT_EFFECT;
    KnightModel* knight = effect->knight;
    s32 frame;
    s32 ease;

    if (effect->frame != 0) {
        MagicDrawKnight(knight);
    } else {
        MagicSpawnSwordTrail(knight, 86, &g_MagicFirstTrail);
    }
    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 50) {
        MagicSpawnImpactFromBone(knight);
        BattleEffectRegister(MagicTriggerSlashRingA);
        BattleEffectRegister(MagicStepRamp);
        MagicQueueKnightDamage();
    }
    frame = effect->frame;
    if (frame < 30) {
        if (frame == 0) {
            knight->aim = KNIGHT_AIM_POINT;
            knight->rot.vx = 0;
            knight->rot.vy = -500;
            knight->rot.vz = 10000;
        }
        ease = MagicEaseCamera((frame << 12) / 30, -0x3D0);
        g_MagicOrbitRadius = 3000;
        g_MagicOrbitAngle = LERP(0, 0x800, ease);
        knight->scale = ease;
        knight->fade = 0x1000 - ease;
        g_MagicOrbitWork->scale.vy = 0x1000;
        knight->tilt.vx = knight->tilt.vz = LERP(0x400, 0, ease);
    } else if ((frame -= 30) < 26) {
        if (frame == 0) {
            knight->scale = 0x1000;
            knight->fade = 0;
            knight->tilt.vx = knight->tilt.vz = 0;
        }
        g_MagicOrbitAngle = 0x800;
        g_MagicOrbitRadius = 3000;
        g_MagicOrbitWork->scale.vy = 0x1000;
    } else if ((frame -= 26) < 30) {
        if (frame == 0) {
            knight->aim = KNIGHT_AIM_DIRECTION;
            knight->rot.vx = -knight->pos.vx;
            knight->rot.vy = -500 - knight->pos.vy;
            knight->rot.vz = 10000 - knight->pos.vz;
        }
        ease = MagicEaseCamera((frame << 12) / 30, -0x1E0);
        g_MagicOrbitAngle = LERP(0x800, 0x1000, ease);
        g_MagicOrbitRadius = LERP(3000, 10000, ease);
        knight->scale = LERP(0x1000, 0, ease);
        knight->fade = ease;
        g_MagicOrbitWork->scale.vy = 0x400;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    g_MagicOrbitWork->v.vx = -0x300;
    g_MagicOrbitWork->v.vy = -0x280;
    g_MagicOrbitWork->v.vz = -0x100;
    RotMatrixYXZ(&g_MagicOrbitWork->v, &g_MagicOrbitWork->mat);
    g_MagicOrbitWork->scale.vx = g_MagicOrbitWork->scale.vz = 0x1000;
    ScaleMatrix(&g_MagicOrbitWork->mat, &g_MagicOrbitWork->scale);
    g_MagicOrbitWork->v.vx = (rcos(g_MagicOrbitAngle) * g_MagicOrbitRadius) >> 12;
    g_MagicOrbitWork->v.vy = (rsin(g_MagicOrbitAngle) * g_MagicOrbitRadius) >> 12;
    g_MagicOrbitWork->v.vz = 0;
    ApplyMatrixSV(&g_MagicOrbitWork->mat, &g_MagicOrbitWork->v, &knight->pos);
    applyVector(&knight->pos, 0, -500, 10000, +=);
    MagicStepKnightSkeleton(knight);
    effect->frame++;
}
