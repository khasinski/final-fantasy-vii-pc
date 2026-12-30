//! PSYQ=3.6 CC1=2.6.3
#include "snova.h"

extern SuperNovaObject g_BattleEffectSlots[];
extern ModelRenderDesc g_SuperNovaImpact;
extern s32** g_SuperNovaImpactMeshes[];
extern ModelRenderDesc g_SuperNovaBurst;
extern s32* g_SuperNovaBurstMesh;
extern ModelRenderDesc g_SuperNovaWave;
extern s32* g_SuperNovaWaveMesh;
extern SVECTOR g_SuperNovaWaveRotation;

void MagicDrawSuperNovaImpact(void) {
    SuperNovaObject* effect = CURRENT_EFFECT;

    if (effect->frame == 1) {
        g_BattlePrim = BattleAddScreenFlash(255, 255, 255);
    } else {
        BattleSetBillboardMatrix(&effect->pos, 0x7F00, 0);
        g_SuperNovaImpact.model = *g_SuperNovaImpactMeshes[effect->frame];
        g_SuperNovaImpact.color = effect->frame == 4 ? 4096 : 0;
        g_BattlePrim = BattleModelAddPrims(&g_SuperNovaImpact, &g_CurrentDb->otFront[1], 3, g_BattlePrim);
    }
    if (!g_BattlePaused && ++effect->frame == 6) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicDrawSuperNovaBurst(void) {
    SuperNovaObject* effect = CURRENT_EFFECT;
    s16 scale = rsin(effect->frame * 128) * 3;

    BattleSetBillboardMatrix(&effect->pos, scale, -1000);
    g_SuperNovaBurst.color = 0;
    g_SuperNovaBurst.model = g_SuperNovaBurstMesh;
    g_BattlePrim = BattleModelAddPrims(&g_SuperNovaBurst, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused && ++effect->frame == 8) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicDrawSuperNovaWave(void) {
    SuperNovaObject* effect = CURRENT_EFFECT;
    VECTOR scale;

    scale.vx = (rsin(effect->frame * 128) * 4096) >> 12;
    scale.vy = (rcos(effect->frame * 128) * 32) >> 12;
    scale.vz = 0;
    MagicSetViewScale(&effect->pos, &g_SuperNovaWaveRotation, &scale, -1000);
    g_SuperNovaWave.color = 0;
    g_SuperNovaWave.model = g_SuperNovaWaveMesh;
    g_BattlePrim = BattleModelAddPrims(&g_SuperNovaWave, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused && ++effect->frame == 8) {
        effect->startFrame = EFFECT_DONE;
    }
}
