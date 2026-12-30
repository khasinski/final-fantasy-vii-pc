//! PSYQ=3.3 CC1=2.6.3
#include "kujata.h"

// The faces turn into place, stand still for the ice rays, then burst apart along their normals.
// All three phases use this slot's own clock, starting after MagicGatherCrystal.
void MagicDrawCrystal(void) {
    KujataEffect* slot = CURRENT_EFFECT;
    s32 frame;
    s32 t;
    s32 eased;
    s32 fade;

    CompMatrix(&g_MagicView, &g_MagicCrystalBase, &g_MagicCrystalWork->view);
    frame = slot->frame;
    if (frame < KUJATA_ASSEMBLE_FRAMES) {
        t = (frame << 12) / KUJATA_ASSEMBLE_FRAMES;
        eased = FP12_ONE - MagicEaseCamera(t, -0x2FF);
        if (t < 0x800) {
            fade = 0x800 - t;
        } else {
            fade = 0;
        }
        if (t >= 0xC00) {
            g_MagicCrystalWork->rot.vx = g_MagicCrystalWork->rot.vy = g_MagicCrystalWork->rot.vz = 0;
        } else {
            g_MagicCrystalWork->rot.vx = 0;
            g_MagicCrystalWork->rot.vy = 0x800 - (t << 12) / 0xC00;
            g_MagicCrystalWork->rot.vz = 0;
        }
        RotMatrixYXZ(&g_MagicCrystalWork->rot, &g_MagicCrystalWork->rotMat);
        g_MagicCrystalWork->scale.vx = g_MagicCrystalWork->scale.vy = g_MagicCrystalWork->scale.vz = FP12_ONE;
        ScaleMatrix(&g_MagicCrystalWork->rotMat, &g_MagicCrystalWork->scale);
        g_BattlePrim = MagicAddBurstingShards(&g_MagicCrystalModel, g_CurrentDb->ot, 12, g_BattlePrim,
                                              g_MagicShardPlaces, g_MagicShardUvs, eased, fade,
                                              &g_MagicCrystalWork->view, &g_MagicCrystalWork->rotMat);
    } else {
        frame -= KUJATA_ASSEMBLE_FRAMES;
        if (frame < KUJATA_ICE_FRAMES) {
            SetRotMatrix(&g_MagicCrystalWork->view);
            SetTransMatrix(&g_MagicCrystalWork->view);
            g_BattlePrim = BattleModelAddPrims(&g_MagicCrystalModel, g_CurrentDb->ot, 12, g_BattlePrim);
        } else {
            frame -= KUJATA_ICE_FRAMES;
            if (frame < KUJATA_SHATTER_FRAMES) {
                t = (frame << 12) / KUJATA_SHATTER_FRAMES;
                eased = MagicEaseCamera(t, 0x2FF);
                if (t < 0x800) {
                    fade = 0;
                } else {
                    fade = (t - 0x800) * 2;
                }
                g_MagicCrystalWork->rot.vx = t;
                g_MagicCrystalWork->rot.vy = (t * 0x2000) >> 12;
                g_MagicCrystalWork->rot.vz = 0;
                RotMatrixYXZ(&g_MagicCrystalWork->rot, &g_MagicCrystalWork->rotMat);
                g_MagicCrystalWork->scale.vx = g_MagicCrystalWork->scale.vy = g_MagicCrystalWork->scale.vz =
                    FP12_ONE + ((fade * -0x800) >> 12);
                ScaleMatrix(&g_MagicCrystalWork->rotMat, &g_MagicCrystalWork->scale);
                g_BattlePrim =
                    MagicAddGlintingShards(&g_MagicCrystalModel, g_CurrentDb->ot, 12, g_BattlePrim, g_MagicShardBurst,
                                           eased, fade, &g_MagicCrystalWork->view, &g_MagicCrystalWork->rotMat);
            } else {
                slot->state = EFFECT_DONE;
                return;
            }
        }
    }
    if (!g_BattlePaused) {
        slot->frame++;
    }
}
