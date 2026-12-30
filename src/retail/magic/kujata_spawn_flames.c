//! PSYQ=3.3 CC1=2.6.3
#include "kujata.h"

#define FLAME_JUMPS 3
#define JUMP_FRAMES 12
#define TRAVEL_FRAMES 10 // the flame rests on the ground for the last two frames of each jump

// slot->state counts jumps already started. Blend the current direction towards the summon by 0, 1/2, then 1.
// The speed divides the remaining distance among the remaining jumps, with a longer stride on the first two.
void MagicUpdateFlame(void) {
    KujataEffect* slot = CURRENT_EFFECT;
    s32 t;
    s32 dist;

    if (!g_BattlePaused) {
        s32 step = slot->frame % JUMP_FRAMES;

        if (step == 0) {
            if (slot->state >= FLAME_JUMPS) {
                slot->state = EFFECT_DONE;
                return;
            }
            t = slot->state * FP12_ONE;
            t /= FLAME_JUMPS - 1;
            g_MagicFlameWork->toCenter.vx = -slot->pos.vx;
            g_MagicFlameWork->toCenter.vy = 0;
            g_MagicFlameWork->toCenter.vz = KUJATA_SUMMON_Z - slot->pos.vz;
            dist = SquareRoot0(VectorNormalS(&g_MagicFlameWork->toCenter, &g_MagicFlameWork->dir));
            dist = (dist * (2 * FP12_ONE - t)) >> 12;
            slot->rot.vx = (slot->rot.vx * (FP12_ONE - t) + g_MagicFlameWork->dir.vx * t) >> 12;
            slot->rot.vy = (slot->rot.vy * (FP12_ONE - t) + g_MagicFlameWork->dir.vy * t) >> 12;
            slot->rot.vz = (slot->rot.vz * (FP12_ONE - t) + g_MagicFlameWork->dir.vz * t) >> 12;
            t = FP12_ONE / (FLAME_JUMPS - slot->state);
            slot->speed = (dist * t / TRAVEL_FRAMES) >> 12;
            slot->scale = rand() % 1000 + 2000;
            slot->state++;
        }
        if (step < TRAVEL_FRAMES) {
            t = (step << 12) / TRAVEL_FRAMES;
            slot->pos.vx += (slot->rot.vx * slot->speed) >> 12;
            slot->pos.vy = (-slot->scale * rsin(t / 2)) >> 12;
            slot->pos.vz += (slot->rot.vz * slot->speed) >> 12;
        } else {
            slot->pos.vy = 0;
        }
        MagicSpawnSmoke(&slot->pos);
    }
    MagicSetSpriteMatrix(&slot->pos, 0x2800, 0);
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicFlame, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        slot->frame++;
    }
}

// Launch one flame per frame at the targets' depth in a random horizontal direction.
void MagicSpawnFlames(void) {
    KujataEffect* slot = CURRENT_EFFECT;
    KujataEffect* child;
    s32 angle;

    if (!g_BattlePaused) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateFlame)];
        child->state = 0;
        child->pos.vx = child->pos.vy = child->pos.vz = 0;
        angle = rand() & 0xFFF;
        child->rot.vx = rsin(angle);
        child->rot.vy = 0;
        child->rot.vz = rcos(angle);
        slot->frame++;
        if (slot->frame >= KUJATA_FLAMES) {
            slot->state = EFFECT_DONE;
        }
    }
}
