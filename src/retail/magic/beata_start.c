//! PSYQ=3.3 CC1=2.6.3
#include "beata.h"

#define WHIRL_FRAME 14 // the screen has turned white by then
#define DARKEN_FRAMES 20
#define HIT_FRAME 60
#define BRIGHTEN_FRAME 64
#define ATTACK_FRAMES 72

s16 g_MagicFade;

// The whole attack: a white flash, the whirl on a dark stage, and all targets are hit as it fades.
void MagicUpdateBeta(void) {
    MagicBetaEffect* effect = CURRENT_EFFECT;
    MagicBetaEffect* child;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        BattleScreenFlashIn(10);
    }
    if (effect->frame == WHIRL_FRAME) {
        BattleScreenFlashOut(36);
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFunnel)];
        child->pos = effect->pos;
        child->angle = 0;
        child->spin = -16;
        child->size = (effect->size << 12) / 2200;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawCap)];
        child->pos = effect->pos;
        child->pos.vy = -2500;
        child->angle = 0;
        child->spin = -12;
        child->size = (effect->size << 12) / 2400;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSparks)];
        child->sparkCount = 0;
        g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
    }
    if (effect->frame >= WHIRL_FRAME && effect->frame < WHIRL_FRAME + DARKEN_FRAMES) {
        g_MagicFade = (effect->frame - WHIRL_FRAME) * 204;
        if (g_MagicFade > 0x1000) {
            g_MagicFade = 0x1000;
        }
    }
    if (effect->frame >= BRIGHTEN_FRAME) {
        g_MagicFade = 0x1000 - (effect->frame - BRIGHTEN_FRAME) * 0x200;
        if (g_MagicFade < 0) {
            g_MagicFade = 0;
        }
    }
    if (effect->frame == HIT_FRAME) {
        HIT_TARGETS();
    }
    if (effect->frame >= ATTACK_FRAMES) {
        g_MagicFade = 0;
        effect->startFrame = EFFECT_DONE;
    }
    g_BattleStageTint.level = g_MagicFade;
    effect->frame++;
}

void MagicBeginAnimation(void) {
    MagicBetaEffect* effect;
    MagicBetaEffect* slots;

    g_BattleEffectSlots[g_BattleEffectCursor].startFrame = EFFECT_DONE;
    slots = g_BattleEffectSlots;
    effect = &slots[BattleEffectRegister(MagicUpdateBeta)];
    BattleEntityGetCenter(g_MagicTargets, &effect->pos);
    effect->size = 0xF00;
    g_MagicCenter = effect->pos;
    MagicInitSparks();
}

void MagicStart(s32 targets, s32 caster) {
    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicBeginAnimation);
    g_MagicTargets = targets;
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targets), SFX_BETA);
}
