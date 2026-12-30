//! PSYQ=3.3 CC1=2.6.3

#include "shot.h"

#ifndef SHOT_FLIGHT_TIME
#define SHOT_FLIGHT_TIME SHOT_FLIGHT
#endif

// A star with a ring, a glow and the discs and rings of a lens flare. They lie on the line from the place of the shot
// through the origin, each a sixth of that distance further on: the last four are beyond the origin.
void MagicDrawShot(void) {
    MagicShotEffect* effect = CURRENT_EFFECT;
    SVECTOR pos;
    s16 i;

    for (i = 0; i < 11; i++) {
        pos.vx = effect->pos.vx * (6 - i) / 6;
        pos.vy = effect->pos.vy * (6 - i) / 6;
        pos.vz = effect->pos.vz * (6 - i) / 6;
        switch (i) {
        case 0:
            g_MagicShot.frames = &g_MagicShotHead;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicShot, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
            break;
        case 1:
            g_MagicShot.frames = &g_MagicShotStar;
            BattleSetBillboardMatrix(&pos, (s16)(((rsin(effect->frame << 10) << 11) >> 12) + 0x2000), 0);
            g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicShot, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
            g_MagicShot.frames = &g_MagicShotRing;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicShot, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
            g_MagicShot.frames = &g_MagicShotGlow;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicShot, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
            break;
        case 2:
            g_MagicShot.frames = &g_MagicShotFlare0;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicShot, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
            break;
        case 3:
            g_MagicShot.frames = &g_MagicShotFlare1;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicShot, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
            break;
        case 4:
            g_MagicShot.frames = &g_MagicShotFlare2;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicShot, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
            break;
        case 5:
            g_MagicShot.frames = &g_MagicShotFlare3;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicShot, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
            break;
        case 6:
            g_MagicShot.frames = &g_MagicShotFlare4;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicShot, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
            break;
        case 7:
            g_MagicShot.frames = &g_MagicShotFlare5;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicShot, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
            break;
        case 8:
            g_MagicShot.frames = &g_MagicShotFlare6;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicShot, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
            break;
        case 9:
            g_MagicShot.frames = &g_MagicShotFlare7;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicShot, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
            break;
        case 10:
            g_MagicShot.frames = &g_MagicShotFlare8;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicShot, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
            break;
        case 11: // never reached
            g_MagicShot.frames = &g_MagicShotFlare9;
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicShot, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
            break;
        }
    }
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (++effect->frame == SHOT_FLIGHT_TIME) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
