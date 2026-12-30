//! PSYQ=3.3 CC1=2.6.3
#include "dispatch.h"
#include "brizag.h"
#include "brizag_arc.h"

extern MagicIceEffect g_BattleEffectSlots[];
#define SPIKES_FRAME 20
#define ATTACK_FRAMES 50
#define MAX_ICE_SIZE 0x66C

extern u32 g_MagicTim[];

// On several targets: arcs of light around them first, then the spikes.
void MagicUpdateAttack(void) {
    MagicIceEffect* effect;
    MagicArcEffect* arc;
    MagicIceEffect* child;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->frame < ARC_SPAWN_FRAMES) {
        for (i = 0; i < ARC_COUNT; i++) {
            if (effect->frame == g_MagicArcs[i].startFrame) {
                arc = (MagicArcEffect*)&g_BattleEffectSlots[BattleEffectRegister(MagicDrawArc)];
                COPY_EFFECT_WORD(arc, &g_MagicArcs[i], 0);
                COPY_EFFECT_WORD(arc, &g_MagicArcs[i], 1);
                COPY_EFFECT_WORD(arc, &g_MagicArcs[i], 2);
                COPY_EFFECT_WORD(arc, &g_MagicArcs[i], 3);
                COPY_EFFECT_WORD(arc, &g_MagicArcs[i], 4);
                COPY_EFFECT_WORD(arc, &g_MagicArcs[i], 5);
                COPY_EFFECT_WORD(arc, &g_MagicArcs[i], 6);
            }
        }
    }
    if (effect->frame == SPIKES_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicSpawnSpikes)];
        child->pos = effect->pos;
        child->scale = effect->scale;
        child->duration = 1;
        child->step = 0;
        BattleAkaoCommand(AKAO_PLAY_SLOT2, BattleEntityGetStereoPan(g_MagicTargets), SFX_BLIZZAGA);
    }
    if (effect->frame < STAGE_FADE_FRAMES) {
        g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
        g_BattleStageTint.level = effect->frame * 204;
    } else {
        g_BattleStageTint.level = 0x800;
    }
    if (effect->frame >= ATTACK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

// One target: the ice encloses it and comes apart upwards. More targets: one large block bursts.
void MagicBeginAnimation(void) {
    MagicIceEffect* effect;
    s32 count;
    s32 target;
    s32 i;

    COUNT_TARGETS(i, count, (1 << i) & g_MagicTargets, target);
    effect = CURRENT_EFFECT;
    effect->startFrame = EFFECT_DONE;
    ICE_WORK->model = g_MagicIce;
    ICE_WORK->opz = 10;
    ICE_WORK->lag = 12;
    if (count == 1) {
        effect = &g_BattleEffectSlots[BattleEffectRegister(MagicSpawnSpikes)];
        BattleGetPartPosition(target, FIRST_BONE(target), &effect->pos);
        effect->scale = g_BattleModels[target].collisionRadius + 0x100;
        if (effect->scale > MAX_ICE_SIZE) {
            effect->scale = MAX_ICE_SIZE;
        }
        effect->step = 0;
        effect->duration = 0;
        MagicInitRising(ICE_WORK);
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(g_MagicTargets), SFX_BLIZZAGA);
    } else {
        effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateAttack)];
        BattleEntityGetCenter(g_MagicTargets, &effect->pos);
        effect->pos.vy = -0x500;
        effect->scale = 0x700;
        g_MagicCenter = effect->pos;
        MagicInitBurst(ICE_WORK);
        BattleAkaoCommand(AKAO_PLAY_SLOT1, BattleEntityGetStereoPan(g_MagicTargets), SFX_BLIZZAGA_2);
    }
}

void MagicStart(s32 targets, s32 unusedCaster) {
    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTim, 0, 0, 0);
    BattleEffectRegister(MagicBeginAnimation);
    g_MagicTargets = targets;
}
