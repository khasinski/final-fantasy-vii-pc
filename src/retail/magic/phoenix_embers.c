//! PSYQ=3.3 CC1=2.6.3
#include "phoenix.h"
#include "effect_prims.h"

extern SpriteRenderDesc g_MagicEmber;

// Rises slower and slower and fades in the last five frames.
void MagicDrawEmber(void) {
    MagicPhoenixEffect* effect = CURRENT_EFFECT;
    s32 frame;

    frame = effect->frame;
    if (frame < 10) {
        PRIM_WORD(g_MagicEmber.color) = FT4_GREY_TRANS;
    } else if ((frame -= 10) < 5) {
        g_MagicEmber.color.r = g_MagicEmber.color.g = g_MagicEmber.color.b = -(frame * 128) / 5 + 128;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    MagicSetSpriteMatrix(&effect->pos, effect->scale, 0);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicEmber, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
        effect->pos.vy += effect->velocity.vy;
        effect->velocity.vy = effect->velocity.vy * 13 >> 4;
    }
}

// Three embers a frame, in a ring under the bird.
void MagicAddEmbers(void) {
    MagicPhoenixEffect* effect = CURRENT_EFFECT;
    MagicPhoenixEffect* ember;
    s32 radius;
    s32 angle;
    s32 i;

    if (!g_BattlePaused) {
        for (i = 0; i < 3; i++) {
            ember = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawEmber)];
            ember->scale = rand() % 1536 + 512;
            radius = rand() % 1000 + 500;
            angle = rand() & 0xFFF;
            ember->pos.vx = rsin(angle) * radius >> 12;
            ember->pos.vy = -500;
            ember->pos.vz = rcos(angle) * radius >> 12;
            ember->velocity.vy = -(rand() % 500 + 500);
        }
        effect->frame++;
        if (effect->frame >= 45) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
