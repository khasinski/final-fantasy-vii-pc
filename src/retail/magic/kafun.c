//! PSYQ=3.3 CC1=2.6.3
#include "kafun.h"

extern MATRIX g_MagicIdentity;
extern SpriteRenderDesc g_MagicMist;

// Drawn in front of the camera, not in the world.
void MagicDrawMist(void) {
    VECTOR scale;
    MATRIX matrix = g_MagicIdentity;
    MagicBeamEffect* effect = CURRENT_EFFECT;

    scale.vx = scale.vy = scale.vz = effect->length; // uniform mist scale
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    g_MagicMist.color.r = g_MagicMist.color.g = g_MagicMist.color.b = effect->look * 12;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicMist, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->angle; // 2D drift step
        effect->pos.vy += effect->angle;
        if (effect->frame < CLOUD_FADE_IN) {
            effect->look++;
        }
        if (effect->frame >= CLOUD_FADE_OUT) {
            effect->look--;
        }
        if (++effect->frame == CLOUD_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
