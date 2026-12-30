//! PSYQ=3.3 CC1=2.6.3
#include "sekika.h"

// The animation is set while the effect runs; on the disc the pointer is empty.
extern SpriteRenderDesc g_MagicBeamImpact;

// Defined in sekika_impact_table.c.
extern const SpriteAnimPair g_MagicBeamImpactAnims; // a flash, then a cloud that fades

// The spark at the end of a beam plays two animations, one after the other.
void MagicDrawImpact(void) {
    SpriteAnimPair table = g_MagicBeamImpactAnims;
    MagicStoneEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x2400, 0);
    g_MagicBeamImpact.frames = table.anims[effect->type];
    g_MagicBeamImpact.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBeamImpact, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame >= table.anims[effect->type]->frameCount) {
            if (effect->type == 0) {
                effect->type = 1;
                effect->frame = 0;
            } else {
                effect->startFrame = EFFECT_DONE;
            }
        }
    }
}
