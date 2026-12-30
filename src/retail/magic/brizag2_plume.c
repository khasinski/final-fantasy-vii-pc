//! PSYQ=3.3 CC1=2.6.3
#include "brizag2.h"

extern MagicPlumeEffect g_BattleEffectSlots[];
#define PLUME_MATRIX (&ICE_WORK->matrix)
#define PLUME_SCALE (&ICE_WORK->scale)
#define PLUME_DIRECTION (&ICE_WORK->direction)
#define PLUME_AXIS (&ICE_WORK->axis)

extern VECTOR g_MagicPlumeWay; // where the sprite points: up
extern SpriteRenderDesc g_MagicPlume;

// A plume of vapour that flies on in its direction.
void MagicDrawPlume(void) {
    MagicPlumeEffect* effect = CURRENT_EFFECT;
    s32 speed;

    *PLUME_DIRECTION = effect->direction;
    MagicRotateAboutAxis(MagicGetRotationAxis(&g_MagicPlumeWay, PLUME_DIRECTION, PLUME_AXIS), PLUME_MATRIX, PLUME_AXIS);
    PLUME_MATRIX->t[0] = effect->pos.vx;
    PLUME_MATRIX->t[1] = effect->pos.vy;
    PLUME_MATRIX->t[2] = effect->pos.vz;
    PLUME_SCALE->vx = PLUME_SCALE->vy = PLUME_SCALE->vz = effect->scale;
    ScaleMatrix(PLUME_MATRIX, PLUME_SCALE);
    CompMatrix(&g_BattleWorldView.m, PLUME_MATRIX, PLUME_MATRIX);
    SetRotMatrix(PLUME_MATRIX);
    SetTransMatrix(PLUME_MATRIX);
    g_MagicPlume.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicPlume, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 7) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        speed = effect->speed;
        effect->pos.vx += (speed * PLUME_DIRECTION->vx) >> 12;
        effect->pos.vy += (speed * PLUME_DIRECTION->vy) >> 12;
        effect->pos.vz += (speed * PLUME_DIRECTION->vz) >> 12;
        effect->frame++;
    }
}
