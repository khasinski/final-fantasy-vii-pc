//! PSYQ=3.3 CC1=2.6.3
#include "odin1.h"

extern SVECTOR g_MagicRiderPos;
extern SVECTOR* g_MagicRiderWork; // in the scratchpad

// Odin himself: comes down and forward out of the dark and stands; from frame 180 he is hidden, from 215 he is there
// again, and at 239 he leaves.
void MagicUpdateRider(void) {
    MagicOdinEffect* effect = CURRENT_EFFECT;
    BattleModel* model = &g_BattleModels[EFFECT_MODEL_SLOT];
    BattleEvent* event;
    s32 frame;

    if (g_BattlePaused) {
        return;
    }
    frame = effect->frame;
    if (frame == 0) {
        event = BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_START);
        ApplyMatrixSV(&g_MagicStageMatrix, &g_MagicRiderPos, g_MagicRiderWork);
        event->pos.vx = g_MagicStageMatrix.t[0] + g_MagicRiderWork->vx;
        event->pos.vy = g_MagicStageMatrix.t[1] + g_MagicRiderWork->vy;
        event->pos.vz = g_MagicStageMatrix.t[2] + g_MagicRiderWork->vz;
        event->u.rotY = g_MagicStageRotation.vy + 0x800;
        g_BattleModels[EFFECT_MODEL_SLOT].colorR = g_BattleModels[EFFECT_MODEL_SLOT].colorG =
            g_BattleModels[EFFECT_MODEL_SLOT].colorB = 0;
    }
    if (frame < 30) {
        g_MagicRiderPos.vy += 33;
        g_MagicRiderPos.vz += 100;
        g_BattleModels[EFFECT_MODEL_SLOT].blendAlpha = ((((frame + 1) << 12) / 30 * -0x1000) >> 12) + 0x1000;
    } else {
        frame -= 30;
        if (frame >= 150) {
            frame -= 150;
            if (frame < 35) {
                if (frame == 0) {
                    g_BattleModels[EFFECT_MODEL_SLOT].specialFlags |= BATTLE_MODEL_INACTIVE;
                }
            } else {
                frame -= 35;
                if (frame < 40) {
                    if (frame == 0) {
                        g_BattleModels[EFFECT_MODEL_SLOT].specialFlags &= ~BATTLE_MODEL_INACTIVE;
                    }
                    if (frame == 24) {
                        BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_END);
                        effect->startFrame = EFFECT_DONE;
                    }
                }
            }
        }
    }
    ApplyMatrixSV(&g_MagicStageMatrix, &g_MagicRiderPos, g_MagicRiderWork);
    model->rootTrans.vx = g_MagicStageMatrix.t[0] + g_MagicRiderWork->vx;
    model->rootTrans.vy = g_MagicStageMatrix.t[1] + g_MagicRiderWork->vy;
    model->rootTrans.vz = g_MagicStageMatrix.t[2] + g_MagicRiderWork->vz;
    effect->frame++;
}
