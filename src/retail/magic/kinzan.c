//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"

#define COIN_FRAMES 30
#define COINS_PER_FRAME 3
#define COINS_END 38
#define FLASH_RISE 16 // frames
#define FLASH_FALL 55 // from this frame on
#define HIT_FRAME 60
#define ATTACK_FRAMES 70
#ifdef RETAIL_JP
#define COIN_SPIN 0x200
#else
#define COIN_SPIN 0x100
#endif

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    s16 angle;
    s16 picture;
    s16 target;
    s16 pad1A[3];
} HOST_SLOT MagicCoinEffect;

extern MagicCoinEffect g_BattleEffectSlots[];
extern SpriteRenderDesc g_MagicCoin;
s16 g_MagicFlashLevel;
SVECTOR g_MagicPathStart;

// Turns about itself and bounces off the ground.
void MagicDrawCoin(void) {
    MagicCoinEffect* effect = CURRENT_EFFECT;
    MATRIX turn;
    MATRIX matrix;
    SVECTOR rotation;
    s32 flag;
    s16 level;
    s16 i;

    for (i = 0; i < 3; i++) {
        matrix.m[0][i] = matrix.m[1][i] = matrix.m[2][i] = 0;
    }
    if (effect->frame < COIN_FRAMES - 8) {
        level = 8;
    } else {
        level = COIN_FRAMES - effect->frame;
    }
#ifdef RETAIL_JP
    rotation.vx = rotation.vy = 0;
    rotation.vz = effect->angle;
#else
    rotation.vx = effect->angle;
    rotation.vy = effect->angle >> 1; // the original forgets vz
#endif
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->pos, (VECTOR*)matrix.t, &flag);
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = 0x1000;
    RotMatrixYXZ(&rotation, &turn);
    MulMatrix(&matrix, &turn);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    g_MagicCoin.frameIndex = effect->picture;
    g_MagicCoin.color.r = g_MagicCoin.color.g = g_MagicCoin.color.b = level << 4;
    g_MagicCoin.color.cd = level == 8 ? PRIM_POLY_FT4 : PRIM_POLY_FT4 | PRIM_TRANS;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicCoin, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (effect->pos.vy > 0) {
            effect->pos.vy = 0;
            effect->velocity.vy *= -1;
        }
        effect->velocity.vy += 20;
        effect->angle += COIN_SPIN;
        if (++effect->frame == COIN_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Coins pour out of the caster while a golden light flickers, which stays longer than they.
void MagicUpdatePath(void) {
    MagicCoinEffect* effect = CURRENT_EFFECT;
    MagicCoinEffect* coin;
    s16 level;
    s16 angle;
    s16 speed;
    s16 i;

    level = (g_MagicFlashLevel * (effect->frame % 2 + 3)) >> 2;
    g_BattlePrim = BattleAddScreenFlash(level, level, level >> 1);
    if (g_BattlePaused) {
        return;
    }
    if (effect->frame < FLASH_RISE) {
        g_MagicFlashLevel += 4;
    }
    if (effect->frame >= FLASH_FALL) {
        g_MagicFlashLevel -= 4;
    }
    if (effect->frame < COINS_END) {
        for (i = 0; i < COINS_PER_FRAME; i++) {
            coin = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawCoin)];
            coin->pos.vx = g_MagicPathStart.vx;
            coin->pos.vy = g_MagicPathStart.vy;
            coin->pos.vz = g_MagicPathStart.vz;
            angle = rand() % 4096;
            speed = rand() % 200;
            coin->velocity.vx = (rsin(angle) * speed) >> 12;
            coin->velocity.vz = (rcos(angle) * speed) >> 12;
            coin->velocity.vy = -200 - rand() % 200;
            coin->picture = rand() % 4;
            coin->angle = rand() % 4096;
        }
    }
    if (effect->frame == HIT_FRAME) {
        BattleQueueTargetImpact(effect->target);
    }
    if (++effect->frame == ATTACK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}
