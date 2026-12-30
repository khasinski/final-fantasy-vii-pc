//! PSYQ=3.3 CC1=2.6.3
#include "saikyo.h"

VECTOR g_MagicBlastScale;
extern ModelRenderDesc g_MagicBlast;
extern s32 g_MagicBlastShell[];
extern s32* g_MagicBlastModels[8];
extern SpriteRenderDesc g_MagicBlastGlow;
s16 g_MagicBlastLevel;

// The blast swells and shakes the camera for its 30 frames. It throws rings in all directions in the first twelve and
// gets darker from frame 16 on.
void MagicDrawBlast(void) {
    MATRIX matrix;
    MATRIX view;
    SVECTOR rotation;
    SVECTOR velocity;
    s32 flag;
    MagicWaveEffect* effect = CURRENT_EFFECT;
    MagicWaveEffect* ring;
    s16 i;

    rotation.vy = rotation.vx = rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    g_MagicBlastScale.vx = g_MagicBlastScale.vy = g_MagicBlastScale.vz = effect->frame << 10;
    ScaleMatrix(&matrix, &g_MagicBlastScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicBlast.model = g_MagicBlastShell;
    g_MagicBlast.flags = MODEL_DEPTH_CUE | MODEL_NO_CULL | MODEL_SEMI_TRANS;
    g_MagicBlast.color = 0x1000 - g_MagicBlastLevel * 128;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBlast, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicBlast.model = g_MagicBlastModels[effect->frame % 8];
    g_MagicBlast.flags = MODEL_NO_CULL | MODEL_SEMI_TRANS;
    g_MagicBlast.color = g_MagicBlastLevel * 8;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBlast, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    BattleSetBillboardMatrix(&effect->pos, 0x2000, 0);
    g_MagicBlastGlow.color.r = g_MagicBlastGlow.color.g = g_MagicBlastGlow.color.b = g_MagicBlastLevel * 8;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBlastGlow, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame < 12) {
            for (i = 0; i < 4; i++) {
                ring = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawRing)];
                ring->pos.vx = effect->pos.vx;
                ring->pos.vy = effect->pos.vy;
                ring->pos.vz = effect->pos.vz;
                velocity.vy = 400;
                velocity.vx = velocity.vz = 0;
                rotation.vx = rand() % 4096;
                rotation.vz = rand() % 4096;
                rotation.vy = 0;
                RotMatrixYXZ(&rotation, &matrix);
                matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
                SetRotMatrix(&matrix);
                SetTransMatrix(&matrix);
                RotTransSV(&velocity, &ring->velocity, &flag);
                ring->kind = rand() % RING_KINDS;
            }
        }
        g_BattleCameraTarget.vy += 32 - (effect->frame % 2) * 64;
        if (effect->frame >= 15) {
            g_MagicBlastLevel--;
        }
        if (++effect->frame == 30) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
