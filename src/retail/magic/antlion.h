#ifndef RETAIL_MAGIC_ANTLION_H
#define RETAIL_MAGIC_ANTLION_H

#include "effect.h"
#include "work_types.h"
#include "summon_camera.h"
#include "ground_wave.h"

// The ground opens to a pit of whirling sand that swallows the targets, and closes again.
#define PIT_OPEN_FRAMES 30
#define PIT_STAY_FRAMES 60
#define PIT_CLOSE_FRAMES 30
#define PIT_FRAMES (PIT_OPEN_FRAMES + PIT_STAY_FRAMES + PIT_CLOSE_FRAMES)
#define PIT_DEPTH 1000
#define PIT_RINGS 16
#define PIT_SEGMENTS 16

typedef struct {
    SVECTOR* v[4];
    POLY_GT4 groundPrims[2]; // with the picture of the stage, used in turn
    POLY_GT4 sandPrims[4];   // two layers of whirling sand, also in turn
} AntlionPitQuad;

typedef struct {
    SVECTOR verts[PIT_RINGS + 1][PIT_SEGMENTS];
    AntlionPitQuad quads[PIT_RINGS][PIT_SEGMENTS];
    CVECTOR colors[PIT_RINGS + 1]; // greys, with the code of the primitive
} AntlionPitMesh;

// Variables in the scratchpad, of the ground and of the whirling sand
typedef struct {
    s32 pad00[6];
    s32 otz;
    s32 p;
    s32 flag;
    MATRIX mat;
    VECTOR scale;
    CVECTOR color; // only of the sand
} AntlionPitWork;

typedef struct {
    SVECTOR pos;
    SVECTOR turned;
    MATRIX mat;
} AntlionSinkWork;

typedef struct {
    SVECTOR rot; // the angles, then the place that they turn
    MATRIX mat;
    s32 otz;
    s32 p;
    s32 flag;
} AntlionSandWork;

typedef struct {
    s16 startFrame; // EFFECT_DONE ends the task; of a model in the pit: its index
    s16 frame;
    SVECTOR pos;      // of a model in the pit: where it stood
    SVECTOR rot;      // of a target: how it stood; of a grain of sand: its speed
    s16 specialFlags; // of a model in the pit: those before the attack
    s16 pad16[5];
} HOST_SLOT AntlionEffect;

extern ModelRenderDesc g_MagicStageModel;
extern TILE g_MagicClearTile;
extern POLY_FT4 g_MagicMaskPoly;
extern AntlionPitMesh* g_MagicPitMesh;
extern SVECTOR g_MagicVortexRot0;
extern SVECTOR g_MagicVortexRot1;
extern CVECTOR g_MagicSandColor;
extern AntlionSandWork* g_MagicSandWork;
extern s32 g_MagicSandAccum;
DR_ENV g_MagicDrawEnv;
DR_AREA g_MagicDrawArea;
DR_OFFSET g_MagicDrawOffset;
u16 g_MagicDrawOffsetPos[2];
MATRIX g_MagicView;
s16 g_MagicTargetMask;
s32 g_MagicPitScale;
extern s16 g_MagicCameraScript[];
extern u32 g_MagicTimData[];

extern s32 MagicGetPitHeight(SVECTOR* pos);
extern void MagicUpdatePit(void);
extern void MagicDrawPitEffect(void);
extern void MagicUpdateVortex(void);
extern void MagicSinkBystander(void);
extern void MagicSwallowTarget(void);
extern void MagicSpawnSandParticles(void);

#endif
