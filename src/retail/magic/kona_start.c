//! PSYQ=3.3 CC1=2.6.3
#include "kona.h"

// Draws the orbs until the flash is over.
void MagicUpdateOrbs(void) {
    MagicPowderEffect* effect = CURRENT_EFFECT;
    MagicOrb* orb = g_MagicOrbs;

    for (g_MagicOrbIndex = 0; g_MagicOrbIndex < ORB_COUNT; g_MagicOrbIndex++, orb++) {
        if (orb->state == 1) {
            MagicDrawOrb();
            if (orb->state == EFFECT_DONE) {
                orb->frame = 0;
                orb->state = 0;
            }
        }
    }
    if (g_MagicFlashDone == 1) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicInitOrbs(void) {
    MagicOrb* orb = g_MagicOrbs;
    s16 i;

    for (i = 0; i < ORB_COUNT; i++) {
        orb->frame = 0;
        orb->state = 0;
        orb++;
    }
    BattleEffectRegister(MagicUpdateOrbs);
}

// Returns the index of a free orb. If there is none left it only plays a sound, and the result is not set.
s16 MagicAddOrb(void) {
    MagicOrb* orb = g_MagicOrbs;
    s16 i;

    for (i = 0; i < ORB_COUNT; i++, orb++) {
        if (orb->state == 0) {
            orb->state = 1;
            return i;
        }
    }
    BattlePlaySoundAtActor(SFX_CURE, -1, AKAO_PAN_CENTER);
    return 0;
}

void MagicStart(s32 targets, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 4, MagicSpawnPath);
    BattlePlaySoundAtActor(0x11E, caster, 0);
    MagicInitOrbs();
    BattleEffectRegister(MagicDrawFlash);
}
