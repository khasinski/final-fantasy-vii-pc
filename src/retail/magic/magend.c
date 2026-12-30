//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"

#define MAGEND_FRAMES 56

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    s16 pad14[4];
    s16 target;
    s16 caster;
} HOST_SLOT MagicMagendEffect;

extern MagicMagendEffect g_BattleEffectSlots[];
extern s16 g_MagicDone;
extern SpriteRenderDesc g_MagicDrop;
extern SVECTOR g_MagicDropSpeed;

// A small ball of light: rises, falls to the ground, and goes at the latest when the effect is over.
void MagicDrawDrop(void) {
    MagicMagendEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x200, 0);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicDrop, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->velocity.vy += 3;
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (effect->pos.vy > 0 || g_MagicDone == 1) {
            effect->startFrame = EFFECT_DONE;
        }
        effect->frame++;
    }
}

// A drop flies up from the caster in every frame, always towards +Z, wherever the target is.
void MagicUpdateDrops(void) {
    MagicMagendEffect* effect = CURRENT_EFFECT;
    MagicMagendEffect* child;
    SVECTOR rotation;
    MATRIX matrix;
    s32 flag;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame < MAGEND_FRAMES) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDrop)];
        BattleGetPartPosition(effect->caster, FIRST_BONE(effect->caster), &child->pos);
        child->pos.vx += rand() % 200 - 100;
        child->pos.vy += rand() % 200 - 100;
        child->pos.vz += rand() % 200 - 100;
        rotation.vx = rand() % 500 + 350;
        rotation.vy = rand() % 500 - 250;
        rotation.vz = 0;
        RotMatrixYXZ(&rotation, &matrix);
        matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        RotTransSV(&g_MagicDropSpeed, &child->velocity, &flag);
    }
    if (++effect->frame == MAGEND_FRAMES) {
        BattleQueueTargetImpact(effect->target);
        g_MagicDone = 1;
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicAttachTarget(s32 target, s32 caster) {
    MagicMagendEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateDrops)];

    effect->target = target;
    effect->caster = caster;
}
