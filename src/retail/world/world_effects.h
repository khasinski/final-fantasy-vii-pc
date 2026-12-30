#ifndef WORLD_EFFECTS_H
#define WORLD_EFFECTS_H

#include "world_private.h"

// world_effect.c
void WorldEffectStartGrowing(void);
void WorldEffectStart(WorldActor* actor, s32 effect);
void WorldSmokeStart(s32 slot, s32 model, s32 effect, s32 interval);
void WorldSmokeStop(s32 slot);
void WorldUpdateEffects(void);

// world_sprite.c
void InitEffectPool(void);
void WorldSpritesDraw(void);
void WorldSpritesUpdate(void);

// world_trail.c
void WorldActorStartSprites(WorldActor* actor, s32 isMoving);

#endif
