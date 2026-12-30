//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"

// Puffs of smoke appear all over the target.
#define PUFF_FRAMES 15
#define PUFFS_PER_FRAME 7

typedef struct {
    s16 startFrame; // of the attack: the target
    s16 frame;
    SVECTOR pos;
    s16 offsetX; // on the screen, from the middle of the target; of the attack: the largest one
    s16 offsetY;
    s16 scale;
    s16 depth;
    s16 pad14[6];
} HOST_SLOT MagicEchoEffect;

extern MagicEchoEffect g_BattleEffectSlots[];
SpriteAnim g_MagicPuffFrames;
extern SpriteRenderDesc g_MagicPuff;

void MagicDrawPuff(void) {
    MagicEchoEffect* effect = CURRENT_EFFECT;
    MATRIX* matrix;

    matrix = BattleSetBillboardMatrix(&effect->pos, effect->scale, effect->depth);
    matrix->t[0] += effect->offsetX;
    matrix->t[1] += effect->offsetY;
    SetTransMatrix(matrix);
    g_MagicPuff.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicPuff, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame >= (u8)g_MagicPuffFrames.frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// More of them towards the middle.
void MagicUpdatePuffs(void) {
    MagicEchoEffect* effect = CURRENT_EFFECT;
    MagicEchoEffect* puff;
    s32 random;
    s32 spread;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame < PUFF_FRAMES) {
        for (i = 0; i < PUFFS_PER_FRAME; i++) {
            puff = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPuff)];
            puff->pos = effect->pos;
            random = rand() & 0x7FF;
            if (random < 0x400) {
                spread = rsin(random) - 0x1000;
            } else {
                spread = 0x1000 - rsin(random);
            }
            puff->offsetX = (effect->offsetX * spread) >> 12;
            random = rand() & 0x7FF;
            if (random < 0x400) {
                spread = rsin(random) - 0x1000;
            } else {
                spread = 0x1000 - rsin(random);
            }
            puff->offsetY = (effect->offsetY * spread) >> 12;
            puff->scale = rand() % 4096 + 0x2000;
            puff->depth = effect->depth;
        }
    } else {
        BattleQueueTargetImpact(effect->startFrame);
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicAttachTarget(s32 target, s32 caster) {
    MagicEchoEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdatePuffs)];

    effect->startFrame = target;
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->pos);
    effect->offsetX = effect->offsetY = (g_BattleModels[target].collisionRadius * 3) >> 1;
    effect->depth = g_BattleModels[target].collisionRadius * -1;
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0x134);
}
