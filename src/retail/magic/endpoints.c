//! PSYQ=3.3 CC1=2.6.3

#include "effect.h"
#include "launch.h"

#ifndef MAGIC_SOURCE_BONE
#define MAGIC_SOURCE_BONE 0
#endif

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR from;
    SVECTOR to;
#ifdef MAGIC_EARLY_TARGET // where MagicUpdatePath of the effect looks for it
    u8 pad14[4];
    s16 target;
    u8 pad1A[6];
#else
    u8 pad14[8];
    s16 target;
    s16 pad1E;
#endif
} HOST_SLOT MagicPathEffect;

extern MagicPathEffect g_BattleEffectSlots[];
void MagicUpdatePath(void);

#ifdef MAGIC_SHARED_START
SVECTOR g_MagicPathStart;
#define MagicSpawnPath MagicAttachTarget
#define PATH_START (&g_MagicPathStart)
#else
#define PATH_START (&effect->from)
#endif

// Starts the attack on one target: MagicUpdatePath of the effect finds the place of the bone MAGIC_SOURCE_BONE of the
// caster, that of the target and its number in the slot. With MAGIC_SHARED_START the first of them is in a variable.
void MagicSpawnPath(s32 target, s32 caster) {
    MagicPathEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdatePath)];

    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[MAGIC_SOURCE_BONE], PATH_START);
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->to);
    effect->target = target;
}
