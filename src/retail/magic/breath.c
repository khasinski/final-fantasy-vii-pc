//! PSYQ=3.3 CC1=2.6.3

#include "breath.h"
#include "play_sound.h"

#define BREATH_FRAMES 32
#define FLIGHT_FRAMES 24 // of a puff to the target
#define CLOUDS_FRAME 41
#define CLOUDS_END 48
#define HIT_FRAME 50
#define ATTACK_FRAMES 60

// Blows a puff in every frame. The stream swings once to both sides along a line that is tilted by 45 degrees.
void MagicUpdateBreath(void) {
    MagicBreathEffect* effect = CURRENT_EFFECT;
    MagicBreathEffect* puff;
    SVECTOR rotation;
    SVECTOR forward;
    MATRIX direction;
#ifdef RETAIL_JP
    s32 flag;
#endif

    if (!g_BattlePaused) {
        puff = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPuff)];
        puff->pos.vx = effect->pos.vx;
        puff->pos.vy = effect->pos.vy;
        puff->pos.vz = effect->pos.vz;
        puff->shape = effect->frame >> 1;
        forward.vx = 0;
        forward.vy = 0;
        forward.vz = effect->speed;
        rotation.vx = 0;
        rotation.vy = -rsin(effect->frame * 136) / 16;
        rotation.vz = 0x200;
        RotMatrixZYX(&rotation, &direction);
        RotMatrixY(effect->heading, &direction);
#ifdef RETAIL_JP
        direction.t[0] = direction.t[1] = direction.t[2] = 0;
        SetRotMatrix(&direction);
        SetTransMatrix(&direction);
        RotTransSV(&forward, &puff->velocity, &flag);
#else
        ApplyMatrixSV(&direction, &forward, &puff->velocity);
#endif
        if (++effect->frame == BREATH_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Breathe at the target. While the puffs arrive, two clouds a frame: one on an upright circle around it, one at random.
void MagicUpdatePath(void) {
    MagicBreathEffect* effect = CURRENT_EFFECT;
    MagicBreathEffect* child;
    SVECTOR rotation; // unused, like `matrix`: left over, MagicUpdatePath in mizu.c turns its drops by them
    SVECTOR distance;
    MATRIX matrix;
    s16 angle;

    if (!g_BattlePaused) {
        if (effect->frame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateBreath)];
            child->heading = ratan2(effect->velocity.vx - effect->pos.vx, effect->velocity.vz - effect->pos.vz);
            child->pos.vx = effect->pos.vx;
            child->pos.vy = effect->pos.vy;
            child->pos.vz = effect->pos.vz;
            distance.vx = effect->velocity.vx - child->pos.vx;
            distance.vz = effect->velocity.vz - child->pos.vz;
            child->speed = SquareRoot0(distance.vx * distance.vx + distance.vz * distance.vz) / FLIGHT_FRAMES;
        }
        if (effect->frame == HIT_FRAME) {
            BattleQueueTargetImpact(effect->target);
            PLAY_SOUND(AKAO_PLAY_SLOT1, AKAO_PAN_CENTER, 0x95);
        }
        if (effect->frame >= CLOUDS_FRAME && effect->frame < CLOUDS_END) {
            angle = effect->frame * 512 - (CLOUDS_FRAME + 1) * 512;
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawCloud)];
            BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->pos);
            child->pos.vx += (rcos(angle) * 800) >> 12;
            child->pos.vy += (rsin(angle) * 800) >> 12;
            child->shape = 1;
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawCloud)];
            BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->pos);
            child->pos.vx += rand() % 600 - 300;
            child->pos.vy += rand() % 600 - 300;
            child->pos.vz += rand() % 600 - 300;
            child->shape = 0;
        }
        if (++effect->frame == ATTACK_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
