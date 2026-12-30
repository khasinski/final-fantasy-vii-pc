//! PSYQ=3.3 CC1=2.6.3

#include "card.h"

// Starts the sequence of the card, and beside it the task that waits for CARD_RESOLVE_FRAME.
void MagicBeginAnimation(void) {
    SVECTOR pos;
    MagicCardEffect* effect;

    effect = CURRENT_EFFECT;
    effect->startFrame = EFFECT_DONE;
    BattleGetPartPosition(g_MagicFirstTarget, FIRST_BONE(g_MagicFirstTarget), &pos);
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicCardSequence)];
    effect->pos = pos;
    MagicCardSetOrigin();
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicCardTrigger)];
    effect->pos = pos;
}
