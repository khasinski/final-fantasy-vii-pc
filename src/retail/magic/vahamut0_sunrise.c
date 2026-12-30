//! PSYQ=3.3 CC1=2.6.3
#include "vahamut0.h"

// The light on the edge of the planet. It moves up and to the left for 30 frames and stays there for 80.
void MagicDrawCrescent(void) {
    Vahamut0Effect* effect = CURRENT_EFFECT;
    MATRIX* mat = MagicSetSpriteMatrix(&g_MagicCrescentPos, 0x2800, 0);
    s32 frame = effect->frame;
    s32 t;

    if (frame < 30) {
        t = MagicEaseCamera((frame << 12) / 30, 0x180);
        mat->t[0] += -400 + (-(t * 500) >> 12);
        mat->t[1] += -500 + (-(t * 700) >> 12);
    } else {
        frame -= 30;
        if (frame < 80) {
            mat->t[0] -= 900;
            mat->t[1] -= 1200;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }

    SetRotMatrix(mat);
    SetTransMatrix(mat);
    g_BattlePrim = BattleModelAddPrims(&g_MagicCrescentModel, &g_CurrentDb->ot[0xFFC], 0, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// The same for the glow of the sun behind the lens flares: 60 frames and 44
void MagicDrawSunGlow(void) {
    Vahamut0Effect* effect = CURRENT_EFFECT;
    MATRIX* mat = MagicSetSpriteMatrix(&g_MagicSunGlowPos, 0x3000, 0);
    s32 frame = effect->frame;
    s32 t;

    if (frame < 60) {
        t = MagicEaseCamera((frame << 12) / 60, 0x180);
        mat->t[0] += -1200 + (-(t * 1250) >> 12);
        mat->t[1] += -3000 + (-(t * 1500) >> 12);
    } else {
        frame -= 60;
        if (frame < 44) {
            mat->t[0] -= 2450;
            mat->t[1] -= 4500;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }

    SetRotMatrix(mat);
    SetTransMatrix(mat);
    g_BattlePrim = BattleModelAddPrims(&g_MagicSunGlowModel, &g_CurrentDb->ot[0xFFC], 0, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// The lens flares. They spread down and to the right from a place up and to the left of the middle of the scene, and
// fade.
void MagicDrawLensFlares(void) {
    Vahamut0Effect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 fade;
    s32 spread;
    s32 dirX;
    s32 dirY;
    MATRIX* mat;
    s32 offset;
    s32 i;

    if (frame < 3) {
        fade = 0;
        spread = (frame << 12) / 3;
    } else {
        frame -= 3;
        if (frame < 22) {
            spread = 0x1000;
            fade = (frame << 12) / 22;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }

    SetFarColor(0, 0, 0);
    DpqColor(&g_MagicLensFlareColor, fade, &g_MagicLensFlareSprite.color);
    mat = MagicSetSpriteMatrix(&g_MagicLensFlarePos, 0x2000, 0);
    g_MagicLensFlareWork->t[2] = mat->t[2];
    dirX = rsin(0x280);
    dirY = rcos(0x280);
    for (i = 0; i < 5; i++) {
        offset = mat->t[0];
        offset += -1700 + ((((g_MagicLensFlares[i].distance * dirX) >> 12) * spread) >> 12);
        g_MagicLensFlareWork->t[0] = offset;
        offset = mat->t[1];
        offset += -4500 + ((((g_MagicLensFlares[i].distance * dirY) >> 12) * spread) >> 12);
        g_MagicLensFlareWork->t[1] = offset;
        SetTransMatrix(g_MagicLensFlareWork);
        g_MagicLensFlareSprite.frames = g_MagicLensFlareAnims[g_MagicLensFlares[i].anim - 1];
        g_BattlePrim = BattleSpriteAnimAdd(&g_MagicLensFlareSprite, &g_CurrentDb->otFront[1], 0, g_BattlePrim);
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// The sun comes up behind the planet: starts the light on its edge, the glow and the lens flares one after another.
void MagicSpawnSunrise(void) {
    Vahamut0Effect* effect = CURRENT_EFFECT;

    if (!g_BattlePaused) {
        if (effect->frame == 0) {
            BattleEffectRegister(MagicDrawCrescent);
            g_MagicSunriseStage++;
        }
        if (effect->frame == 6) {
            BattleEffectRegister(MagicDrawSunGlow);
            g_MagicSunriseStage++;
        }
        if (effect->frame == 23) {
            BattleEffectRegister(MagicDrawLensFlares);
            g_MagicSunriseStage++;
        }
        if (g_MagicSunriseStage >= 3) {
            effect->startFrame = EFFECT_DONE;
        }
        effect->frame++;
    }
}
