//! PSYQ=3.6 CC1=2.6.3
#include "snova.h"

extern EffectSlot g_BattleEffectSlots[];
extern ModelRenderDesc g_SuperNovaSpinningModel;
extern SVECTOR g_SuperNovaSpinRotation;
extern VECTOR g_SuperNovaSpinScale;
extern s32* g_SuperNovaSpinMesh;
extern SpriteRenderDesc g_SuperNovaPair;
extern SpriteAnim* g_SuperNovaPairFrames;
extern VECTOR g_SuperNovaPairScale;
extern SpriteRenderDesc g_SuperNovaLayer;
extern SpriteAnim* g_SuperNovaLayerFrames;
extern SVECTOR g_SuperNovaLayerRotation;
extern VECTOR g_SuperNovaLayerScale;

static inline s16 SpinBrightness(s16 frame) {
    s16 fade = frame - 60;
    if (fade >= 0) {
        return rcos(fade * 102) >> 5;
    }
    return 128;
}

void MagicDrawSuperNovaSpin(void) {
    EffectSlot* effect = CURRENT_EFFECT;
    MATRIX view;
    s32 ox;
    s32 oy;
    s16 level = SpinBrightness(effect->frame);

    ReadGeomOffset(&ox, &oy);
    SetGeomOffset(160, 90);
    g_SuperNovaSpinRotation.vz = effect->frame * 4;
    RotMatrix(&g_SuperNovaSpinRotation, &view);
    ScaleMatrix(&view, &g_SuperNovaSpinScale);
    view.t[0] = 0;
    view.t[1] = 0;
    view.t[2] = 4000;
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_SuperNovaSpinningModel.model = g_SuperNovaSpinMesh;
    g_SuperNovaSpinningModel.color = level;
    g_BattlePrim = BattleModelAddPrims(&g_SuperNovaSpinningModel, g_CurrentDb->ot, 12, g_BattlePrim);
    SetGeomOffset(ox, oy);
    if (!g_BattlePaused && ++effect->frame == 70) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicDrawSuperNovaPair(void) {
    EffectSlot* effect = CURRENT_EFFECT;
    MATRIX view;
    SVECTOR rotation;
    s32 ox;
    s32 oy;
    s16 level = SpinBrightness(effect->frame);

    ReadGeomOffset(&ox, &oy);
    SetGeomOffset(160, 90);
    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = effect->frame * 8;
    RotMatrix(&rotation, &view);
    ScaleMatrix(&view, &g_SuperNovaPairScale);
    view.t[0] = 0;
    view.t[1] = 0;
    view.t[2] = 6000;
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_SuperNovaPair.frames = g_SuperNovaPairFrames;
    g_BattlePrim = BattleSpriteAnimAdd(&g_SuperNovaPair, g_CurrentDb->otStage, 1, g_BattlePrim);

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = -effect->frame * 8;
    RotMatrix(&rotation, &view);
    ScaleMatrix(&view, &g_SuperNovaPairScale);
    view.t[0] = 0;
    view.t[1] = 0;
    view.t[2] = 6000;
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    // Only the second sprite receives the new brightness this frame.
    g_SuperNovaPair.color.r = g_SuperNovaPair.color.g = g_SuperNovaPair.color.b = level;
    g_BattlePrim = BattleSpriteAnimAdd(&g_SuperNovaPair, g_CurrentDb->otStage, 1, g_BattlePrim);
    SetGeomOffset(ox, oy);
    if (!g_BattlePaused && ++effect->frame == 70) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicDrawSuperNovaLayer(void) {
    EffectSlot* effect = CURRENT_EFFECT;
    MATRIX view;
    s32 ox;
    s32 oy;
    s16 level = SpinBrightness(effect->frame);

    ReadGeomOffset(&ox, &oy);
    SetGeomOffset(160, 90);
    RotMatrix(&g_SuperNovaLayerRotation, &view);
    ScaleMatrix(&view, &g_SuperNovaLayerScale);
    view.t[0] = 0;
    view.t[1] = 0;
    view.t[2] = 6000;
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_SuperNovaLayer.frames = g_SuperNovaLayerFrames;
    g_SuperNovaLayer.color.r = g_SuperNovaLayer.color.g = g_SuperNovaLayer.color.b = level;
    g_BattlePrim = BattleSpriteAnimAdd(&g_SuperNovaLayer, g_CurrentDb->otStage, 1, g_BattlePrim);
    SetGeomOffset(ox, oy);
    if (!g_BattlePaused && ++effect->frame == 70) {
        effect->startFrame = EFFECT_DONE;
    }
}
