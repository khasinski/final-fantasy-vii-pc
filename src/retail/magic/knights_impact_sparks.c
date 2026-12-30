//! PSYQ=3.3 CC1=2.6.3
#include "knights_attack.h"

extern SpriteRenderDesc g_MagicEmber;

// A spark that flies away from an impact: it slows down on its way.
void MagicDrawEmber(void) {
    KnightEffect* effect = CURRENT_EFFECT;

    MagicSetSpriteMatrix(&effect->pos, 0x6000, 0);
    g_MagicEmber.frameIndex = effect->frame;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicEmber, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame >= (u8)g_MagicEmberFrames.frameCount) {
            effect->startFrame = EFFECT_DONE;
            return;
        }
        effect->pos.vx += effect->rot.vx;
        effect->pos.vy += effect->rot.vy;
        effect->pos.vz += effect->rot.vz;
        effect->rot.vx = (effect->rot.vx * 15) >> 4;
        effect->rot.vy = (effect->rot.vy * 15) >> 4;
        effect->rot.vz = (effect->rot.vz * 15) >> 4;
    }
}

// Three embers at each target. They fly away from the origin, turned at random by up to 22.5 degrees about each axis.
void MagicSpawnImpactSparks(SVECTOR* origin) {
    SVECTOR pos;
    SVECTOR rot;
    VECTOR diff;
    MATRIX mat;
    KnightEffect* spark;
    s32 i;
    s32 j;

    if (!g_BattlePaused) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_MagicTargets >> i) & 1) {
                for (j = 0; j < 3; j++) {
                    spark = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawEmber)];
                    MagicGetBoneLocalPos(i, FIRST_BONE(i), &pos);
                    spark->pos = pos;
                    diff.vx = pos.vx - origin->vx;
                    diff.vy = pos.vy - origin->vy;
                    diff.vz = pos.vz - origin->vz;
                    VectorNormalS(&diff, &pos);
                    // the direction, now as a velocity
                    pos.vx >>= 4;
                    pos.vy >>= 4;
                    pos.vz >>= 4;
                    rot.vx = (rand() % 512) - 256;
                    rot.vy = (rand() % 512) - 256;
                    rot.vz = (rand() % 512) - 256;
                    RotMatrixYXZ(&rot, &mat);
                    ApplyMatrixSV(&mat, &pos, &spark->rot);
                }
            }
        }
    }
}

// A flash: the screen gets white in one frame and is back to normal in seven.
void MagicStepRamp(void) {
    KnightEffect* effect = CURRENT_EFFECT;

    if (!g_BattlePaused) {
        if (effect->frame == 0) {
            BattleScreenFlashIn(1);
        } else if (effect->frame == 1) {
            BattleScreenFlashOut(7);
            effect->startFrame = EFFECT_DONE;
        }
        effect->frame++;
    }
}

void MagicSpawnImpactFromBone(KnightModel* knight) {
    SVECTOR pos;

    MagicGetKnightPart(&knight->bones[knight->swordBone].m, &pos);
    MagicSpawnImpactSparks(&pos);
}
