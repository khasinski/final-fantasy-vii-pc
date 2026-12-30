//! PSYQ=3.3 CC1=2.6.3

#include "effect.h"
#include "launch.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    s16 target;
    s16 caster;
#ifdef PAIR_WITH_POSITION
    SVECTOR pos;
    u8 pad[16];
#else
    u8 pad[24];
#endif
} HOST_SLOT MagicPairEffect;

extern MagicPairEffect g_BattleEffectSlots[];
void MagicUpdatePair(void);

// Starts the attack of one caster on one target: MagicUpdatePair of the effect (as in braver.c) shows it. Nothing is
// seen of this itself. Used by blaver, elecball, gravira, hvshot and m_break; pair_position.c also notes the place of
// the target's root bone.
void MagicAttachTarget(s32 target, s32 caster) {
    MagicPairEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdatePair)];

    effect->target = target;
    effect->caster = caster;
#ifdef PAIR_WITH_POSITION
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->pos);
#endif
}
