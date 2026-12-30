//! PSYQ=3.6
#include "snova.h"

extern u8 g_SuperNovaBuffer[];
extern u8* g_SuperNovaPages[2];
extern u8* g_SuperNovaWork;
extern u8* g_SuperNovaBanks[2];
extern s16 g_MagicTargets;
extern s16 g_MagicCaster;
extern s16 g_SuperNovaEndState;
extern s16 g_SuperNovaFlags[];
extern MATRIX g_MagicCameraMatrix;
extern SVECTOR g_MagicCameraRotation;

void MagicStart(s32 targets, s32 caster) {
    s16 i;
    u8* pages = g_SuperNovaBuffer + 0x18000;
    g_SuperNovaPages[0] = pages;
    g_SuperNovaPages[1] = pages + 0x4000;
    BattleEffectRegister(MagicFlipPage);
    g_SuperNovaWork = pages - 0x4000;
    g_MagicTargets = targets;
    g_MagicCaster = caster;
    BattleEffectRegister(MagicWaitForSuperNova);
    RotMatrixYXZ(&g_MagicCameraRotation, &g_MagicCameraMatrix);
    g_MagicCameraMatrix.t[0] = g_MagicCameraMatrix.t[1] = g_MagicCameraMatrix.t[2] = 0;
    g_SuperNovaBanks[0] = g_SuperNovaBuffer;
    g_SuperNovaBanks[1] = g_SuperNovaBuffer + 0x20000;
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        g_SuperNovaFlags[i] = g_BattleModels[i].specialFlags;
    }
    g_SuperNovaSkyActive = 0;
    g_SuperNovaEndState = 0;
    g_BattleMenuLocked = 1;
}
