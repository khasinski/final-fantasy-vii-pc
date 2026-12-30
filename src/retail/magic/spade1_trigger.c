//! PSYQ=3.3 CC1=2.6.3
#include "card.h"

// The hit effect and its sound when the card has flown through the target, and the damage a frame later.
void MagicCardTrigger(void) {
    MagicCardEffect* effect = CURRENT_EFFECT;

    if (!g_BattlePaused) {
        if (effect->frame == CARD_RESOLVE_FRAME) {
            // Mirrored for a caster that faces the other way
            if (g_MagicCardOrigin.pad >= 0x400 && g_MagicCardOrigin.pad < 0xC00) {
                BattleSpawnKeyframeEffectOnUnit(g_MagicFirstTarget, KEYFRAME_MIRROR | 0x15);
            } else {
                BattleSpawnKeyframeEffectOnUnit(g_MagicFirstTarget, 0x15);
            }
            BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0xE3);
        }
        if (effect->frame == CARD_RESOLVE_FRAME + 1) {
            BattleQueueTargetImpact(g_MagicFirstTarget);
        }
        if (effect->frame >= CARD_RESOLVE_FRAME + 6) {
            effect->startFrame = EFFECT_DONE;
        }
        effect->frame++;
    }
}
