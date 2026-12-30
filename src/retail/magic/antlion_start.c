//! PSYQ=3.5
#include "antlion.h"

#define START_DELAY 5 // for the camera

extern AntlionEffect g_BattleEffectSlots[];

// The ground works on the whole party, but only the targets are lost.
void MagicRegisterTarget(s32 index, s32 arg) {
    AntlionEffect* effect;
    u8 flags = g_BattleModels[index].specialFlags;

    if ((flags & BATTLE_MODEL_LOADED) && !(flags & BATTLE_MODEL_HIDDEN) && !(flags & BATTLE_MODEL_INACTIVE)) {
        if ((g_MagicTargetMask >> index) & 1) {
            effect = &g_BattleEffectSlots[BattleEffectRegister(MagicSwallowTarget)];
        } else {
            effect = &g_BattleEffectSlots[BattleEffectRegister(MagicSinkBystander)];
        }
        effect->startFrame = index;
    }
}

// Starts everything at once, and lets go of the menu when the pit is closed.
void MagicUpdateAntlion(void) {
    AntlionEffect* effect = CURRENT_EFFECT;
    s32 frame;

    CompMatrix(&g_BattleWorldView.m, &g_MagicPlace, &g_MagicView);
    if (!g_BattlePaused) {
        frame = effect->frame;
        if (frame >= START_DELAY) {
            frame -= START_DELAY;
            if (frame < PIT_OPEN_FRAMES) {
                if (frame == 0) {
                    BattleEffectRegister(MagicUpdatePit);
                    BattleEffectRegister(MagicUpdateVortex);
                    BattleEffectRegister(MagicDrawPitEffect);
                    MagicAnimationRegister(PARTY_TEAM_MASK, 0, 0, MagicRegisterTarget);
                    BattleEffectRegister(MagicSpawnSandParticles);
                    BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x105, 0x17F, 0x27E);
                }
            } else {
                frame -= PIT_OPEN_FRAMES;
                if (frame >= PIT_STAY_FRAMES) {
                    frame -= PIT_STAY_FRAMES;
                    if (frame >= PIT_CLOSE_FRAMES) {
                        g_BattleMenuLocked = 0;
                        effect->startFrame = EFFECT_DONE;
                        BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, SFX_NULL, SFX_NULL, SFX_NULL);
                    }
                }
            }
        }
        effect->frame++;
    }
}

void MagicStartAntlion(s32 targetMask, s32 caster) {
    SVECTOR unused; // the original reserves this space
    s32 angle;      // the original draws this random angle and never uses it

    BattleSetLoadTimToVram(g_MagicTimData, 0, 0, 0);
    g_MagicTargetMask = targetMask;
    g_MagicPlace.t[2] = -2000;
    RotMatrixYXZ(&g_MagicPlaceAngle, &g_MagicPlace);
    angle = rand() % 0x1000;
    MagicSpawnCamera(g_MagicCameraScript, &g_MagicPlace, caster);
    BattleEffectRegister(MagicUpdateAntlion);
    g_BattleMenuLocked = 1;
}
