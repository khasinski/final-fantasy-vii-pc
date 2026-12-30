//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"
#include "attack_target.h"
#include "effect_data.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 angle; // of the caster
    s16 pad0E[2];
    s16 target; // of the task that spawns the sparkles, like the next two: see MagicSparkleEffect
    s16 part;
    s16 tpage;
    s16 pad18[4];
} HOST_SLOT MagicDanceEffect;

#define APPEAR_FRAME 6
#define TURN_FRAME 36
#define LEAVE_FRAME 50

extern MagicDanceEffect g_BattleEffectSlots[];
s32 g_MagicTargets;

void MagicUpdateMixedSparkles(void);

void MagicSpawnSparkles(s16 target, s16 caster) {
    MagicDanceEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateMixedSparkles)];

    effect->target = target;
    effect->part = 0;
    effect->tpage = PAGE(1, 640, 256);
}

void MagicStartSparkles(s32 targets, s32 caster) {
    MagicAnimationRegister(targets, caster, BattleCountSetBits(targets) >= 5 ? 10 : 0, (void (*)())MagicSpawnSparkles);
    BattleAkaoCommand(AKAO_PLAY_SLOT1, BattleEntityGetStereoPan(targets), SFX_CURA);
}

// The moogle: it appears face to face with the caster, turns around after its second step and leaves with the last.
void MagicUpdateDancer(void) {
    MagicDanceEffect* effect;
    BattleEvent* event;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->frame == APPEAR_FRAME) {
        event = BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_START);
        event->pos = effect->pos;
        event->u.rotY = effect->angle + 0x800;
    }
    // its steps
    if (effect->frame == 21 || effect->frame == 29 || effect->frame == 37 || effect->frame == 44 ||
        effect->frame == 50) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0x263);
    }
    if (effect->frame == TURN_FRAME) {
        g_BattleModels[EFFECT_MODEL_SLOT].rootRot.vy += 0x800;
    }
    if (effect->frame == LEAVE_FRAME) {
        BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_END);
        effect->startFrame = EFFECT_DONE;
    }
    if (effect->frame == LEAVE_FRAME - 2) {
        MagicStartSparkles(g_MagicTargets, g_MagicCaster);
    }
    effect->frame++;
}

void MagicBeginAnimation(void) {
    MagicDanceEffect* effect = CURRENT_EFFECT;

    effect->startFrame = EFFECT_DONE;
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateDancer)];
    BattleEntityGetCenter(g_MagicTargets, &effect->pos);
    effect->angle = g_BattleModels[g_MagicCaster].rootRot.vy;
    if (effect->angle == 0x800) {
        effect->pos.vz += 900;
    } else {
        effect->pos.vz -= 900;
    }
}

void MagicStart(s32 targets, s32 caster) {
    START_PAGE_TASK();
    BattleEffectRegister(MagicBeginAnimation);
    g_MagicTargets = targets;
    g_MagicCaster = caster;
}
