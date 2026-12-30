//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"

#define BURST_END 18 // no new bursts from this frame on
#define BURST_FRAMES 8

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 angle;
    s16 spin;
    s16 yaw;
    s16 size;
    s16 growth;
    s16 offset; // in front of the target
    s16 fall;   // how much higher than the target's head
    s16 target;
    s16 pad1C[2];
} HOST_SLOT MagicHammerEffect;

// The ring of bursts, or one of them.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 radius; // of the ring
    s16 spread; // of the ring: how far from the radius a burst can start
    s16 pad10;
    s16 scale;
    s16 speed;     // of the bursts in the ring
    s16 velocityX; // of a burst
    s16 velocityZ;
    s16 pad1A[3];
} HOST_SLOT MagicBurstEffect;

extern MagicHammerEffect g_BattleEffectSlots[];
extern s32 g_MagicHammer[];
BattleSpriteDesc g_MagicBurst;

#define HAMMER_EFFECT MagicHammerEffect
#define HAMMER_MODEL g_MagicHammer
#define HAMMER_HIT() BattleQueueTargetImpact(effect->target)
#include "hammer.c"

// A flash that dies down to brown while it moves away from the target, at the height of its head.
void MagicDrawBurst(void) {
    MagicBurstEffect* effect = (MagicBurstEffect*)CURRENT_EFFECT;

    g_MagicBurst.u = effect->frame * 32;
    BattleSetBillboardMatrix(&effect->pos, effect->scale, 0);
    g_MagicPrimBuffer = BattleEffectSpriteAdd(&g_MagicBurst, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= BURST_FRAMES - 1) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocityX;
        effect->pos.vz += effect->velocityZ;
        effect->frame++;
    }
}

// Nine bursts a frame in a ring around the target's head once the hammer is down.
void MagicUpdateBursts(void) {
    MagicBurstEffect* effect = (MagicBurstEffect*)CURRENT_EFFECT;
    MagicBurstEffect* burst;
    VECTOR direction;
    s32 distance;
    s32 speed;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame >= SWING_END && effect->frame < BURST_END) {
        for (i = 0; i < 9; i++) {
            burst = (MagicBurstEffect*)&g_BattleEffectSlots[BattleEffectRegister(MagicDrawBurst)];
            direction.vx = rand() % 1200 - 600;
            direction.vy = 0;
            direction.vz = rand() % 1200 - 600;
            VectorNormal(&direction, &direction);
            distance = effect->radius - effect->spread + rand() % (effect->spread * 2);
            burst->pos.vx = effect->pos.vx + ((distance * direction.vx) >> 12);
            burst->pos.vy = effect->pos.vy;
            burst->pos.vz = effect->pos.vz + ((distance * direction.vz) >> 12);
            burst->scale = effect->scale;
            speed = effect->speed + rand() % 32;
            burst->velocityX = (speed * direction.vx) >> 12;
            burst->velocityZ = (speed * direction.vz) >> 12;
        }
    }
    if (effect->frame >= HAMMER_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicSpawnHammer(s32 target, s32 caster) {
    MagicHammerEffect* effect;
    MagicBurstEffect* ring;
    s32 radius;

    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawHammer)];
    BattleGetPartPosition(target, g_BattleModels[target].boneIndices[PART_HEAD], &effect->pos);
    radius = g_BattleModels[target].collisionRadius + 288;
    if (radius > MAX_UNIT_RADIUS) {
        radius = MAX_UNIT_RADIUS;
    }
    effect->angle = 0;
    effect->spin = -0x100;
    effect->yaw = MODEL_ROTATION(target)->vy;
    effect->size = 0;
    effect->growth = (radius << 12) / 6000;
    effect->target = target;
    effect->offset = radius * 750 / 650;
    effect->fall = radius * 750 / 900;
    ring = (MagicBurstEffect*)&g_BattleEffectSlots[BattleEffectRegister(MagicUpdateBursts)];
    if (radius > MAX_UNIT_RADIUS_SMALL) {
        radius = MAX_UNIT_RADIUS_SMALL;
    }
    ring->pos = effect->pos;
    ring->radius = radius / 2;
    ring->spread = ring->radius / 2;
    ring->scale = (radius << 12) / 350;
    ring->speed = radius / 12;
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), SFX_HAMMERBLOW);
}

void MagicStart(s32 targets, s32 caster) {
    START_PAGE_TASK();
    MagicAnimationRegister(targets, caster, 5, MagicSpawnHammer);
}
