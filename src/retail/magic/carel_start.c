//! PSYQ=3.3 CC1=2.6.3
#include "carel.h"

// Frames between two targets: a large group is not hit at once.
#define GROUP_DELAY(targets) (BattleCountSetBits(targets) >= 5 ? 10 : 0)

// The entry of one effect. All of them put sparks on each target and play a sound.
#define START_SPARKS(name, attach, delay, sound)                                                                       \
    void name(s32 targets, s32 caster) {                                                                               \
        BattleEffectRegister(MagicFlipPage);                                                                           \
        MagicAnimationRegister(targets, caster, delay, attach);                                                        \
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targets), sound);                                  \
    }

// Cure, Potion
void MagicAttachCure(s32 target) {
    MagicSparkleEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSparkles)];

    effect->clut = SPARK_CLUT(0);
    effect->target = target;
    effect->row = effect->part = 0;
    effect->tpage = SPARK_TPAGE;
}

START_SPARKS(MagicStartCure, MagicAttachCure, GROUP_DELAY(targets), SFX_CURE)

// Cura, X-Potion
void MagicAttachCura(s32 target) {
    MagicSparkleEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSparkles)];

    effect->row = 0x40;
    effect->clut = SPARK_CLUT(5);
    effect->target = target;
    effect->part = 0;
    effect->tpage = SPARK_TPAGE;
}

START_SPARKS(MagicStartCura, MagicAttachCura, GROUP_DELAY(targets), SFX_CURA)

// Curaga, Elixir
void MagicAttachCuraga(s32 target) {
    MagicSparkleEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateMixedSparkles)];

    effect->target = target;
    effect->part = 0;
    effect->tpage = SPARK_TPAGE;
}

START_SPARKS(MagicStartCuraga, MagicAttachCuraga, GROUP_DELAY(targets), SFX_CURAGA)

// Poisona, Antidote
void MagicAttachPoisona(s32 target) {
    MagicSparkleEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateTwoSparkles)];

    effect->target = target;
    effect->part = 0;
    effect->tpage = SPARK_TPAGE;
}

START_SPARKS(MagicStartPoisona, MagicAttachPoisona, GROUP_DELAY(targets), SFX_POISONA)

// Regen
void MagicAttachRegen(s32 target) {
    MagicSparkleEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSparkles)];

    effect->row = 0x60;
    effect->clut = SPARK_CLUT(2);
    effect->target = target;
    effect->part = 0;
    effect->tpage = SPARK_TPAGE;
}

START_SPARKS(MagicStartRegen, MagicAttachRegen, GROUP_DELAY(targets), SFX_REGEN)

// Ether
void MagicAttachEther(s32 target) {
    MagicSparkleEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSparkles)];

    effect->clut = SPARK_CLUT(9);
    effect->target = target;
    effect->row = effect->part = 0;
    effect->tpage = SPARK_TPAGE;
}

START_SPARKS(MagicStartEther, MagicAttachEther, GROUP_DELAY(targets), SFX_ETHER)

// Turbo Ether
void MagicAttachTurboEther(s32 target) {
    MagicSparkleEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSparkles)];

    effect->row = 0x20;
    effect->clut = SPARK_CLUT(4);
    effect->target = target;
    effect->part = 0;
    effect->tpage = SPARK_TPAGE;
}

START_SPARKS(MagicStartTurboEther, MagicAttachTurboEther, GROUP_DELAY(targets), SFX_ETHER)

// Phoenix Down
void MagicAttachPhoenixDown(s32 target) {
    MagicSparkleEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSparkles)];

    effect->row = 0x20;
    effect->clut = SPARK_CLUT(3);
    effect->target = target;
    effect->part = 0;
    effect->tpage = SPARK_TPAGE;
}

START_SPARKS(MagicStartPhoenixDown, MagicAttachPhoenixDown, GROUP_DELAY(targets), 0x17E)

// an enemy attack
void MagicAttachEnemyAttack(s32 target) {
    MagicSparkleEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSparkles)];

    effect->clut = SPARK_CLUT(8);
    effect->target = target;
    effect->row = effect->part = 0;
    effect->tpage = SPARK_TPAGE;
}

START_SPARKS(MagicStartEnemyAttack, MagicAttachEnemyAttack, 0, 0x166)

// Hi-Potion
void MagicAttachHiPotion(s32 target) {
    MagicSparkleEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSparkles)];

    effect->row = 0x20;
    effect->clut = SPARK_CLUT(1);
    effect->target = target;
    effect->part = 0;
    effect->tpage = SPARK_TPAGE;
}

START_SPARKS(MagicStartHiPotion, MagicAttachHiPotion, GROUP_DELAY(targets), SFX_HI_POTION)
