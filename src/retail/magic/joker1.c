//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"
#include "attack_target.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 facing;
    s16 pad0E[9];
} HOST_SLOT MagicJokerEffect;

#define SOUND_FRAME 17
#define LEAVE_FRAME 32
#define HIT_FRAME 36
#define ATTACK_FRAMES 50

extern MagicJokerEffect g_BattleEffectSlots[];

// The effect model appears at the target. Original bug: while the battle is paused on frame 1, SOUND_FRAME or
// LEAVE_FRAME, the event or the sound of that frame comes again and again.
void MagicUpdateJoker(void) {
    MagicJokerEffect* effect = CURRENT_EFFECT;
    BattleEvent* event;

    if (effect->frame == 1) {
        event = BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_START);
        event->pos = effect->pos;
        event->u.rotY = effect->facing;
    } else if (effect->frame == SOUND_FRAME) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0x1A4);
    } else if (effect->frame == LEAVE_FRAME) {
        BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_END);
    }
    if (effect->frame >= ATTACK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->frame == HIT_FRAME) {
            BattleQueueTargetImpact(g_MagicFirstTarget);
        }
        effect->frame++;
    }
}

void MagicBeginJoker(void) {
    MagicJokerEffect* effect = CURRENT_EFFECT;

    effect->startFrame = EFFECT_DONE;
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateJoker)];
    BattleGetPartPosition(g_MagicFirstTarget, g_BattleModels[g_MagicFirstTarget].boneIndices[PART_HEAD], &effect->pos);
    effect->facing = MODEL_ROTATION(g_MagicFirstTarget)->vy;
}

void MagicCardResolve(s32 target, s32 caster) { BattleEffectRegister(MagicBeginJoker); }
