//! PSYQ=3.3 CC1=2.6.3
#include "knights_attack.h"

extern KnightRingDesc g_MagicRingDesc8;
extern KnightTrailDesc g_MagicTrail8A;
extern KnightTrailDesc g_MagicTrail8B;
extern SVECTOR g_MagicKnight8Path; // the angles of the line that he flies along
extern KnightOrbitWork* g_MagicKnight8Work;

void MagicSpawnSlashRing8(s32 actor) { MagicSpawnSlashRing(&g_MagicRingDesc8, &g_MagicTargetPos[actor]); }

void MagicTriggerSlashRing8(void) {
    KnightEffect* effect = CURRENT_EFFECT;

    TRIGGER_SLASH_RINGS(effect, MagicSpawnSlashRing8);
}

s32 MagicUpdateKnight8(void) {
    KnightEffect* effect = CURRENT_EFFECT;
    KnightModel* knight = effect->knight;
    s32 frame;
    s32 t;
    s32 ease;
    s32 dist;

    if (effect->frame != 0) {
        MagicDrawKnight(knight);
    } else {
        knight->flags |= KNIGHT_IN_VIEW;
    }
    if (effect->frame == 5) { // original quirk: not guarded by !g_BattlePaused
        MagicSpawnSwordTrail(knight, 46, &g_MagicTrail8A);
        MagicSpawnSwordTrail(knight, 46, &g_MagicTrail8B);
    }
    if (!g_BattlePaused) {
        if (effect->frame == 26) {
            MagicSpawnImpactFromBone(knight);
            BattleEffectRegister(MagicTriggerSlashRing8);
            BattleEffectRegister(MagicStepRamp);
            MagicQueueKnightDamage();
        }
        frame = effect->frame;
        if (frame < 37) {
            t = (frame << 12) / 37;
            ease = MagicEaseCamera(t, -0x3D0);
            dist = LERP(10000, -5000, ease);
            if (frame < 12) {
                if (frame == 0) {
                    knight->rot.vx = 0x200;
                }
                ease = MagicEaseCamera((frame << 12) / 12, -0x1FF);
                knight->scale = ease;
                knight->fade = 0x1000 - ease;
            } else if ((frame -= 12) < 25) {
                if (frame == 0) {
                    knight->scale = 0x1000;
                    knight->fade = 0;
                }
            }
        } else if ((frame -= 37) < 14) {
            t = (frame << 12) / 14;
            ease = MagicEaseCamera(t, -0x1FF);
            knight->scale = LERP(0x1000, 0, ease);
            knight->fade = ease;
            ease = MagicEaseCamera(t, 0x3FF);
            dist = LERP(-5000, -15000, ease);
        } else {
            effect->startFrame = EFFECT_DONE;
            return 0;
        }
        RotMatrixYXZ(&g_MagicKnight8Path, &g_MagicKnight8Work->mat);
        g_MagicKnight8Work->v.vx = 0;
        g_MagicKnight8Work->v.vy = 0;
        g_MagicKnight8Work->v.vz = dist;
        ApplyMatrixSV(&g_MagicKnight8Work->mat, &g_MagicKnight8Work->v, &g_MagicKnight8Work->v);
        knight->pos.vx = g_MagicKnight8Work->v.vx;
        knight->pos.vy = g_MagicKnight8Work->v.vy - 500;
        knight->pos.vz = g_MagicKnight8Work->v.vz + 10000;
        MagicStepKnightSkeleton(knight);
        effect->frame++;
    }
    return 0;
}
