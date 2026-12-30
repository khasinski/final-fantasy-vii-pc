//! PSYQ=3.3 CC1=2.6.3
#include "reito.h"

#define BOLTS_PER_FRAME 3

// Three bolts leave the muzzle every frame, each time turned further, so that they fly in spirals. The ice
// begins to grow at the target just before the last ones leave.
void MagicUpdatePath(void) {
    MagicFreezeEffect* effect = CURRENT_EFFECT;
    MagicFreezeEffect* child;
    SVECTOR rotation; // unused, like `matrix`: left over, MagicUpdatePath in seed.c turns its seeds by them
    SVECTOR offset;
    SVECTOR velocity;
    SVECTOR muzzle;
    MATRIX matrix;
    s32 flag;
    s16 i;

    if (!g_BattlePaused) {
        if (effect->frame == 0) {
            muzzle.vx = 0;
            muzzle.vy = 0;
            muzzle.vz = 200;
            g_MagicHeading.t[0] = effect->pos.vx;
            g_MagicHeading.t[1] = effect->pos.vy;
            g_MagicHeading.t[2] = effect->pos.vz;
            SetRotMatrix(&g_MagicHeading);
            SetTransMatrix(&g_MagicHeading);
            RotTransSV(&muzzle, &effect->pos, &flag);
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawMuzzle)];
            child->pos.vx = effect->pos.vx;
            child->pos.vy = effect->pos.vy;
            child->pos.vz = effect->pos.vz;
        }
        if (effect->frame < 15) {
            g_MagicHeading.t[0] = effect->pos.vx;
            g_MagicHeading.t[1] = effect->pos.vy;
            g_MagicHeading.t[2] = effect->pos.vz;
            SetRotMatrix(&g_MagicHeading);
            SetTransMatrix(&g_MagicHeading);
            velocity.vx = (effect->velocity.vx - effect->pos.vx) / FLIGHT_FRAMES;
            velocity.vy = (effect->velocity.vy - effect->pos.vy) / FLIGHT_FRAMES;
            velocity.vz = (effect->velocity.vz - effect->pos.vz) / FLIGHT_FRAMES;
            for (i = 0; i < BOLTS_PER_FRAME; i++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBolt)];
                offset.vx = (rcos(effect->frame * 0x200 + i * (0x1000 / BOLTS_PER_FRAME)) * 80) >> 12;
                offset.vy = (rsin(effect->frame * 0x200 + i * (0x1000 / BOLTS_PER_FRAME)) * 80) >> 12;
                offset.vz = rand() % 100 - 50;
                RotTransSV(&offset, &child->pos, &flag);
                child->velocity.vx = velocity.vx;
                child->velocity.vy = velocity.vy;
                child->velocity.vz = velocity.vz;
            }
        }
        if (effect->frame >= 9 && effect->frame < 18) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawImpactExact)];
            child->pos.vx = effect->velocity.vx + rand() % 800 - 400;
            child->pos.vy = effect->velocity.vy + rand() % 800 - 400;
            child->pos.vz = effect->velocity.vz + rand() % 800 - 400;
        }
        if (effect->frame == 13) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawIce)];
            child->pos.vx = effect->velocity.vx;
            child->pos.vy = effect->velocity.vy;
            child->pos.vz = effect->velocity.vz;
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawWind)];
            child->pos.vx = effect->velocity.vx;
            child->pos.vy = effect->velocity.vy - 1400;
            child->pos.vz = effect->velocity.vz;
            BattlePlaySoundAtActor(0x187, effect->target, 0);
        }
        if (effect->frame == 65) {
            BattleQueueTargetImpact(effect->target);
        }
        if (++effect->frame == 70) {
            BattleStartStageFade(0, 10);
            effect->startFrame = EFFECT_DONE;
        }
    }
}
