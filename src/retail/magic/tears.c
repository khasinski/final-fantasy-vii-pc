//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"

typedef struct {
    s16 startFrame; // of the attack: the target; of a drop: its first picture
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    s16 scale;
    s16 pad16[5];
} HOST_SLOT MagicTearsEffect;

extern MagicTearsEffect g_BattleEffectSlots[];
extern BattleSpriteDesc g_MagicDrop;

void MagicDrawDrop(void) {
    MagicTearsEffect* effect = CURRENT_EFFECT;

    if (effect->frame < 5) {
        g_MagicDrop.r = g_MagicDrop.g = g_MagicDrop.b = effect->frame * 128 / 5;
    } else {
        PRIM_WORD(g_MagicDrop.r) = FT4_GREY_TRANS;
    }
    BattleSetBillboardMatrix(&effect->pos, effect->scale, 0);
    g_MagicDrop.u = ((effect->frame + effect->startFrame) & 7) * 32;
    g_MagicPrimBuffer = BattleEffectSpriteAdd(&g_MagicDrop, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
        effect->pos.vy += effect->velocity.vy;
        effect->velocity.vy += 0; // falls at a constant speed
        if (effect->pos.vy > 0) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Rain on the target.
void MagicUpdateTarget(void) {
    MagicTearsEffect* effect = CURRENT_EFFECT;
    MagicTearsEffect* drop;
    s32 angle;
    s32 distance;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame < 30) {
        for (i = 0; i < 3; i++) {
            drop = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDrop)];
            angle = rand() & 0xFFF;
            distance = rand() % 1000;
            drop->pos.vx = effect->pos.vx + ((rsin(angle) * distance) >> 12);
            drop->pos.vy = rand() % 100 - 2100;
            drop->pos.vz = effect->pos.vz + ((rcos(angle) * distance) >> 12);
            drop->velocity.vy = 100;
            drop->scale = 0x1000;
            drop->startFrame = rand() & 7;
        }
    } else {
        BattleQueueTargetImpact(effect->startFrame);
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}
