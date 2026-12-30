//! PSYQ=3.3 CC1=2.6.3
#include "catastro.h"

extern SpriteRenderDesc g_MagicPuff;

#define TRAIL_FRAMES 35
#define SPARKLE_FRAMES 4
#define PUFFS 4
#define SPARKLES 2

extern SVECTOR g_MagicTrailEnd;
extern SVECTOR* g_MagicTrailPos;
extern SVECTOR* g_MagicSparklePos;

// A puff that drifts aside, slows down and rises.
void MagicDrawPuff(void) {
    MagicCatastroEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, effect->scale, 0);
    g_MagicPuff.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicPuff, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
        // The frames of the smoke; the animation of the puff has as many.
        if (effect->frame >= (u8)g_MagicSmokeFrames.frameCount) {
            effect->startFrame = EFFECT_DONE;
            return;
        }
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vx = ((effect->velocity.vx * 5) >> 3);
        effect->velocity.vy = ((effect->velocity.vy * 5) >> 3) - 10;
        effect->velocity.vz = ((effect->velocity.vz * 5) >> 3);
    }
}

// The puffs of one frame lie between the end of the weapon and the last puff of the frame before.
void MagicAddTrail(void) {
    MagicCatastroEffect* effect = CURRENT_EFFECT;
    MagicCatastroEffect* puff;
    s32 amount;
    s32 angle;
    s32 speed;
    s32 i;

    if (!g_BattlePaused) {
        for (i = 0; i < PUFFS; i++) {
            puff = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPuff)];
            g_MagicTrailPos->vx = g_MagicBeamStart.vx;
            g_MagicTrailPos->vy = g_MagicBeamStart.vy;
            g_MagicTrailPos->vz = g_MagicBeamStart.vz;
            if (effect->frame != 0) {
                amount = (i << 12) / PUFFS;
                g_MagicTrailPos->vx = (g_MagicTrailEnd.vx * amount + g_MagicTrailPos->vx * (FP12_ONE - amount)) >> 12;
                g_MagicTrailPos->vy = (g_MagicTrailEnd.vy * amount + g_MagicTrailPos->vy * (FP12_ONE - amount)) >> 12;
                g_MagicTrailPos->vz = (g_MagicTrailEnd.vz * amount + g_MagicTrailPos->vz * (FP12_ONE - amount)) >> 12;
            }
            puff->pos.vx = g_MagicTrailPos->vx;
            puff->pos.vy = g_MagicTrailPos->vy;
            puff->pos.vz = g_MagicTrailPos->vz;
            speed = rand() % 100 + 50;
            angle = rand() & 0xFFF;
            puff->velocity.vx = speed * rsin(angle) >> 12;
            puff->velocity.vy = 0;
            puff->velocity.vz = speed * rcos(angle) >> 12;
            puff->scale = rand() % 2048 + 2048;
        }
        g_MagicTrailEnd.vx = puff->pos.vx;
        g_MagicTrailEnd.vy = puff->pos.vy;
        g_MagicTrailEnd.vz = puff->pos.vz;
        effect->frame++;
        if (effect->frame >= TRAIL_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Sparkles at the feet of the caster, at the jump and at the landing.
void MagicAddSparkles(void) {
    MagicCatastroEffect* effect = CURRENT_EFFECT;
    s16 scale;
    s32 i;

    if (!g_BattlePaused) {
        for (i = 0; i < SPARKLES; i++) {
            g_MagicSparklePos->vx = g_BattleModels[g_MagicCaster].rootTrans.vx - (500 - rand() % 1000);
            g_MagicSparklePos->vy = g_BattleModels[g_MagicCaster].rootTrans.vy + 100;
            g_MagicSparklePos->vz = g_BattleModels[g_MagicCaster].rootTrans.vz - (500 - rand() % 1000);
            scale = rand() % 2048 + 4096;
            BattleSpawnSparkleEffect(g_MagicSparklePos, scale, scale);
        }
        effect->frame++;
        if (effect->frame >= SPARKLE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
