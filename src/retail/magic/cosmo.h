#ifndef MAGIC_COSMO_H
#define MAGIC_COSMO_H

#include "effect.h"
#include "hit_draw.h"

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of a streak
    s16 angle;
    s16 kind; // of a rock: its model
    s16 pad18[3];
    s16 caster; // never read
} HOST_SLOT MagicCosmoEffect;

#define STREAK_STEPS 10 // of a streak from its start to the middle of the orb

extern MagicCosmoEffect g_BattleEffectSlots[];
extern MagicCosmoEffect g_BattleDetachedSlots[];

void MagicDrawFlash(void);
void MagicDrawGlint(void);
void MagicDrawRock(void);
void MagicDrawShockwave(void);
void MagicDrawBeam(void);
void MagicDrawPillar(void);
void MagicDrawStreak(void);
void MagicDrawCharge(void);
void MagicDrawSparks(void);
void MagicDrawRings(void);

// Models, sprites and animation frames
extern ModelRenderDesc g_MagicOrb;
extern s32 g_MagicOrbModel[];
extern s32 g_MagicOrbGlowModel[];
extern SpriteRenderDesc g_MagicOrbHalo;
extern SpriteRenderDesc g_MagicSpark;
extern ModelRenderDesc g_MagicRing;
extern ModelRenderDesc g_MagicShockwave;
extern ModelRenderDesc g_MagicBeam;
extern s32 g_MagicBeamModel[];
extern s32* g_MagicBeamGlowModels[8];
extern ModelRenderDesc g_MagicPillar;
extern s32* g_MagicPillarModels[8];
extern s32 g_MagicPillarGlowModel[];
extern ModelRenderDesc g_MagicStreak;

// Positions and transforms
extern SVECTOR g_MagicOrbRotation;
extern SVECTOR g_MagicRingSpin;
extern VECTOR g_MagicRingOuterScale;
extern SVECTOR g_MagicShockwaveRotation;
extern SVECTOR g_MagicBeamRotation;
extern SVECTOR g_MagicPillarRotation;
extern SVECTOR g_MagicStreakRotation;
extern VECTOR g_MagicStreakScale;

// Scene state and timing
s16 g_MagicOrbScale;
extern s16 g_MagicSparkScale;
extern s16 g_MagicRingLevel;
extern s16 g_MagicBeamLevel;

#endif
