#ifndef RETAIL_MAGIC_METEOR_RAIN_H
#define RETAIL_MAGIC_METEOR_RAIN_H

#include "effect.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos; // pad: frames to wait before the meteor flies
    union {
        SVECTOR velocity; // of a meteor or a spark
        struct {
            s16 number;
            s16 target; // never read
        } spot;         // where a meteor explodes
        struct {
            s16 yaw;
            s16 spin;
            s16 width;
            s16 widthGrowth;
            s16 height;
            s16 heightGrowth;
        } model; // of the explosion and the pillar
    } u;
    s16 size;   // or scale; of the spot of a meteor that of the meteor
    s16 growth; // change of the size; of a glint the speed downwards
    s16 index;  // pool of blasts, next target, frames waited, or the size of a meteor
    s16 pad1E;
} HOST_SLOT MagicMeteorEffect;

extern MagicMeteorEffect g_BattleEffectSlots[];

#define METEOR_SIZE 2560
#define FLIGHT_FRAMES 6

void MagicDrawMeteor(void);

// Models, sprites and animation frames
extern s32 g_MagicDomeModel[];
extern s32 g_MagicFlameConeModel[];
extern s32 g_MagicShockModel[];
extern s32 g_MagicGatherModel[];
extern s32 g_MagicPillarModel[];
extern SpriteRenderDesc g_MagicBlastSprite;
extern BattleSpriteDesc g_MagicGlint;

// Scene state and timing
s32 g_MagicTargets;

// Positions and transforms
SVECTOR g_MagicSource; // pad: size of the caster

#endif
