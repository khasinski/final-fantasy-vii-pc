//! PSYQ=3.3 CC1=2.6.3
#include "mgbeam.h"

#define BEAM_FRAMES 15 // then the target is hit
#define PATH_FRAMES 40
#define BOLTS_PER_FRAME 3
extern u32 g_MagicPuffTexture[];

// While the beam lasts three bolts leave the muzzle every frame, each time turned further, so that they fly in spirals.
// Puffs appear around the target.
void MagicUpdatePath(void) {
    SVECTOR rotation; // unused, like `matrix`: left over, MagicUpdatePath in seed.c turns its seeds by them
    SVECTOR offset;
    SVECTOR velocity;
    SVECTOR muzzle;
    MATRIX matrix;
    s32 flag;
    MagicBeamEffect* effect = CURRENT_EFFECT;
    MagicBeamEffect* child;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        muzzle.vx = 0;
        muzzle.vy = 0;
        muzzle.vz = 500;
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
    if (effect->frame < BEAM_FRAMES) {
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
            offset.vx = rcos((effect->frame << 9) + i * (0x1000 / BOLTS_PER_FRAME)) >> 5;
            offset.vy = rsin((effect->frame << 9) + i * (0x1000 / BOLTS_PER_FRAME)) >> 5;
            offset.vz = rand() % 100 - 50;
            RotTransSV(&offset, &child->pos, &flag);
            child->velocity.vx = velocity.vx;
            child->velocity.vy = velocity.vy;
            child->velocity.vz = velocity.vz;
        }
    }
    if (effect->frame >= 9 && effect->frame < 28) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPuff)];
        // Original bug: g_BattleHitActor instead of the target, also below, wrong if several units are hit
        BattleGetPartPosition(effect->target, FIRST_BONE(g_BattleHitActor), &child->pos);
        child->pos.vx += rand() % 800 - 400;
        child->pos.vy += rand() % 800 - 400;
        child->pos.vz += rand() % 800 - 400;
        child->size = 0x3000; // never read
        child->depth = -g_BattleModels[g_BattleHitActor].collisionRadius;
    }
    if (effect->frame == BEAM_FRAMES) {
        BattleQueueTargetImpact(effect->target);
    }
    if (++effect->frame == PATH_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

#include "mgbeam_attach.c"

void MagicStart(s32 targets, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleSetLoadTimToVram(g_MagicPuffTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 4, MagicAttachTarget);
    BattlePlaySoundAtActor(0x65, caster, 0);
}
