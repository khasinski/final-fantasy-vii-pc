//! PSYQ=3.3 CC1=2.6.3
#include "kujata.h"

void MagicStart(s32 targetMask, s32 caster) {
    SVECTOR center;

    BattleSetLoadTimToVram(g_MagicTimData, 0, 0, 0);
    g_MagicTargetMask = targetMask;
    BattleEntityGetCenter(targetMask, &center);
    if (center.vz < MODEL_POS(caster)->vz) {
        g_MagicPlaceAngle.vy = 0x800;
    }
    RotMatrixYXZ(&g_MagicPlaceAngle, &g_MagicPlace);
    // Reuses TIM upload buffer as scratch storage for shard vectors.
    g_MagicShardBurst = (SVECTOR*)g_MagicTimData;
    g_MagicShardPlaces = (SVECTOR*)g_MagicTimData + KUJATA_SHARDS;
    g_MagicPlace.t[2] = center.vz;
    if (rand() & 0x100) {
        MagicSpawnCamera(g_MagicCamScriptB, &g_MagicPlace, caster);
    } else {
        MagicSpawnCamera(g_MagicCamScriptA, &g_MagicPlace, caster);
    }
    BattleEffectRegister(MagicUpdateAttack);
    g_BattleStageHideFlags |= STAGE_HIDE_RAIN;
}
