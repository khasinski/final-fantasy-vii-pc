#ifndef RETAIL_MAGIC_VAHAMUT0_H
#define RETAIL_MAGIC_VAHAMUT0_H

#include "effect.h"
#include "summon_camera.h"
#include "view.h"
#include "sprite_tile.h"
#include "tri_pers3.h"
#include "work_types.h"

// The summon Bahamut ZERO.

// The slot of most parts of the effect; the others have a view of their own.
typedef struct {
    s16 startFrame; // EFFECT_DONE ends the part
    s16 frame;
    SVECTOR pos;
    SVECTOR rot;
    s16 pad14[4];
    s16 scale; // of a spark: only its width
    s16 spin;
} HOST_SLOT Vahamut0Effect;

// The slot of the planet: its own rotation and that of its clouds.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR planetRot;
    SVECTOR cloudRot;
    s16 pad14[6];
} HOST_SLOT Vahamut0Planet;

// How long the sky, the stars and the planet of the scene in space are drawn
#define SPACE_FRAMES 550

typedef struct {
    SVECTOR point; // first angles, then the end of the shaft
    VECTOR scale;
    MATRIX local;
    MATRIX mat;
    s32 flag;
} Vahamut0ShaftWork;

// The bone of Bahamut whose matrix places what comes out of the mouth: glow, rings, sparks and beam
#define VAHAMUT0_MOUTH_BONE 6
#define VAHAMUT0_MOUTH_MATRIX (g_BattleModels[EFFECT_MODEL_SLOT].bones[VAHAMUT0_MOUTH_BONE].m)

typedef struct {
    s32 unused00[2];
    VECTOR heading; // the z axis of the scene as the camera sees it, without its height
    MATRIX pitch;   // how far the camera looks up or down, then the view without it
} Vahamut0StarWork;

typedef struct {
    s16 anim;     // from 1
    s16 distance; // along the axis of the flare
} Vahamut0LensFlare;

typedef struct {
    s32 unused00[10];
    s32 flag;
} Vahamut0ColumnWork;

// The pool of the rays and the smoke of the blast. Its records are laid out like the slots of the effect.
#define PARTICLE_COUNT 500

typedef Vahamut0Effect MagicParticle;
typedef void (*MagicParticleTask)(MagicParticle*);

// The effect loads its parts one after another into the same buffers. A file is
// the number of its parts, their offsets in words, then the parts.
extern u32 g_MagicFile[];
u32 g_MagicHoleFile[61062];
#define FILE_PART(file, index) (&(file)[(file)[index]])

extern Vahamut0Effect g_BattleEffectSlots[];
MagicParticle* g_MagicParticles;
MagicParticleTask g_MagicParticleTasks[PARTICLE_COUNT];
extern SVECTOR* g_MagicMorphWork; // the four blended vertices of a face
extern QuadWork* g_MagicSpriteWork;
extern ModelRenderDesc g_MagicPlanetModel;
extern ModelRenderDesc g_MagicCloudModel;
extern VECTOR g_MagicPlanetScale;
extern VECTOR g_MagicCloudScale;
extern ScaleWork* g_MagicPlanetWork;
extern MagicTileDesc g_MagicStarTile;
extern MagicTileDesc g_MagicNebulaTiles[3];
extern DVECTOR g_MagicNebulaPos[3];
extern Vahamut0StarWork* g_MagicStarWork;
s32 g_MagicHeadingLength; // squared
extern MATRIX g_MagicSkyMat;
extern MATRIX* g_MagicSkyWork;
extern VECTOR g_MagicSkyScale;
extern ModelRenderDesc g_MagicSkyModel;
extern SVECTOR g_MagicCrescentPos;
extern ModelRenderDesc g_MagicCrescentModel;
extern SVECTOR g_MagicSunGlowPos;
extern ModelRenderDesc g_MagicSunGlowModel;
extern s32 g_MagicSunriseStage;
extern Vahamut0LensFlare g_MagicLensFlares[5];
extern SpriteRenderDesc g_MagicLensFlareSprite;
extern CVECTOR g_MagicLensFlareColor;
extern SpriteAnim* g_MagicLensFlareAnims[4];
extern SVECTOR g_MagicLensFlarePos;
extern MATRIX* g_MagicLensFlareWork;
extern ModelRenderDesc g_MagicStreakModel;
extern ScaleWork* g_MagicStreakWork;
extern SVECTOR g_MagicFlarePos;
extern ModelRenderDesc g_MagicFlareModel;
extern ModelRenderDesc g_MagicRingModel;
extern MATRIX g_MagicRingMat;
extern MATRIX* g_MagicRingWork;
extern s32 g_MagicRingRest;
extern ModelRenderDesc g_MagicGlowModel;
extern MATRIX g_MagicGlowMat;
extern SVECTOR g_MagicGlowPos;
extern ScreenRayWork* g_MagicSparkWork;
s32 g_MagicSparkAngle;
extern ModelRenderDesc g_MagicBallModel;
extern ModelRenderDesc g_MagicShaftModel;
extern ModelRenderDesc g_MagicTipModel;
extern MATRIX g_MagicShaftEndMat;
extern SVECTOR g_MagicShaftRot;
extern SVECTOR g_MagicMouthRot;
extern Vahamut0ShaftWork* g_MagicShaftWork;
extern ModelRenderDesc g_MagicShockModel;
extern SVECTOR g_MagicShockRot;
extern ScaleWork* g_MagicShockWork;
extern ModelRenderDesc g_MagicDarkDiscModel;
extern SVECTOR g_MagicDarkDiscRot;
extern ScaleWork* g_MagicDarkDiscWork;
extern TILE g_MagicBgTiles[2];
extern s32 g_MagicBgFlip;
extern ModelRenderDesc g_MagicHoleModelA;
extern ModelRenderDesc g_MagicHoleModelB;
extern SVECTOR g_MagicHoleRotA;
extern SVECTOR g_MagicHoleRotB;
extern MATRIX g_MagicHoleMatA;
extern MATRIX g_MagicHoleMatB;
extern VECTOR* g_MagicHoleScale;
u8* g_MagicHoleDeltasA;
u8* g_MagicHoleDeltasB;
extern ModelRenderDesc g_MagicGleamModel;
extern ModelWork* g_MagicGleamWork;
extern ModelRenderDesc g_MagicHitFlashModel;
extern SVECTOR g_MagicHitFlashPos;
extern ModelRenderDesc g_MagicDomeModel;
extern ScaleWork* g_MagicDomeWork;
extern ModelRenderDesc g_MagicWaveRingModel;
extern ScaleWork* g_MagicWaveRingWork;
extern ModelRenderDesc g_MagicRayModel;
extern MATRIX g_MagicRayMat;
extern MATRIX* g_MagicRayWork;
extern SpriteRenderDesc g_MagicSmokeSprite;
extern SpriteAnim g_MagicSmokeAnim;
extern ModelRenderDesc g_MagicColumnModel;
extern ModelRenderDesc g_MagicColumnGlowModel;
extern MATRIX g_MagicColumnMat;
extern MATRIX g_MagicColumnGlowMat;
extern Vahamut0ColumnWork* g_MagicColumnWork;

void* MagicAddMorphedPrims(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* buffer, u8* deltas, s32 weight);
MagicParticle* MagicAddParticle(MagicParticleTask task);
void* MagicAddProjectedSprite(SpriteRenderDesc* desc, OT_TYPE* ot, s32 shift, POLY_FT4* prim);
void MagicDrawCrescent(void);
void MagicDrawSunGlow(void);
void MagicDrawLensFlares(void);
void MagicUpdateStreak(void);
void MagicUpdateRing(void);
void MagicUpdateSpark(void);

// Parts that the sequence starts
void MagicClearParticles(void);
void MagicUpdateParticles(void);
void MagicDrawPlanet(void);
void MagicDrawSkyModel(void);
void MagicDrawStars(void);
void MagicSpawnSunrise(void);
void MagicSpawnStreaks(void);
void MagicDrawFlareRing(void);
void MagicSpawnRings(void);
void MagicDrawMouthGlow(void);
void MagicSpawnSparks(void);
void MagicDrawBeamShaft(void);
void MagicDrawShock(void);
void MagicDrawDarkDisc(void);
void MagicDrawCloudHole(void);
void MagicDrawCloudHoleBg(void);
void MagicDrawGleam(void);
void MagicDrawHoleGlow(void);
void MagicDrawColumn(void);
void MagicSpawnSmoke(void);
void MagicDrawHitFlash(void);
void MagicDrawDome(void);
void MagicDrawWave(void);
void MagicSpawnWaveRings(void);
void MagicSpawnRays(void);

#endif
