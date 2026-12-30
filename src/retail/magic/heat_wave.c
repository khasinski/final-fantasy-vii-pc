//! PSYQ=3.3 CC1=2.6.3

#include "heat.h"

VECTOR g_MagicRockScale;
extern ModelRenderDesc g_MagicRock;
extern s32* g_MagicRockModels[];
extern SpriteRenderDesc g_MagicStone;
extern ModelRenderDesc g_MagicWave;
extern SpriteRenderDesc g_MagicWaveShadow;

// The blue version keeps the scale of the wave in a global and draws the shadow into the buffer of the battle.
#ifdef HEAT_WAVE_BLUE
VECTOR g_MagicWaveScale;
#define WAVE_SCALE g_MagicWaveScale
#define WAVE_SHADOW_BUFFER g_BattlePrim
#else
#define WAVE_SCALE scale
#define WAVE_SHADOW_BUFFER g_MagicPrimBuffer
#endif

#define DEBRIS_FRAMES 15 // of a rock or a stone
#define WAVE_FRAMES 20
#define WAVE_SPEED 240 // of the edge where the debris rises

// A rock that turns and gets dark while it rises.
void MagicDrawRock(void) {
    MATRIX world;
    MATRIX view;
    SVECTOR rotation;
    MagicHeatEffect* effect = CURRENT_EFFECT;

    rotation.vx = rotation.vy = 0;
    rotation.vz = effect->angle;
    RotMatrix(&rotation, &world);
#ifdef HEAT_WAVE_BLUE
    g_MagicRockScale.vx = g_MagicRockScale.vy = g_MagicRockScale.vz = 0x1000;
#endif
    ScaleMatrix(&world, &g_MagicRockScale);
    world.t[0] = effect->pos.vx;
    world.t[1] = effect->pos.vy;
    world.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &world, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicRock.color = 0x80 - effect->frame * 8;
    g_MagicRock.model = g_MagicRockModels[effect->shape];
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicRock, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vy -= 100;
        effect->angle += 0x100;
        if (++effect->frame == DEBRIS_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The same for a small stone, which is a sprite and does not turn.
void MagicDrawStone(void) {
    MagicHeatEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x2000, 0);
    g_MagicStone.frameIndex = effect->shape;
    g_MagicStone.color.r = g_MagicStone.color.g = g_MagicStone.color.b = 0x80 - effect->frame * 8;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicStone, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vy -= 300;
        if (++effect->frame == DEBRIS_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The wave, a flat ring, spreads at the height of the orb, its shadow below it on the ground. Rocks, stones and
// explosions come out of the ground in a growing circle.
void MagicDrawWave(void) {
#ifndef HEAT_WAVE_BLUE
    VECTOR scale;
#endif
    SVECTOR rotation;
    MATRIX view;
    MATRIX world;
    MagicHeatEffect* effect = CURRENT_EFFECT;
    MagicHeatEffect* child;
    s16 radius;
    s16 angle;
    s16 i;

    rotation.vx = 0;
    rotation.vy = effect->frame << 6;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &world);
    WAVE_SCALE.vx = WAVE_SCALE.vy = WAVE_SCALE.vz = effect->frame * 2000;
    ScaleMatrix(&world, &WAVE_SCALE);
    world.t[0] = effect->pos.vx;
    world.t[1] = effect->pos.vy;
    world.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &world, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicWave.color = 0x80 - effect->frame * 6;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicWave, g_CurrentDb->ot, 12, g_MagicPrimBuffer);

    rotation.vz = rotation.vy = 0;
    rotation.vx = 0x400;
    RotMatrix(&rotation, &world);
    WAVE_SCALE.vx = WAVE_SCALE.vy = WAVE_SCALE.vz = effect->frame * 800;
    ScaleMatrix(&world, &WAVE_SCALE);
    world.t[0] = effect->pos.vx;
    world.t[1] = 0;
    world.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &world, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicWaveShadow.color.r = g_MagicWaveShadow.color.g = g_MagicWaveShadow.color.b = 0x80 - effect->frame * 6;
    WAVE_SHADOW_BUFFER = BattleSpriteAnimAdd(&g_MagicWaveShadow, g_CurrentDb->ot, 12, WAVE_SHADOW_BUFFER);
    if (!g_BattlePaused) {
        radius = effect->frame * WAVE_SPEED;
#ifdef HEAT_WAVE_BLUE
        // Bug of the original: only one stone, the loop places the same one twice.
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawStone)];
#endif
        for (i = 0; i < 2; i++) {
#ifndef HEAT_WAVE_BLUE
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawStone)];
#endif
            angle = rand() % 4096;
            child->pos.vx = (rcos(angle) * radius) >> 12;
            child->pos.vz = (rsin(angle) * radius) >> 12;
            child->pos.vy = 0;
            child->shape = rand() % 16;
        }
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRock)];
        angle = rand() % 4096;
        child->pos.vx = (rcos(angle) * radius) >> 12;
        child->pos.vz = (rsin(angle) * radius) >> 12;
        child->pos.vy = 0;
        child->shape = rand() % 4;
        child->angle = rand() % 4096;
        for (i = 0; i < 4; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawImpact)];
            angle = rand() % 4096;
            child->pos.vx = (rcos(angle) * radius) >> 12;
            child->pos.vz = (rsin(angle) * radius) >> 12;
            child->pos.vy = 0;
        }
        if (++effect->frame == WAVE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
