//! PSYQ=3.6 CC1=2.6.3
#include "snova.h"

extern SuperNovaFragment g_BattleEffectSlots[];
extern SuperNovaFragment* g_SuperNovaFlight;
extern ModelRenderDesc g_SuperNovaFragmentFlash;
extern s32* g_SuperNovaFragmentFlashMesh;
extern VECTOR g_SuperNovaFragmentScale;
extern ModelRenderDesc g_SuperNovaFragment;
extern s32** g_SuperNovaFragmentMeshes[];

void MagicDrawSuperNovaFragmentFlash(void) {
    SuperNovaFragment* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, effect->scale, -500);
    g_SuperNovaFragmentFlash.model = g_SuperNovaFragmentFlashMesh;
    g_SuperNovaFragmentFlash.color = 0;
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_SuperNovaFragmentFlash, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->scale += (4096 - effect->scale) / 4;
        if (g_SuperNovaFlight->startFrame == 0) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The original reads the rotation through an argument that the loop over the tasks does not give, so it came from the
// first bytes of the memory. The timeline has put a random one in the slot of every fragment.
void MagicDrawSuperNovaFragment(void) {
    SuperNovaFragment* effect = CURRENT_EFFECT;
    SuperNovaFragment* source;
    MATRIX view;

    RotMatrixYXZ(&effect->rotation, &view);
    ScaleMatrix(&view, &g_SuperNovaFragmentScale);
    view.t[0] = effect->pos.vx;
    view.t[1] = effect->pos.vy;
    view.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &view, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_SuperNovaFragment.model = *g_SuperNovaFragmentMeshes[effect->variant];
    g_BattlePrim = BattleModelAddPrims(&g_SuperNovaFragment, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused && ++effect->frame == effect->duration) {
        source = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSuperNovaFragmentFlash)];
        source->pos.vx = effect->pos.vx;
        source->pos.vy = effect->pos.vy;
        source->pos.vz = effect->pos.vz;
        source->scale = 0;
        source->duration = 0;
        effect->startFrame = EFFECT_DONE;
    }
}
