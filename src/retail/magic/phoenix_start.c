//! PSYQ=3.3 CC1=2.6.3
#include "phoenix.h"
#include "summon_camera.h"

#define SUMMON_DISTANCE 5000 // from the targets, on the side of the caster

extern s16 g_MagicCameraScriptA[];
extern s16 g_MagicCameraScriptB[];

void MagicStart(s32 targets, s32 caster) {
    SVECTOR center;

    BattleSetLoadTimToVram(g_MagicTextures, 0, 0, 0);
    g_MagicTargets = targets;
    BattleEntityGetCenter(targets, &center);
    if (center.vz > g_BattleModels[caster].rootTrans.vz) {
        g_MagicLocal.t[2] = center.vz - SUMMON_DISTANCE;
    } else {
        g_MagicPlaceAngle.vy = 0x800;
        g_MagicLocal.t[2] = center.vz + SUMMON_DISTANCE;
    }
    RotMatrixYXZ(&g_MagicPlaceAngle, &g_MagicLocal);
    if (rand() & 0x100) {
        MagicSpawnCamera(g_MagicCameraScriptA, &g_MagicLocal, caster);
    } else {
        MagicSpawnCamera(g_MagicCameraScriptB, &g_MagicLocal, caster);
    }
    BattleEffectRegister(MagicUpdateSequence);
    g_BattleStageHideFlags |= STAGE_HIDE_RAIN;
}
