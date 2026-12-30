//! PSYQ=3.3 CC1=2.6.3
#include "tupon.h"

typedef struct {
    SVECTOR rot;
    VECTOR moved;
    MATRIX mat;
} TuponFlipWork;

extern TuponEffect g_BattleEffectSlots[];
extern TuponFlipWork* g_MagicFlipWork;
SVECTOR g_MagicSummonStart; // where the summon stood before the turn

// Turns the whole battlefield over in 10 frames, lets it shake for 10 and turns it back after 100 more. The summon
// is turned the other way, so that it stays upright, and the camera moves with the battlefield.
void MagicFlipWorld(void) {
    TuponEffect* effect = CURRENT_EFFECT;
    s32 frame;
    s32 progress;
    s32 eased;
    s32 shake;

    if (!g_BattlePaused) {
        if (effect->frame == 0) {
            g_MagicSummonStart = g_BattleModels[EFFECT_MODEL_SLOT].rootTrans;
        }
        frame = effect->frame;
        if (frame < 10) {
            progress = ((frame + 1) << 12) / 10;
            // blended with the linear progress like the moves of the camera scripts
            eased = TuponEaseIn(progress, 2);
            progress = (eased * 160 + progress * 96) >> 8;
            g_BattleWorldView.rot.vx = (progress * 0x800) >> 12;
        } else {
            frame -= 10;
            if (frame < 10) {
                progress = 0xFFB - (frame << 12) / 15;
                shake = (progress * 0x20) >> 12;
                g_BattleWorldView.rot.vx = (frame & 1) ? shake + 0x800 : -shake + 0x800;
            } else {
                frame -= 10;
                if (frame < 100) {
                    g_BattleWorldView.rot.vx = 0x800;
                } else {
                    g_BattleWorldView.rot.vx = 0;
                    effect->startFrame = EFFECT_DONE;
                }
            }
        }
    }
    if (g_BattleModels[EFFECT_MODEL_SLOT].parentMatrix == &g_BattleWorldView.m) {
        g_BattleModels[EFFECT_MODEL_SLOT].rootRot.vx = g_MagicFlipWork->rot.vx = -g_BattleWorldView.rot.vx;
        g_MagicFlipWork->rot.vy = g_MagicFlipWork->rot.vz = 0;
        RotMatrixYXZ(&g_MagicFlipWork->rot, &g_MagicFlipWork->mat);
        SetRotMatrix(&g_MagicFlipWork->mat);
        g_MagicFlipWork->rot.vx = g_MagicSummonStart.vx - g_BattleCameraTarget.vx;
        g_MagicFlipWork->rot.vy = g_MagicSummonStart.vy - g_BattleCameraTarget.vy;
        g_MagicFlipWork->rot.vz = g_MagicSummonStart.vz - g_BattleCameraTarget.vz;
        // turns the position itself, not the distance from the camera target worked out above
        ApplyRotMatrix(&g_MagicSummonStart, &g_MagicFlipWork->moved);
        g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vx = g_BattleCameraTarget.vx + g_MagicFlipWork->moved.vx;
        g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vy = g_BattleCameraTarget.vy + g_MagicFlipWork->moved.vy;
        g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vz = g_BattleCameraTarget.vz + g_MagicFlipWork->moved.vz;
    }
    RotMatrixYXZ(&g_BattleWorldView.rot, &g_MagicFlipWork->mat);
    SetRotMatrix(&g_MagicFlipWork->mat);
    ApplyRotMatrix(&g_BattleCameraTarget, &g_MagicFlipWork->moved);
    g_BattleCameraTarget.vx = g_MagicFlipWork->moved.vx;
    g_BattleCameraTarget.vy = g_MagicFlipWork->moved.vy;
    g_BattleCameraTarget.vz = g_MagicFlipWork->moved.vz;
    ApplyRotMatrix(&g_BattleCameraPos, &g_MagicFlipWork->moved);
    g_BattleCameraPos.vx = g_MagicFlipWork->moved.vx;
    g_BattleCameraPos.vy = g_MagicFlipWork->moved.vy;
    g_BattleCameraPos.vz = g_MagicFlipWork->moved.vz;
    if (!g_BattlePaused) {
        effect->frame++;
    }
}
