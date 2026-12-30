//! PSYQ=3.3 CC1=2.6.3

#include "card.h"

// Waits until the card has flown through the target, then starts what the card does.
void MagicCardTrigger(void) {
    MagicCardEffect* effect = CURRENT_EFFECT;

    if (!g_BattlePaused) {
        if (effect->frame == CARD_RESOLVE_FRAME) {
            MagicCardResolve(g_MagicFirstTarget, g_MagicCaster);
            effect->startFrame = EFFECT_DONE;
        }
        effect->frame++;
    }
}
