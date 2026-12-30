//! PSYQ=3.3 CC1=2.6.3
#include "world_light.h"
#include "world_math.h"
#include "world_render.h"
#include "world_terrain.h"

#define MIX(from, to) ((distance * (from) + closeness * (to)) / range)
#define MIX_LIGHT(from, to) (distance * (from) / range + closeness * (to) * 7 / range)
#define SET_SKY_COLOR(first, second, from, to)                                                                         \
    color = MIX(from, to);                                                                                             \
    if (color > 255) {                                                                                                 \
        color = 255;                                                                                                   \
    }                                                                                                                  \
    sky->first = sky->second = color

void WorldSetGteColourSettings(void) {
    SetLightMatrix(WorldGetMapId() == WORLD_MAP_UNDERWATER ? &g_WorldUnderwaterLight : &g_WorldLight);
    if (WorldGetMapId() == WORLD_MAP_UNDERWATER) {
        SetBackColor(32, 32, 48);
    } else {
        SetBackColor(64, 64, 64);
    }
    SetColorMatrix(&g_WorldLightColor);
    SetFarColor(0, 0, 0);
}

// The light which the functions below change. -1 leaves it on or off as it is
void WorldLightSelect(u32 index, s32 on) {
    WorldLight* light;

    if (index < NUM_WORLD_LIGHTS) {
        light = &g_WorldLights[index];
        g_WorldActiveLight = light;
        if (on != -1) {
            light->color.cd = on;
        }
    }
}

void WorldSetActivePointMeshCoords(u32 x, u32 z) {
    if (g_WorldActiveLight != NULL && x < CHUNK_COLUMNS && z < CHUNK_ROWS) {
        g_WorldActiveLight->position.vx &= CHUNK_SIZE - 1;
        g_WorldActiveLight->position.vz &= CHUNK_SIZE - 1;
        g_WorldActiveLight->position.vx |= x << CHUNK_SHIFT;
        g_WorldActiveLight->position.vz |= z << CHUNK_SHIFT;
    }
}

void WorldSetActivePointCoordsInMesh(s32 x, s32 z) {
    if (g_WorldActiveLight != NULL) {
        g_WorldActiveLight->position.vx &= -CHUNK_SIZE;
        g_WorldActiveLight->position.vz &= -CHUNK_SIZE;
        g_WorldActiveLight->position.vx |= x & (CHUNK_SIZE - 1);
        g_WorldActiveLight->position.vz |= z & (CHUNK_SIZE - 1);
    }
}

void WorldSetActivePointColour(s32 r, s32 g, s32 b) {
    if (g_WorldActiveLight != NULL) {
        g_WorldActiveLight->color.r = r;
        g_WorldActiveLight->color.g = g;
        g_WorldActiveLight->color.b = b;
    }
}

void WorldLightSetRange(s32 distance) {
    if (g_WorldActiveLight) {
        g_WorldActiveLight->range = distance;
    }
}

void WorldLightSetRadius(s32 distance) {
    if (g_WorldActiveLight) {
        g_WorldActiveLight->radius = distance;
    }
}

void WorldLightSetSkyTop(s32 r, s32 g, s32 b) {
    if (g_WorldActiveLight != NULL) {
        g_WorldActiveLight->skyTop.r = r;
        g_WorldActiveLight->skyTop.g = g;
        g_WorldActiveLight->skyTop.b = b;
    }
}

void WorldLightSetSkyBottom(s32 r, s32 g, s32 b) {
    if (g_WorldActiveLight != NULL) {
        g_WorldActiveLight->skyBottom.r = r;
        g_WorldActiveLight->skyBottom.g = g;
        g_WorldActiveLight->skyBottom.b = b;
    }
}

// Colours the models and the sky near a light
void WorldUpdateLightingFromPoints(VECTOR* position) {
    MATRIX m;
    WorldLight* light;
    POLY_G4* sky;
    s32 buffer;
    s32 isLit;
    s32 isInside;
    s32 distance;
    s32 closeness;
    s32 range;
    u32 color;
    s32 i;

    isLit = 0;
    isInside = 0;
    buffer = WorldGetCurrRenderBufferId();
    sky = &g_WorldSky[buffer];
    for (i = 0; i < NUM_WORLD_LIGHTS; i++) {
        light = &g_WorldLights[i];
        if (light->color.cd) {
            distance = WorldGetDistanceBetweenPoints(position, &light->position) - (light->radius << 10);
            if (distance < 0) {
                distance = 0;
                isInside = 1;
            }
            range = light->range << 10;
            if (distance < range) {
                closeness = range - distance;
                m.m[0][0] = MIX_LIGHT(g_WorldLightColor.m[0][0], light->color.r);
                m.m[1][0] = MIX_LIGHT(g_WorldLightColor.m[1][0], light->color.g);
                m.m[2][0] = MIX_LIGHT(g_WorldLightColor.m[2][0], light->color.b);
                SetColorMatrix(&m);
                isLit = 1;
                SET_SKY_COLOR(r0, r1, g_WorldSkyTop.r, light->skyTop.r);
                SET_SKY_COLOR(g0, g1, g_WorldSkyTop.g, light->skyTop.g);
                SET_SKY_COLOR(b0, b1, g_WorldSkyTop.b, light->skyTop.b);
                SET_SKY_COLOR(r2, r3, g_WorldSkyBottom.r, light->skyBottom.r);
                SET_SKY_COLOR(g2, g3, g_WorldSkyBottom.g, light->skyBottom.g);
                SET_SKY_COLOR(b2, b3, g_WorldSkyBottom.b, light->skyBottom.b);
            }
        }
    }
    if (!isLit) {
        SetColorMatrix(&g_WorldLightColor);
        WorldCreateSkyboxOverlayRenderBuffers();
    }
    SetDrawMode(&g_WorldSkyModes[buffer], 0, isLit ? !isInside : 0, 0, NULL);
}

s32 WorldGetDistanceToActivePoint(VECTOR* position) {
    return g_WorldActiveLight ? WorldGetDistanceBetweenPoints(position, &g_WorldActiveLight->position) : 0;
}

s16 WorldGetDirectionToLight(VECTOR* position) {
    return g_WorldActiveLight == NULL ? 0 : WorldGetRotBetweenPoints(position, &g_WorldActiveLight->position);
}
