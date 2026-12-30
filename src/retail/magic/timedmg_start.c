//! PSYQ=3.3 CC1=2.6.3
#include "timedmg.h"

#define CLOCK_FRAME 4 // the stage is dark

// Darkens the stage, starts the clock and the ripples and hits the target when the clock begins to disappear.
void MagicUpdateTimeDmg(void) {
    TimeDmgEffect* effect = CURRENT_EFFECT;
    TimeDmgEffect* child;
    s32 i;

    if (!g_BattlePaused) {
        if (effect->frame == 0) {
            BattleStartStageFade(0x400, CLOCK_FRAME);
            g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
        }
        if (effect->frame == CLOCK_FRAME) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateRipple)];
            child->pos = effect->pos;
            for (i = 0; i < 4; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawClockRing)];
                child->startFrame = 0;
                child->rot.vx = child->rot.vy = 0;
                child->rot.vz = i * 0x200;
                child->pos = effect->pos;
            }
            BattleEffectRegister(MagicDrawClockHands);
            BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0x181);
        }
        if (effect->frame == CLOCK_FRAME + CLOCK_OPEN_FRAMES + CLOCK_RUN_FRAMES) {
            BattleQueueTargetImpact(effect->startFrame);
            effect->startFrame = EFFECT_DONE;
        }
        effect->frame++;
    }
}

// Follows the target on the screen and gives the other buffer for the primitives; ends as the last effect
// and brings the light back.
void MagicFlipPage(void) {
    TimeDmgEffect* effect = CURRENT_EFFECT;

    MagicProjectClamped(&effect->pos, &g_MagicScreenPos);
    g_MagicPrimBuffer = g_MagicPages[effect->frame];
    effect->frame ^= 1;
    if (g_BattleEffectCount < 2) {
        BattleStartStageFade(0, 4);
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicStart(s32 targetMask, s32 caster) {
    SVECTOR pos;
    s32 i;
    TimeDmgEffect* child;

    BattleSetLoadTimToVram(g_MagicTimData, 0, 0, 0);
    g_MagicTargetMask = targetMask;
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        if ((targetMask >> i) & 1) {
            BattleGetPartPosition(i, FIRST_BONE(i), &pos);
            break;
        }
    }
    MagicInitRippleMesh();
    child = &g_BattleEffectSlots[BattleEffectRegister(MagicFlipPage)];
    child->pos = pos;
    child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateTimeDmg)];
    child->startFrame = i;
    child->pos = pos;
}
