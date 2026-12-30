//! PSYQ=3.3 CC1=2.6.3
#include "phoenix.h"
#include "phoenix_work.h"

extern SVECTOR g_MagicLightAngles;
extern MagicWork* g_MagicLightWork;
SpriteRenderDesc g_MagicLight;

// A soft round light that flies along the tunnel of fire.
void MagicDrawLight(void) {
    MagicPhoenixEffect* effect = CURRENT_EFFECT;

    RotMatrixYXZ(&g_MagicLightAngles, &g_MagicLightWork->matrix);
    g_MagicLightWork->matrix.t[0] = 0;
    g_MagicLightWork->matrix.t[1] = -3000;
    g_MagicLightWork->matrix.t[2] = 0;
    SetRotMatrix(&g_MagicLightWork->matrix);
    SetTransMatrix(&g_MagicLightWork->matrix);
    RotTrans(&effect->pos, &g_MagicLightWork->world, &g_MagicLightWork->flag);
    g_MagicLightWork->point.vx = g_MagicLightWork->world.vx;
    g_MagicLightWork->point.vy = g_MagicLightWork->world.vy;
    g_MagicLightWork->point.vz = g_MagicLightWork->world.vz;
    MagicSetSpriteMatrix(&g_MagicLightWork->point, effect->scale, 0);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicLight, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame >= 30) {
            effect->startFrame = EFFECT_DONE;
        }
        effect->pos.vz += effect->velocity.vz;
    }
}

// Two a frame, from a ring as wide as the tunnel.
void MagicAddLights(void) {
    MagicPhoenixEffect* effect = CURRENT_EFFECT;
    MagicPhoenixEffect* light;
    s32 rate;
    s32 angle;

    if (!g_BattlePaused) {
        for (rate = WITH_FRACTION(2 * ONE_PIECE, effect->frame); rate >= ONE_PIECE; rate -= ONE_PIECE) {
            light = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawLight)];
            angle = rand() & 0xFFF;
            light->pos.vx = rsin(angle) * 1800 >> 12;
            light->pos.vy = rcos(angle) * 1800 >> 12;
            light->pos.vz = 0;
            light->velocity.vz = rand() % 200 + 300;
            light->scale = rand() % 8192 + 4096;
        }
        effect->frame++;
        if (effect->frame >= 35) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
