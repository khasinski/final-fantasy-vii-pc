//! PSYQ=3.3 CC1=2.6.3
#include "kujata.h"

#define LIGHTNING_FRAMES (KUJATA_STRIKE_FRAMES + KUJATA_SWAY_FRAMES)

// The bolts keep swaying until the shards inherit their positions and texture coordinates.
void MagicGatherCrystal(void) {
    KujataEffect* slot = CURRENT_EFFECT;
    s32 frame = slot->frame;
    s32 t;
    s32 fade;
    s32 eased;

    if (frame < LIGHTNING_FRAMES) {
        if (!g_BattlePaused) {
            MagicMoveLightningNodes();
        }
        MagicDrawLightningNodes();
    } else {
        frame -= LIGHTNING_FRAMES;
        if (frame < KUJATA_GATHER_FRAMES) {
            if (frame == 0) {
                MagicStartGatheringShards();
            }
            t = (frame << 12) / KUJATA_GATHER_FRAMES;
            eased = MagicEaseCamera(t, 0x3C0);
            fade = t < 0x800 ? 0 : t - 0x800;
            CompMatrix(&g_MagicView, &g_MagicCrystalBase, &g_MagicGatherWork->view);
            g_MagicGatherWork->rot.vx = 0;
            g_MagicGatherWork->rot.vy = t;
            g_MagicGatherWork->rot.vz = 0;
            RotMatrixYXZ(&g_MagicGatherWork->rot, &g_MagicGatherWork->rotMat);
            g_MagicGatherWork->scale.vx = g_MagicGatherWork->scale.vy = g_MagicGatherWork->scale.vz = FP12_ONE;
            ScaleMatrix(&g_MagicGatherWork->rotMat, &g_MagicGatherWork->scale);
            g_BattlePrim = MagicAddGatheringShards(&g_MagicCrystalModel, g_CurrentDb->ot, 12, g_BattlePrim,
                                                   g_MagicShardOrigins, g_MagicShardPlaces, g_MagicShardUvs, eased,
                                                   fade, &g_MagicGatherWork->view, &g_MagicGatherWork->rotMat);
        } else {
            slot->state = EFFECT_DONE;
            return;
        }
    }
    if (!g_BattlePaused) {
        slot->frame++;
    }
}
