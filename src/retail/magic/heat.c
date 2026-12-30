//! PSYQ=3.3 CC1=2.6.3

#include "heat.h"

#define FLASH_START 12
#define STAGE_BRIGHTEN 28 // changes nothing without HEAT_DARKEN
#define HIT_FRAME 35
#define ATTACK_FRAMES 50

// Starts the orb and the wave, flashes the screen and hits every target.
void MagicUpdateHeat(void) {
    MagicHeatEffect* effect = CURRENT_EFFECT;
    MagicHeatEffect* child;
    s16 i;
    SVECTOR unused[6]; // the original reserves this space

    if (!g_BattlePaused) {
        if (effect->frame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawOrb)];
            child->pos.vx = 0;
            child->pos.vy = -1200;
            child->pos.vz = 0;
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawWave)];
            child->pos.vx = 0;
            child->pos.vy = -1200;
            child->pos.vz = 0;
#ifdef HEAT_DARKEN
            g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
            BattleStartStageFade(0x1000, 16);
#endif
        }
        if (effect->frame == FLASH_START) {
            BattleEffectRegister(MagicDrawFlare);
        }
        if (effect->frame == STAGE_BRIGHTEN) {
            BattleStartStageFade(0, 16);
        }
        if (effect->frame == HIT_FRAME) {
            HIT_TARGETS();
        }
        if (++effect->frame == ATTACK_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicStart(s32 targetMask, s32 caster) {
    MagicHeatEffect* effect;

    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    g_MagicTargets = targetMask;
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateHeat)];
    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_ATTACK], &effect->pos);
    // neither place is used: the wave runs out from the origin
    BattleEntityGetCenter(targetMask, &effect->targetCenter);
#ifdef HEAT_DARKEN
    BattlePlaySoundAtActor(0x164, caster, 0);
#endif
}
