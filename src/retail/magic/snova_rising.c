//! PSYQ=3.6 CC1=2.6.3
#include "snova.h"

extern SuperNovaObject g_BattleEffectSlots[];
extern SVECTOR g_SuperNovaRisingRotation;
extern VECTOR g_SuperNovaRisingScale;
extern SpriteAnim* g_SuperNovaRisingFrames;
extern SpriteRenderDesc g_SuperNovaRising;

void MagicDrawSuperNovaRising(void) {
    SuperNovaObject* effect = CURRENT_EFFECT;
    MATRIX view;
    s16 level;

    RotMatrix(&g_SuperNovaRisingRotation, &view);
    ScaleMatrix(&view, &g_SuperNovaRisingScale);
    view.t[0] = effect->pos.vx;
    view.t[1] = effect->pos.vy;
    view.t[2] = effect->pos.vz;
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    level = (rsin(effect->frame * 34) * 128) >> 12;
    if (level > 128) {
        level = 128;
    }
    g_SuperNovaRising.frames = g_SuperNovaRisingFrames;
    g_SuperNovaRising.color.r = g_SuperNovaRising.color.g = g_SuperNovaRising.color.b = level;
    g_BattlePrim = BattleSpriteAnimAdd(&g_SuperNovaRising, g_CurrentDb->otStage, 1, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->pos.vy -= 20;
        if (++effect->frame == 60) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
