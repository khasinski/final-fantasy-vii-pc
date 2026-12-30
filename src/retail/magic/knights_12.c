//! PSYQ=3.3 CC1=2.6.3
#include "knights_attack.h"

extern KnightRingDesc g_MagicRingDesc12A;
extern KnightRingDesc g_MagicRingDesc12B;
extern SVECTOR g_MagicKnight12Orbit;
extern KnightTrailDesc g_MagicTrail12;
extern KnightOrbitWork* g_MagicKnight12Work;

void MagicSpawnSlashRing12(s32 actor) {
    SVECTOR pos;

    MagicGetBoneLocalPos(actor, FIRST_BONE(actor), &pos);
    MagicSpawnSlashRing(&g_MagicRingDesc12A, &pos);
    MagicSpawnSlashRing(&g_MagicRingDesc12B, &pos);
}

s32 MagicUpdateKnight12(void) {
    KnightEffect* effect = CURRENT_EFFECT;
    KnightModel* knight = effect->knight;
    s32 frame;
    s32 t;
    s32 ease;
    s32 angle;
    s32 radius;

    if (effect->frame != 0) {
        MagicDrawKnight(knight);
    } else {
        MagicSpawnSwordTrail(knight, 71, &g_MagicTrail12);
    }
    if (!g_BattlePaused) {
        if (effect->frame == 56) {
            MagicSpawnImpactFromBone(knight);
            MagicAnimationRegister(g_MagicTargets, 0, 0, MagicSpawnSlashRing12);
            BattleEffectRegister(MagicStepRamp);
            MagicQueueKnightDamage();
        }
        frame = effect->frame;
        if (frame < 30) {
            if (frame == 0) {
                knight->aim = KNIGHT_AIM_POINT;
                knight->rot.vx = 0;
                knight->rot.vy = 0;
                knight->rot.vz = 15000;
            }
            t = (frame << 12) / 30;
            ease = MagicEaseCamera(t, -0x2F0);
            angle = LERP(0, 0x800, ease);
            radius = 5000;
            knight->tilt.vx = knight->tilt.vz = LERP(0x400, 0, ease);
            ease = MagicEaseCamera(t, -0x2F0);
            knight->scale = LERP(8, 0x1000, ease);
            knight->fade = 0x1000 - ease;
        } else if ((frame -= 30) < 11) {
            if (frame == 0) {
                knight->aim = KNIGHT_AIM_DIRECTION;
                knight->scale = 0x1000;
                knight->tilt.vx = knight->tilt.vz = 0;
                knight->fade = 0;
                knight->rot.vx = 0 - knight->pos.vx;
                knight->rot.vy = 0 - knight->pos.vy;
                knight->rot.vz = 15000 - knight->pos.vz;
            }
            angle = 0x800;
            radius = 5000;
        } else if ((frame -= 11) < 30) {
            t = (frame << 12) / 30;
            ease = MagicEaseCamera(t, -0x3F0);
            angle = 0x800;
            radius = LERP(5000, -10000, ease);
        } else {
            effect->startFrame = EFFECT_DONE;
            return 0;
        }
        PLACE_ON_ORBIT(knight, &g_MagicKnight12Orbit, g_MagicKnight12Work, angle, radius, 0x800, 15000);
        MagicStepKnightSkeleton(knight);
        effect->frame++;
    }
    return 0;
}
