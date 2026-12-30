//! PSYQ=3.3 CC1=2.6.3
#include "world_actor.h"
#include "world_effects.h"
#include "world_math.h"
#include "world_sprite.h"
#include "world_terrain.h"

// The sprite which grows below the Highwind when the player boards it
void WorldEffectStartGrowing(void) {
    WorldSpriteFrame* frame;

    EMITTER_SPEED->vx = 0;
    EMITTER_SPEED->vy = 50;
    EMITTER_SPEED->vz = 0;
    EMITTER_ANGLE = 0;
    WorldGetPosFromPcEntity(EMITTER_POSITION);
    EMITTER_OFFSET->vx = EMITTER_OFFSET->vy = EMITTER_OFFSET->vz = 0;
    WorldSpriteCreate(0, 0, SPRITE_GROWING, 0);
    frame = &g_WorldSpriteFrames[g_WorldSpriteKinds[SPRITE_GROWING].frame];
    frame->width = frame->height = 16;
}

// Starts an effect at the place of an actor
void WorldEffectStart(WorldActor* actor, s32 effect) {
    s32 angle;
    WorldSpriteFrame* frame;

    EMITTER_ANGLE = actor->angle;
    *EMITTER_POSITION = actor->previous;
    EMITTER_SPEED->vx = EMITTER_SPEED->vy = EMITTER_SPEED->vz = 0;
    EMITTER_OFFSET->vx = EMITTER_OFFSET->vy = EMITTER_OFFSET->vz = 0;
    switch (effect) {
    case EFFECT_ABOVE_1:
    case EFFECT_ABOVE_2:
    case EFFECT_ABOVE_3:
        EMITTER_OFFSET->vy = WorldGetCameraView() == VIEW_HIGH ? 600 : 300;
        EMITTER_OFFSET->vz = -200;
        WorldSpriteCreate(actor->angle, 0, effect, 0);
        break;
    case EFFECT_ABOVE_RISING:
        EMITTER_OFFSET->vy = WorldGetCameraView() == VIEW_HIGH ? 600 : 300;
        EMITTER_OFFSET->vz = -200;
        EMITTER_SPEED->vy = 50;
        WorldSpriteCreate(actor->angle, 0, effect, 0);
        break;
    case EFFECT_RING:
        EMITTER_ANGLE = 0;
        EMITTER_OFFSET->vz = 500;
        EMITTER_SPEED->vz = 30;
        WorldSpriteCreate(0, 0, SPRITE_RING, 0);
        EMITTER_OFFSET->vz = -500;
        EMITTER_SPEED->vz = -30;
        WorldSpriteCreate(0, 0, SPRITE_RING + 4, 0);
        EMITTER_OFFSET->vz = 353;
        EMITTER_SPEED->vz = 21;
        EMITTER_OFFSET->vx = 353;
        EMITTER_SPEED->vx = 21;
        WorldSpriteCreate(0, 0, SPRITE_RING + 7, 0);
        EMITTER_OFFSET->vx = -353;
        EMITTER_SPEED->vx = -21;
        WorldSpriteCreate(0, 0, SPRITE_RING + 1, 0);
        EMITTER_OFFSET->vz = -353;
        EMITTER_SPEED->vz = -21;
        WorldSpriteCreate(0, 0, SPRITE_RING + 3, 0);
        EMITTER_OFFSET->vx = 353;
        EMITTER_SPEED->vx = 21;
        WorldSpriteCreate(0, 0, SPRITE_RING + 5, 0);
        EMITTER_OFFSET->vz = 0;
        EMITTER_SPEED->vz = 0;
        EMITTER_OFFSET->vx = 500;
        EMITTER_SPEED->vx = 30;
        WorldSpriteCreate(0, 0, SPRITE_RING + 6, 0);
        EMITTER_OFFSET->vx = -500;
        EMITTER_SPEED->vx = -30;
        WorldSpriteCreate(0, 0, SPRITE_RING + 2, 0);
        break;
    case EFFECT_THROWN:
        angle = WorldRandom() << 4;
        EMITTER_SPEED->vx = rcos(angle) >> 6;
        EMITTER_SPEED->vy = 120;
        EMITTER_OFFSET->vz = 500;
        WorldSpriteCreate(angle, 0, SPRITE_THROWN, 20);
        break;
    case EFFECT_DRIFTING:
        EMITTER_OFFSET->vy = 300;
        EMITTER_OFFSET->vz = -1000;
        EMITTER_SPEED->vy = 20;
        EMITTER_SPEED->vz = -10;
        WorldSpriteCreate(actor->angle, actor->angle + (WorldRandom() - 128) * 8, SPRITE_DRIFTING, 1);
        break;
    case EFFECT_FRONT_SMALL:
        EMITTER_OFFSET->vx = 30;
        EMITTER_OFFSET->vy = 400;
        EMITTER_OFFSET->vz = 500;
        WorldSpriteCreate(actor->angle, 0, SPRITE_FRONT_SMALL, 0);
        frame = &g_WorldSpriteFrames[g_WorldSpriteKinds[SPRITE_FRONT_SMALL].frame];
        frame->width = frame->height = 11;
        break;
    case EFFECT_FRONT:
        EMITTER_OFFSET->vx = 30;
        EMITTER_OFFSET->vy = 400;
        EMITTER_OFFSET->vz = 500;
        WorldSpriteCreate(actor->angle, 0, SPRITE_FRONT, 0);
        break;
#ifndef RETAIL_JP // added after the first release
    case EFFECT_GROWING:
        EMITTER_SPEED->vy = 50;
        EMITTER_ANGLE = 0;
        WorldSpriteCreate(0, 0, SPRITE_GROWING, 0);
        frame = &g_WorldSpriteFrames[g_WorldSpriteKinds[SPRITE_GROWING].frame];
        frame->width = frame->height = 16;
        break;
#endif
    }
}

void WorldSmokeStart(s32 slot, s32 model, s32 effect, s32 interval) {
    WorldSmoke* smoke = &g_WorldSmoke[slot];

    smoke->model = model;
    smoke->effect = effect;
    smoke->interval = interval;
    smoke->timer = 0;
}

void WorldSmokeStop(s32 slot) { g_WorldSmoke[slot].interval = 0; }

void WorldUpdateEffects(void) {
    WorldSmoke* smoke;
    WorldSprite* last;
    WorldSprite* first;

    if (g_WorldFinishedSprites != NULL) {
        last = g_WorldLastFinishedSprite;
        if (last != NULL) {
            first = g_WorldFreeSprites;
            g_WorldFreeSprites = g_WorldFinishedSprites;
            g_WorldFinishedSprites = g_WorldLastFinishedSprite = NULL;
            last->next = first;
        }
    }
    WorldSpritesDraw();
    WorldSpritesUpdate();
    for (smoke = g_WorldSmoke; smoke < &g_WorldSmoke[LEN(g_WorldSmoke)]; smoke++) {
        if (smoke->interval > 0 && smoke->timer-- < 2) {
            if (WorldSetActiveEntityWithModelId(smoke->model)) {
                smoke->timer = smoke->interval;
                WorldEffectStart(WorldGetActiveEntity(smoke->model), smoke->effect);
            } else {
                smoke->interval = 0;
            }
        }
    }
}
