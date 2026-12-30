//! PSYQ=3.3 CC1=2.6.3
#include "alex.h"

extern s16 g_MagicCameraScript1[];
extern s16 g_MagicCameraScript2[];

// The scene stands ALEX_TARGET_Z before the targets, on the side of the caster.
void MagicStart(s32 targets, s32 caster) {
    SVECTOR center;

    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    g_MagicTargets = targets;
    BattleEntityGetCenter(targets, &center);
    if (center.vz < g_BattleModels[caster].rootTrans.vz) {
        g_MagicPlaceAngle.vy = 0x800;
        g_MagicPlace.t[2] = center.vz + ALEX_TARGET_Z;
    } else {
        g_MagicPlace.t[2] = center.vz - ALEX_TARGET_Z;
    }
    RotMatrixYXZ(&g_MagicPlaceAngle, &g_MagicPlace);
    MagicClearParticles();
    BattleEffectRegister(MagicUpdateParticles);
    if (rand() & 0x100) {
        MagicSpawnCamera(g_MagicCameraScript1, &g_MagicPlace, caster);
    } else {
        MagicSpawnCamera(g_MagicCameraScript2, &g_MagicPlace, caster);
    }
    BattleEffectRegister(MagicUpdateAlexander);
    g_BattleStageHideFlags |= STAGE_HIDE_RAIN;
}
