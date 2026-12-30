//! PSYQ=3.3 CC1=2.6.3
#include "kujata.h"

// The glints that the crystal burst into come together on the ground below it.
void MagicGatherGlints(void) {
    KujataEffect* slot = CURRENT_EFFECT;
    s32 frame = slot->frame;
    s16 t; // how far the glints still are from there

    if (frame < 25) {
        t = 0x1000 - MagicEaseCamera((frame << 12) / 25, -0x180);
    } else {
        slot->state = EFFECT_DONE;
        return;
    }

    CompMatrix(&g_MagicView, &g_MagicCrystalBase, &g_MagicGlintWork->view);
    g_MagicGlintWork->rot.vx = 0;
    g_MagicGlintWork->rot.vy = 0;
    g_MagicGlintWork->rot.vz = 0;
    RotMatrixYXZ(&g_MagicGlintWork->rot, &g_MagicGlintWork->rotMat);
    g_BattlePrim =
        MagicAddGatheringGlints(&g_MagicCrystalModel, g_CurrentDb->ot, 12, g_BattlePrim, g_MagicShardBurst, t,
                                &g_MagicGlintWork->view, &g_MagicGlintWork->rotMat, &g_MagicGatheringGlint);
    if (!g_BattlePaused) {
        slot->frame++;
    }
}
