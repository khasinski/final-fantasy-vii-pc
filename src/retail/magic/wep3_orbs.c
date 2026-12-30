//! PSYQ=3.3 CC1=2.7.2
#include "wep3.h"

// The parts that start others: the orbs that fly to the targets, and the rays from the same place.

// One shot: an orb and three explosions around the place where it lands; every other shot has a ring too.
void MagicUpdateOrb(void) {
    MagicWeaponEffect* effect;
    MagicWeaponEffect* orb;
    MagicWeaponEffect* child;
    s32 scale;
    s32 size;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->frame == 0) {
        if (!(effect->delay & 1)) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawWave)];
            child->pos = g_MagicCasterPos;
            child->size = child->growth = 0x61D;
        }
        orb = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawOrb)];
        orb->pos = g_MagicCasterPos;
        orb->velocity.vx = (effect->pos.vx - orb->pos.vx) / ORB_FLIGHT_FRAMES;
        orb->velocity.vy = (effect->pos.vy - orb->pos.vy) / ORB_FLIGHT_FRAMES;
        orb->velocity.vz = (effect->pos.vz - orb->pos.vz) / ORB_FLIGHT_FRAMES;
        orb->size = ORB_SIZE;
        orb->trail = effect->delay;
        g_MagicTrails[orb->trail].write = g_MagicTrails[orb->trail].read = g_MagicTrails[orb->trail].count = 0;
        g_MagicTrails[orb->trail].length = 6;
        g_MagicTrails[orb->trail].last = -1;
        g_MagicTrailPoints[orb->trail][0] = orb->pos;
        MagicTrailPush(&g_MagicTrails[orb->trail], g_MagicTrailPoints[orb->trail]);
    }
    if (effect->frame == 11) {
        size = 0x30C0;
        for (i = 0; i < 3; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBlast)];
            child->pos = effect->pos;
            child->pos.vx += 600 - rand() % 1200;
            child->pos.vy += 600 - rand() % 1200;
            child->pos.vz += 600 - rand() % 1200;
            scale = rand() % 2560 + 0xC00;
            child->size = (size * scale) >> 12;
            child->delay = rand() % 6;
        }
        effect->startFrame = EFFECT_DONE;
    }
    if (effect->frame >= 30) { // never: it ends in frame 11
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

// More and more rays, then fewer again: one to four in a frame, all to the side of the party
void MagicUpdateRays(void) {
    MagicWeaponEffect* effect;
    MagicRayEffect* ray;
    s32 count;
    s32 size;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->frame < 13) {
        count = (effect->frame >> 2) + 1;
    } else {
        count = ((26 - effect->frame) >> 2) + 1;
    }
    if (count != 0) {
        for (i = 0; i < count; i++) {
            ray = (MagicRayEffect*)&g_BattleEffectSlots[BattleEffectRegister(MagicDrawRay)];
            ray->direction.vx = rand() % 0x1000 - 0x800;
            ray->direction.vy = rand() % 0x1000 - 0x800;
            ray->direction.vz = rand() % 0x800;
            VectorNormal(&ray->direction, &ray->direction);
            size = 0x17C0;
            size = ((rand() % 2560 + 0xA00) * size) >> 12;
            ray->width = ray->length = 0;
            ray->lengthSpeed = ray->widthSpeed = size / RAY_WIDEN_FRAMES;
        }
    }
    if (effect->frame >= 26) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}
