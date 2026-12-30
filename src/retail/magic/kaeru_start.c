//! PSYQ=3.3 CC1=2.6.3
#include "kaeru.h"

// Sizes the smoke and the circle of notes to the target.
void MagicBeginAnimation(void) {
    MagicFrogEffect* effect = CURRENT_EFFECT;
    MagicFrogEffect* notes;
    s32 radius;
    s16 height;

    effect->startFrame = EFFECT_DONE;
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdatePuffs)];
    BattleGetPartPosition(g_MagicTarget, FIRST_BONE(g_MagicTarget), &effect->pos);
    radius = g_BattleModels[g_MagicTarget].collisionRadius + 224;
    if (radius > MAX_UNIT_RADIUS_SMALL) {
        radius = MAX_UNIT_RADIUS_SMALL;
    }
    effect->radius = radius;
    effect->width = effect->radius << 1;
    height = effect->pos.vy << 1;
    effect->height = -height;
    effect->scale = (radius << 12) / 450;
    notes = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateNotes)];
    notes->pos = effect->pos;
    notes->width = radius;
    notes->radius = (radius << 12) / 1500;
}

// Only the first target is struck.
void MagicStart(s32 targets, s32 caster) {
    s32 count;
    s32 i;

    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    COUNT_TARGETS(i, count, (targets >> i) & 1, g_MagicTarget);
    BattleEffectRegister(MagicBeginAnimation);
    g_MagicNextPuff = 0;
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targets), SFX_FROG_SONG);
}
