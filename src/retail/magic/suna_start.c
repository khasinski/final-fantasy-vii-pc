//! PSYQ=3.3 CC1=2.6.3
#include "spark_beam.h"
#include "hit_draw.h"

s16 g_MagicTargets;
extern u32 g_MagicPuffTexture[];

// Blows a cone of sand over the targets, then puffs of it appear around them.
void MagicUpdateAttack(void) {
    MagicBeamEffect* effect = CURRENT_EFFECT;
    MagicBeamEffect* child;
    SVECTOR distance;
    s16 angle;
    s16 i;
    s16 j;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        angle = ratan2(effect->velocity.vx - effect->pos.vx, effect->velocity.vz - effect->pos.vz);
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSparks)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        child->velocity.vx = (effect->velocity.vx - effect->pos.vx) / FLIGHT_FRAMES;
        child->velocity.vy = 0;
        child->velocity.vz = (effect->velocity.vz - effect->pos.vz) / FLIGHT_FRAMES;
        child->angle = angle;
        child->growth = 0;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBeam)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        child->velocity.vz = 0x400;
        child->velocity.vy = angle - 0x400;
        distance.vx = effect->velocity.vx - effect->pos.vx;
        distance.vz = effect->velocity.vz - effect->pos.vz;
        child->length = (s16)SquareRoot0(distance.vx * distance.vx + distance.vz * distance.vz) * 0x1500 / 2800;
        child->growth = 0;
    }
    if (effect->frame == 35) {
        HIT_TARGETS();
    }
    if (effect->frame >= 32 && effect->frame < 39) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_MagicTargets >> i) & 1) {
                for (j = 0; j < 2; j++) {
                    child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSequence)];
                    BattleGetPartPosition(i, FIRST_BONE(i), &child->pos);
                    child->pos.vx += rand() % 1000 - 500;
                    child->pos.vy += rand() % 1000 - 500;
                    child->pos.vz += rand() % 1000 - 500;
                    child->look = rand() & 3;
                }
            }
        }
    }
    if (++effect->frame == 50) {
        effect->startFrame = EFFECT_DONE;
    }
}

// Never called.
void MagicUnused(void) {}

void MagicStart(s32 targets, s32 caster) {
    MagicBeamEffect* effect;
    s16 i;

    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleSetLoadTimToVram(g_MagicPuffTexture, 0, 0, 0);
    for (i = 0; i < SPARK_COUNT; i++) {
        g_MagicSparks[i].active = 0;
    }
    g_MagicTargets = targets;
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateAttack)];
    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_MOUTH], &effect->pos);
    BattleEntityGetCenter(targets, &effect->velocity);
    BattlePlaySoundAtActor(0x69, caster, AKAO_PAN_CENTER);
}
