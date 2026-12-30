//! PSYQ=3.3 CC1=2.6.3
#include "bushin2.h"

#define HIT_FRAMES 8

extern SpriteRenderDesc g_MagicImpact;
s32 g_MagicImpactFrameCount; // of its animation

// The flash of the later hits: grows for two frames, then fades.
void MagicDrawBushinHit(void) {
    Bushin2Effect* effect = CURRENT_EFFECT;
    MATRIX local; // unused, like `view`: left over, MagicDrawBushinBeam in bushin2_rings.c has them for its model
    MATRIX view;

    BattleSetBillboardMatrix(&effect->pos, effect->scale, 0);
    SetFarColor(0, 0, 0);
    g_MagicHitModel.color = effect->fade;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicHitModel, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame < 2) {
            effect->scale += 0x2000;
        }
        if (effect->frame >= 2) {
            effect->fade += 0x2A8;
        }
        if (++effect->frame == HIT_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawBushinDust(void) {
    Bushin2Effect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, effect->scale, 0);
    g_MagicDustDesc.frameIndex = effect->frame;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicDustDesc, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->vel.vx;
        effect->pos.vy += effect->vel.vy;
        effect->pos.vz += effect->vel.vz;
        effect->vel.vx = (effect->vel.vx * 192) / 256;
        effect->vel.vy = (effect->vel.vy * 192) / 256;
        effect->vel.vz = (effect->vel.vz * 192) / 256;
        if (++effect->frame == g_MagicDustFrameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Dust spreading horizontally in every direction, all with the same vertical speed.
void MagicSpawnBushinDust(SVECTOR* pos, s16 speed, s16 velY, s16 count) {
    Bushin2Effect* child;
    s16 i;
    s16 angle;

    for (i = 0; i < count; i++) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBushinDust)];
        child->pos.vx = pos->vx;
        child->pos.vy = pos->vy;
        child->pos.vz = pos->vz;
        angle = rand() % 0x1000;
        child->vel.vx = (rsin(angle) * speed) >> 12;
        child->vel.vz = (rcos(angle) * speed) >> 12;
        child->scale = rand() % 0x1800 + 0x1000;
        child->vel.vy = velY;
    }
}

// One of the sprites of MagicSpawnHitSprites.
void MagicDrawImpact(void) {
    Bushin2Effect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, effect->scale, 0);
    g_MagicImpact.frameIndex = effect->frame;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicImpact, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame == g_MagicImpactFrameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
