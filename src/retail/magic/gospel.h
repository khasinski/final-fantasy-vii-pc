#ifndef MAGIC_GOSPEL_H
#define MAGIC_GOSPEL_H

#include "effect.h"
#include "work_types.h"

#define PARTICLE_COUNT 300

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
} MagicParticle;

typedef struct {
    s16 startFrame; // of an angel: its shape; of a burst: its colour; of MagicUpdateTarget: the target
    s16 frame;
    SVECTOR pos;    // of an angel, vx: its distance from the middle, vz: its step down or up a frame
    SVECTOR angles; // of a flare: how far it flies
    s16 size;       // of a flare, a burst and a disc
    s16 pad16;
    s16 spin; // of an angel
    s16 pad1A[3];
} HOST_SLOT MagicGospelEffect;

typedef void (*MagicParticleTask)(MagicParticle*);

extern MagicGospelEffect g_BattleEffectSlots[];
MATRIX g_MagicView;
MATRIX g_MagicScene;
s32 g_MagicHitTargets;
extern ScaleWork* g_MagicAngelWork;
extern ScaleWork* g_MagicShaftWork;
extern ScaleWork* g_MagicColumnWork;

#define ANGEL_SHAPES 10
extern SVECTOR* g_MagicAngelShapes[ANGEL_SHAPES];
SpriteAnim g_MagicBurstFrames;
extern SpriteAnim g_MagicSplashFrames;

MagicParticle* MagicAddParticle(MagicParticleTask task);
void MagicAddRain(void);
void MagicUpdateDome(void);
void MagicDrawAngel(void);
void MagicAddShafts(void);
void MagicDrawFlare(void);
void MagicAddColumns(void);
void MagicClearParticles(void);
void MagicUpdateParticles(void);

void MagicDrawPuddles(void); // the puddles, which mirror the sky
void MagicDrawSky(void);     // the whirl of clouds in the sky

#endif
