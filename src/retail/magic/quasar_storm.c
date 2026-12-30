//! PSYQ=3.3 CC1=2.6.3
#include "quasar.h"

extern s16 g_MagicStormLevel;
VECTOR g_MagicStormScale;
extern ModelRenderDesc g_MagicStorm;
extern s32* g_MagicStormModels[10];
extern s32 g_MagicStormGlowModel[];
extern s32 g_MagicStormStarModel[];

// Puts the storm at the effect, turned by "rotation".
#define SET_STORM_VIEW()                                                                                               \
    RotMatrixYXZ(&rotation, &matrix);                                                                                  \
    g_MagicStormScale.vx = g_MagicStormScale.vy = g_MagicStormScale.vz = 0x1000;                                       \
    ScaleMatrix(&matrix, &g_MagicStormScale);                                                                          \
    matrix.t[0] = effect->pos.vx;                                                                                      \
    matrix.t[1] = effect->pos.vy;                                                                                      \
    matrix.t[2] = effect->pos.vz;                                                                                      \
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);                                                                  \
    SetRotMatrix(&view);                                                                                               \
    SetTransMatrix(&view)

// Red balls and rocks fly from the turning storm towards the targets.
void MagicDrawStorm(void) {
    SVECTOR rotation;
    SVECTOR offset;
    MATRIX view;
    MATRIX matrix;
    s32 flag;
    MagicQuasarEffect* effect = CURRENT_EFFECT;
    MagicQuasarEffect* child;

    rotation.vx = rotation.vy = rotation.vz = 0;
    SET_STORM_VIEW();
    g_MagicStorm.flags = MODEL_SEMI_TRANS;
    g_MagicStorm.color = g_MagicStormLevel << 4;
    g_MagicStorm.model = g_MagicStormModels[effect->frame % 10];
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicStorm, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    rotation.vx = 0;
    rotation.vy = effect->frame << 9;
    rotation.vz = effect->frame << 8;
    SET_STORM_VIEW();
    g_MagicStorm.model = g_MagicStormGlowModel;
    g_MagicStorm.color = (rand() % 64 + 64) * g_MagicStormLevel / 8;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicStorm, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    rotation.vx = 0;
    rotation.vy = effect->frame << 6;
    rotation.vz = effect->frame << 6;
    SET_STORM_VIEW();
    SetFarColor(0, 0, 0);
    g_MagicStorm.color = 0x1000 - g_MagicStormLevel * 0x200;
    g_MagicStorm.flags = MODEL_DEPTH_CUE;
    g_MagicStorm.model = g_MagicStormStarModel;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicStorm, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame < 8) {
            g_MagicStormLevel++;
        }
        if (effect->frame >= 43) {
            g_MagicStormLevel--;
        }
        if (effect->frame % 2 == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBall)];
            child->pos.vx = effect->pos.vx;
            child->pos.vy = effect->pos.vy;
            child->pos.vz = effect->pos.vz;
            child->scale = rand() % 0x800 + 0x800;
            rotation.vx = rand() % 1024 - 512;
            rotation.vy = rand() % 1024 - 512;
            rotation.vz = 0;
            RotMatrix(&rotation, &matrix);
            MulMatrix(&matrix, &g_MagicDirection);
            matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            offset.vx = 0;
            offset.vy = 0;
            offset.vz = g_MagicDistance / 15;
            RotTransSV(&offset, &child->velocity, &flag);
        }
        if (effect->frame % 3 == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRock)];
            child->pos.vx = effect->pos.vx;
            child->pos.vy = effect->pos.vy;
            child->pos.vz = effect->pos.vz;
            child->kind = rand() % 6;
            child->scale = 0x800;
            rotation.vx = rand() % 512 - 256;
            rotation.vy = rand() % 512 - 256;
            rotation.vz = 0;
            RotMatrix(&rotation, &matrix);
            MulMatrix(&matrix, &g_MagicDirection);
            matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            offset.vx = 0;
            offset.vy = 0;
            offset.vz = g_MagicDistance / 15;
            RotTransSV(&offset, &child->velocity, &flag);
        }
        if (++effect->frame == 50) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
