//! PSYQ=3.3 CC1=2.6.3
#include "smkball.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    s16 x;
    s16 y;
    s16 pad08[12];
} HOST_SLOT MagicSmokeEffect;

extern MagicSmokeEffect g_BattleEffectSlots[];
SpriteAnim g_MagicPuffFrames;
extern SpriteRenderDesc g_MagicPuff;
extern MATRIX g_MagicScreenMatrix;

// Drawn on the screen itself, in front of the battle.
void MagicDrawPuff(void) {
    MagicSmokeEffect* effect = CURRENT_EFFECT;

    g_MagicScreenMatrix.t[0] = effect->x * 4;
    g_MagicScreenMatrix.t[1] = effect->y * 4;
    g_MagicScreenMatrix.t[2] = ReadGeomScreen() * 4;
    SetRotMatrix(&g_MagicScreenMatrix);
    SetTransMatrix(&g_MagicScreenMatrix);
    g_MagicPuff.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicPuff, &g_CurrentDb->otFront[1], 0, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame >= (u8)g_MagicPuffFrames.frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicUpdateSmoke(void) {
    MagicSmokeEffect* effect = CURRENT_EFFECT;
    MagicSmokeEffect* puff;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame < 30) {
        for (i = 0; i < 7; i++) {
            puff = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPuff)];
            puff->x = rand() % VIEW_WIDTH - VIEW_WIDTH / 2;
            puff->y = rand() % VIEW_HEIGHT - 120; // from the top edge: y counts from the middle of the screen
        }
    } else {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}
