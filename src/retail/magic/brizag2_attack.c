//! PSYQ=3.3 CC1=2.6.3
#include "brizag2.h"
#include "brizag_arc.h"

extern MagicIceEffect g_BattleEffectSlots[];
#define BASIN_FRAME 18
#define SPIKES_FRAME 20
#define FLARE_FRAME 28
#define ROCK_FRAME 52
#define PLUMES_FRAME 53
#define WAVE_FRAME 54
#define HIT_FRAME 62
#define ATTACK_FRAMES 70

// Bands of light, a basin of ice that grows on the ground, and spikes. Then a rock falls into the basin and both break.
void MagicUpdateAttack(void) {
    MagicIceEffect* effect;
    MagicArcEffect* arc;
    MagicIceEffect* child;
    s32 level;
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
        child->step = 0;
    }
    if (effect->frame == BASIN_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBasin)];
        child->pos = effect->pos;
        child->pos.vy = 0;
        child->scale = 0;
        child->growth = (effect->scale << 12) / 9900;
        BattleAkaoCommand(AKAO_PLAY_SLOT2, BattleEntityGetStereoPan(g_MagicTargets), 0x1DF);
    }
    if (effect->frame == FLARE_FRAME) {
        g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlare)].pos = effect->pos;
        ICE_WORK->model = g_MagicRock;
        ICE_WORK->shards = g_MagicRockShards;
        ICE_WORK->center.vx = 0;
        ICE_WORK->center.vy = 900;
        ICE_WORK->center.vz = 0;
        MagicInitShards(ICE_WORK);
        ICE_WORK->model = g_MagicIceBasin;
        ICE_WORK->shards = g_MagicBasinShards;
        ICE_WORK->center.vx = 0;
        ICE_WORK->center.vy = 300;
        ICE_WORK->center.vz = 0;
        MagicInitShards(ICE_WORK);
    }
    if (effect->frame == ROCK_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRock)];
        child->pos = effect->pos;
        child->pos.vy -= 350;
        child->scale = (effect->scale << 12) / 1100;
        child->offset = -6000;
        child->speed = 3000;
    }
    if (effect->frame == WAVE_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawWave)];
        child->pos = effect->pos;
        child->pos.vy = 0;
        child->scale = 0;
        child->growth = (effect->scale << 12) / 3600;
    }
    if (effect->frame == PLUMES_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicSpawnPlumes)];
        child->pos = effect->pos;
        child->scale = effect->scale;
    }
    if (effect->frame < STAGE_FADE_FRAMES) {
        g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
        level = effect->frame * 204;
    } else if (effect->frame >= ATTACK_FRAMES - STAGE_FADE_FRAMES) {
        level = 0x800 - (effect->frame - (ATTACK_FRAMES - STAGE_FADE_FRAMES)) * 204;
    } else {
        level = 0x800;
    }
    if (effect->frame == HIT_FRAME) {
        HIT_TARGETS();
    }
    if (effect->frame >= ATTACK_FRAMES) {
        level = 0;
        effect->startFrame = EFFECT_DONE;
    }
    g_BattleStageTint.level = level;
    effect->frame++;
}
