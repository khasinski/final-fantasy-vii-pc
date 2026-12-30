#ifndef RETAIL_MAGIC_CARD_H
#define RETAIL_MAGIC_CARD_H

#include "effect.h"
#include "attack_target.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos; // pad holds the orbit radius during the draw
    SVECTOR velocity;
    s16 yaw;
    s16 pad16;
    s16 scale;
    u8 pad1A[6];
} HOST_SLOT MagicCardEffect;

// The card is drawn in front of the caster, turns before the camera, and flies at the target. What it does to the
// target starts while it fades out behind it. All in frames of the sequence.
#define CARD_DRAW_FRAME 2
#define CARD_TURN_FRAME 24
#define CARD_STRIKE_FRAME 72
#define CARD_RESOLVE_FRAME 90

extern MagicCardEffect g_BattleEffectSlots[];
SVECTOR g_MagicCardOrigin; // pad holds the direction of the caster
extern VECTOR g_MagicCardForward;
extern VECTOR g_MagicCardAxis;
VECTOR g_MagicCardWorldForward; // the same two turned with the caster, not read
VECTOR g_MagicCardWorldAxis;
extern s32 g_MagicCardModel[];
void MagicCardDraw(void);
void MagicCardTurn(void);
void MagicCardStrike(void);
void MagicCardSequence(void);
void MagicCardSetOrigin(void);
void MagicCardTrigger(void);
void MagicCardResolve(s32 target, s32 caster);

#endif
