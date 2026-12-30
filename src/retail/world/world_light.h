#ifndef WORLD_LIGHT_H
#define WORLD_LIGHT_H

#include "world_private.h"

typedef union {
    TILE tile;
    SPRT sprt;
} WorldFadePrim;

#define PALETTE_SIZE 256

WorldLight g_WorldLights[NUM_WORLD_LIGHTS];
WorldLight* g_WorldActiveLight;

extern MATRIX g_WorldLight;
extern MATRIX g_WorldUnderwaterLight;
extern MATRIX g_WorldLightColor;

WorldFadePrim g_WorldFadePrims[2][NUM_FADES];
DR_MODE g_WorldFadeModes[2][NUM_FADES];
s32 g_WorldFadeSteps[NUM_FADES];
s32 g_WorldFadeLevels[NUM_FADES];
s32 g_WorldFadeMaxima[NUM_FADES]; // the highest levels; the way back ends at 0
s32 g_WorldFadeTimers[NUM_FADES]; // frames until a layer of snow fades out

SVECTOR g_WorldPaletteColors[PALETTE_SIZE];
s32 g_WorldPaletteNoise[PALETTE_SIZE]; // less than one step of a colour, rounds at random
u16 g_WorldPalette[PALETTE_SIZE];
extern s32 g_WorldPaletteScales[];
extern s32 g_WorldPaletteOffsets[];

// world_light.c
void WorldSetGteColourSettings(void);
void WorldLightSelect(u32 index, s32 on);
void WorldSetActivePointMeshCoords(u32 x, u32 z);
void WorldSetActivePointCoordsInMesh(s32 x, s32 z);
void WorldSetActivePointColour(s32 r, s32 g, s32 b);
void WorldLightSetRange(s32 distance);
void WorldLightSetRadius(s32 distance);
void WorldLightSetSkyTop(s32 r, s32 g, s32 b);
void WorldLightSetSkyBottom(s32 r, s32 g, s32 b);
void WorldUpdateLightingFromPoints(VECTOR* position);
s32 WorldGetDistanceToActivePoint(VECTOR* position);
s16 WorldGetDirectionToLight(VECTOR* position);

// world_fade.c
void WorldFadeInit(void);
void WorldFadeRender(void);
void WorldSetFadeIn(s32 speed, s32 kind);
void WorldSetFadeOut(s32 speed, s32 kind);
void WorldFadeInSnow(s32 layer);

// world_palette.c
void WorldFadeStartSnow(s32 layer);
s32 WorldFadeIsStopped(void);
void WorldPaletteInit(void);
void WorldPaletteUpdate(s32 row);

#endif
