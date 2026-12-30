//! PSYQ=3.3 CC1=2.6.3
#include "gospel.h"
#include "effect_prims.h"

#define BURST_COLORS 3
#define BURST_RANGE 800
#define HIT_FRAMES 15

SpriteRenderDesc g_MagicBurst;
extern CVECTOR g_MagicBurstColor;
extern CVECTOR g_MagicBurstFarColors[BURST_COLORS];

// Rises and takes on one of three colours. startFrame holds which one.
void MagicDrawBurst(void) {
    MagicGospelEffect* effect = CURRENT_EFFECT;
    u16 frame = effect->frame;
    s32 fade = (frame << 12) / (u8)g_MagicBurstFrames.frameCount;

    g_MagicBurst.frameIndex = frame;
    SetFarColor(g_MagicBurstFarColors[effect->startFrame].r, g_MagicBurstFarColors[effect->startFrame].g,
                g_MagicBurstFarColors[effect->startFrame].b);
    DpqColor(&g_MagicBurstColor, fade, &g_MagicBurst.color);
    g_MagicBurst.color.cd = PRIM_POLY_FT4 | PRIM_TRANS;
    BattleSetBillboardMatrix(&effect->pos, effect->size, -500);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBurst, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame >= (u8)g_MagicBurstFrames.frameCount) {
            effect->startFrame = EFFECT_DONE;
        } else {
            effect->pos.vy -= 20;
        }
    }
}

void MagicUpdateTarget(void) {
    MagicGospelEffect* effect = CURRENT_EFFECT;
    MagicGospelEffect* burst;
    s32 i;

    if (!g_BattlePaused) {
        for (i = 0; i < 1; i++) {
            burst = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBurst)];
            burst->startFrame = rand() % BURST_COLORS;
            burst->pos.vx = effect->pos.vx - (BURST_RANGE - rand() % (BURST_RANGE * 2));
            burst->pos.vy = effect->pos.vy - (BURST_RANGE - rand() % (BURST_RANGE * 2));
            burst->pos.vz = effect->pos.vz - (BURST_RANGE - rand() % (BURST_RANGE * 2));
            burst->size = rand() % 2048 + 6144;
        }
        effect->frame++;
        if (effect->frame >= HIT_FRAMES) {
            BattleQueueTargetImpact(effect->startFrame);
            effect->startFrame = EFFECT_DONE;
        }
    }
}
