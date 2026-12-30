//! PSYQ=3.3 CC1=2.6.3
#include "phoenix.h"
#include "phoenix_work.h"

#define RISE_FRAMES 45

extern RotTransWork* g_MagicModelWork; // in the scratchpad

// The bird's model rises from 1000 to almost 2500 above the ground (up is negative).
void MagicRaiseModel(void) {
    MagicPhoenixEffect* effect = CURRENT_EFFECT;
    s32 frame;

    if (!g_BattlePaused) {
        frame = effect->frame;
        if (frame < RISE_FRAMES) {
            g_MagicModelPos.vy = -(frame * 1500) / RISE_FRAMES - 1000;
        } else {
            effect->startFrame = EFFECT_DONE;
        }
        effect->frame++;
        SetRotMatrix(&g_MagicLocal);
        SetTransMatrix(&g_MagicLocal);
        RotTrans(&g_MagicModelPos, &g_MagicModelWork->pos, &g_MagicModelWork->flag);
        g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vx = g_MagicModelWork->pos.vx;
        g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vy = g_MagicModelWork->pos.vy;
        g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vz = g_MagicModelWork->pos.vz;
    }
}
