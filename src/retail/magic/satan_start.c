//! PSYQ=3.3 CC1=2.6.3
#include "satan.h"

extern RECT g_MagicMaskRect;
extern u32 g_MagicMaskTexel[];

// Keeps the battle waiting until the part of the scene with this flag is over.
void MagicWaitScenePart(void) {
    SatanEffect* slot = CURRENT_EFFECT;

    if (slot->phase & g_MagicFlags) {
        slot->state = EFFECT_DONE;
    }
}

// MagicSelectPage, but it ends with the scene and not as the last effect.
void MagicSelectSatanPage(void) {
    g_MagicPrimBuffer = (g_DbIndex == 0) ? g_MagicPages[0] : g_MagicPages[1];
    if (g_MagicFlags & SCENE_DONE) {
        *g_MagicPageTask = EFFECT_DONE;
    }
}

// The first part: the ground is prepared and rises as a face, and its eyes flash.
void MagicStartSatan(s32 targetMask, s32 casterIndex) {
    g_MagicPageTask = (s32*)&g_BattleDetachedSlots[BattleDetachedRegister(MagicSelectSatanPage)];
    BattleSetLoadTimToVram(g_MagicTimData, 3, 0x80, 0);
    BattleEnqueueLoadImage(&g_MagicMaskRect, g_MagicMaskTexel);
    g_BattleEffectSlots[BattleEffectRegister(MagicWaitScenePart)].phase = SCENE_FIRST_PART;
    BattleEffectRegister(MagicInitSatanScene);
    g_MagicTargetMask = targetMask;
    g_MagicCasterIndex = casterIndex;
    g_MagicFlags = 0;
    g_BattleMenuLocked = 1;
}

// The second part: goes on where the first one has stopped.
void MagicStartSatanAlt(s32 targetMask, s32 casterIndex) {
    g_BattleEffectSlots[BattleEffectRegister(MagicWaitScenePart)].phase = SCENE_SECOND_PART;
    g_MagicFlags &= ~SCENE_WAITING;
    if (targetMask == (1 << casterIndex)) {
        g_MagicFlags |= SCENE_ON_CASTER;
    }
    g_MagicTargetMask = targetMask;
    g_MagicCasterIndex = casterIndex;
}
