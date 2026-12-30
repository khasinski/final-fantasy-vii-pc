//! PSYQ=3.3 CC1=2.6.3
#include "dispatch.h"
#include "tifa.h"
#include "magic/event_files.h"

extern RECT g_MagicMaskRect;
extern u32 g_MagicMaskTexel[];

// Has the texture for the pillar of Final Heaven read from the disc, in the sixth frame. Nothing starts it: Final
// Heaven asks for the file itself.
void MagicQueuePillarFile(void) {
    TifaStartEffect* effect = &CURRENT_EFFECT->start;
    BattleEvent* event;

    if (effect->frame >= 5) {
        event = BattleEventQueuePush(BATTLE_EVENT_LOAD_FILE);
        event->u.file = EVENT_FILE_TIFATIFA;
        event->buffer = g_MagicTexture;
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

// These attacks hit one target only.
s32 MagicTifaFirstTarget(s32 mask) {
    s32 i;
    s32 count;
    s32 result;

    COUNT_TARGETS(i, count, (mask >> i) & 1, result);
    return result;
}

// Loads the pictures and builds the circles of the discs and rings.
void MagicStart(s32 unusedTargets, s32 unusedCaster) {
    u32* tex = g_MagicTexture;

    g_MagicPrimBase = (u8*)tex;
    g_MagicSparks = (TifaSpark*)(tex + TIFA_FILE_ROOM / 4);
    BattleSetLoadTimToVram(tex, 0, 0, 0);
    BattleEnqueueLoadImage(&g_MagicMaskRect, g_MagicMaskTexel);
    MagicBuildCircle(SPARK_POINTS, 0x100);
    MagicBuildCircleTo(CIRCLE_POINTS, 0x200, g_MagicOuterRing);
    MagicBuildCircleTo(CIRCLE_POINTS, 0x180, g_MagicInnerRing);
}

// Starts one of the seven limit breaks. Nothing asks for 0.
void MagicStartVariant(s32 targetMask, s32 caster, s32 variant) {
    TifaStartEffect* effect;

    START_PAGE_TASK();
    switch (variant) {
    case 0:
        break;
    case 1:
        effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateBeatRush)].start;
        break;
    case 2:
        effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSomersault)].start;
        break;
    case 3:
        effect = &g_BattleEffectSlots[BattleEffectRegister(MagicTifaWaterkick)].start;
        break;
    case 4:
        effect = &g_BattleEffectSlots[BattleEffectRegister(MagicTifaMeteodrive)].start;
        break;
    case 5:
        effect = &g_BattleEffectSlots[BattleEffectRegister(MagicTifaDolphinBlow)].start;
        break;
    case 6:
        effect = &g_BattleEffectSlots[BattleEffectRegister(MagicTifaMeteorStrike)].start;
        break;
    case 7:
        effect = &g_BattleEffectSlots[BattleEffectRegister(MagicTifaFinalHeaven)].start;
        g_BattleMenuLocked = 1;
        break;
    }
    effect->target = MagicTifaFirstTarget(targetMask);
    effect->variant = variant;
    effect->trail = 0;
    g_MagicTargetMask = targetMask;
    g_MagicCaster = caster;
    g_MagicNextTrail = 0;
}
