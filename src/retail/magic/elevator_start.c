//! PSYQ=3.3 CC1=2.6.3
#include "elevator.h"

#define GUN_Z -4500
#define LIFT_RADIUS 3000
#define ENEMY_BONES g_BattleModels[START_ENEMY].bones

void MagicStart(s32 targets, s32 caster) {
    s32 x = -g_MagicLiftCenter.vx;
    s32 z = GUN_Z - g_MagicLiftCenter.vz;
    s32 i;

    g_MagicGunPos.vx = 0;
    g_MagicGunPos.vy = -1000;
    g_MagicGunPos.vz = GUN_Z;
    g_MagicGunX = x;
    g_MagicGunZ = z;
    g_MagicWallDistance = (x * x + z * z - LIFT_RADIUS * LIFT_RADIUS) >> 12;
    for (i = 0; i < SPLINTER_COUNT; i++) {
        g_MagicSplinters[i].life = 0;
    }
    BattleEffectRegister(MagicFlipPage);
    BattleEffectRegister(MagicUpdateVolley);
    BattleEffectRegister(MagicUpdateSplinters);
    // The guns are two bones of the enemy.
    BattleSpawnGunFire(0, 0, &ENEMY_BONES[19], 1500, 0, VOLLEY_FRAMES);
    BattleSpawnGunFire(0, 0, &ENEMY_BONES[35], 1500, 0, VOLLEY_FRAMES);
}
