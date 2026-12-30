//! PSYQ=3.3 CC1=2.6.3
#include "queik.h"
#include "draw_model.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 radius;
    s16 growth;
    s16 target;
    s16 pad12[7];
} HOST_SLOT MagicQuakeEffect;

#define CRATER_RADIUS 600 // of the model, about

extern MagicQuakeEffect g_BattleEffectSlots[];
extern s32 g_MagicCraterModel[];

// A crater that opens in the ground under the target and closes again; the target is hit when it starts to close.
void MagicDrawCrater(void) {
    MagicQuakeEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    PLACE_MODEL(rotation, matrix, scale, effect->pos, (effect->radius << 12) / CRATER_RADIUS);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicCraterModel, 0, 0x80, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 22) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->frame == 14) {
            BattleQueueTargetImpact(effect->target);
        }
        if (effect->frame < 8) {
            effect->radius += effect->growth;
        } else if (effect->frame >= 14) {
            effect->radius -= effect->growth;
        }
        effect->frame++;
    }
}

// The crater of one target, a little wider than the target.
void MagicSpawnCrater(s32 target, s32 caster) {
    MagicQuakeEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawCrater)];

    BattleGetPartPosition(target, FIRST_BONE(target), &effect->pos);
    effect->pos.vy = 0;
    effect->radius = 0;
    effect->growth = g_BattleModels[target].collisionRadius + 224;
    if (effect->growth > MAX_UNIT_RADIUS) {
        effect->growth = MAX_UNIT_RADIUS;
    }
    effect->growth /= 8;
    effect->target = target;
}
