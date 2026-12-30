#ifndef RETAIL_MAGIC_KNIGHTS_H
#define RETAIL_MAGIC_KNIGHTS_H

#include "effect.h"
#include "summon_camera.h"
#include "view.h"
#include "render_target.h"

#define PORTAL_RINGS 16
#define PORTAL_SECTORS 32
#define LERP(from, to, t) ((from) + ((((to) - (from)) * (t)) >> 12))

// The ground around the knights: rings of vertices that sink and drag the picture of the stage with them.
typedef struct {
    SVECTOR verts[PORTAL_RINGS + 1][PORTAL_SECTORS];
    MagicTileGT4 quads[PORTAL_RINGS][PORTAL_SECTORS];
    u32 colors[PORTAL_RINGS + 1];
} KnightPortalMesh;

#define KNIGHT_BONES 50

typedef struct {
    s16 parent;
    s16 length;
    u32 model; // offset from the skeleton
} KnightBoneInit;

typedef union {
    struct {
        s16 boneCount; // without the first one, the root
        s16 pad02;
        KnightBoneInit bones[1];
    } header;
    u8 bytes[1];
} KnightSkeletonInit;

#define KNIGHT_IN_VIEW 1 // `pos` and the rotation are in the space of the camera, `place` does not count

enum { KNIGHT_AIM_ROTATION, KNIGHT_AIM_POINT, KNIGHT_AIM_DIRECTION };

typedef struct {
    s16 flags;
    s16 pad02;
    u8 pad04[0x20];
    SVECTOR rot; // or the point or the direction to look at, see aim
    SVECTOR pos;
    u8 pad34[4];
    SVECTOR scenePos;
    BattleModelSub bones[KNIGHT_BONES]; // each begins at the end of its parent
    SVECTOR tilt;
    s16 boneLens[KNIGHT_BONES];
    s32* boneModels[KNIGHT_BONES];
    s32* animData;
    s32 animCursor;
    s16 boneCount;
    s16 scale;
    s16 aim;
    s16 fade;
    s32 param; // from g_MagicKnightParams, never read
    s16 swordBone;
    s16 padBB2;
    MATRIX place;
} KnightModel;

// The slot of an attack, of a knight that is drawn, of a spark of him and of a picture that flies away
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR rot; // of a picture, ember or sparkle: its velocity
    KnightModel* knight;
    s16 pad18[4];
} HOST_SLOT KnightEffect;

#define KNIGHTS 13

// The sequence waits through these phases while Arthur and the shattering dome run their own clocks.
#define ARTHUR_RISE_FRAMES 48
#define ARTHUR_HOLD_FRAMES 18
#define ARTHUR_STRIKE_FRAMES 54
#define SHARD_SHAKE_FRAMES 30
#define SHARD_FLIGHT_FRAMES 45

// Where a knight stands: the scene is seen from eye to target.
typedef struct {
    SVECTOR target;
    SVECTOR eye;
} KnightView;

// The trail between two points of a sword.
typedef struct {
    SVECTOR ends[2];
    CVECTOR color;
} KnightTrailDesc;

typedef struct {
    s32* model;
    s16 duration;
    s16 scaleStart;
    s16 scaleEnd;
    s16 scaleEase; // this and the other two: a strength for MagicEaseCamera
    s16 pad0C;
    s16 colorEase;
    s16 rotYEnd;
    s16 rotYEase;
    SVECTOR baseRot;
    s16 unused1C; // -1 for all but Arthur
    s16 pad1E;
} KnightRingDesc;

typedef struct {
    SVECTOR rot;
    VECTOR scale;
    MATRIX mat;
    MATRIX baseMat; // of a spin sphere these two are swapped: this one is drawn
} KnightRingWork;

// Added to the texture offset of a model with MODEL_FLIP_V: 2 for v, as FLIP_V in knights_model_prims.c does
#define FLIP_V_OFFSET 0x200

// The rays, the pulse and the core in the tunnel are drawn around this point in front of the camera.
#define TUNNEL_CENTER_Y -37
#define TUNNEL_CENTER_Z 0x200

extern KnightPortalMesh* g_MagicPortalMesh;
s16 g_MagicTargets;
SVECTOR g_MagicTargetPos[10];
extern KnightRingWork* g_MagicRingWork;
extern ModelRenderDesc g_MagicRingRender;
MATRIX g_MagicPlace; // of the whole scene on the battlefield
KnightModel g_MagicKnightModels[2];
s16 g_MagicFallingUnits; // the targets and their followers
s16 g_MagicFollowers;    // units at the place of a target, which move with it
u8 g_MagicSavedFlags[12];
u8 g_MagicLeaders[12];
s32 g_MagicTunnelDrawn;
void* g_MagicTunnelPrim; // the first two segments of a frame have their own buffer
extern u32 g_MagicKnightFileA[];
extern s32 g_MagicPulseHalo[];
extern s32 g_MagicShatterDomeModel[];

void MagicGetBoneLocalPos(s32 actor, s32 bone, SVECTOR* out);
s32 MagicGetGroundHeight(s32 distance);
void MagicGetKnightPart(MATRIX* bone, SVECTOR* pos);
void MagicInitKnightSkeleton(KnightSkeletonInit* init, KnightModel* knight);
void MagicDrawKnight(KnightModel* knight);
void MagicStepKnightSkeleton(KnightModel* knight);
void* MagicAddUnitPrims(s32 actor, OT_TYPE* ot, s32 shift, void* prim);
void MagicStartKnight(s32* file, KnightModel* knight, void (*update)()); // none of their results is used
void MagicSpawnSwordTrail(KnightModel* knight, s32 duration, KnightTrailDesc* desc);
void MagicDrawEmber(void);
void MagicQueueKnightDamage(void);
void* MagicAddTintedModel(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* prim, CVECTOR* tint, s32 fade);

// Parts that the sequence starts
void MagicSpawnFallingTarget(s32 index);
void MagicUpdatePortal(void);
void MagicSpawnDebris(void);
void MagicUpdatePillar(void);
void MagicUpdateFirstKnight(void);
void MagicUpdateKnight2(void);
// From here on the attacks have a result type but never set a result: as void functions they do not match.
s32 MagicUpdateKnight3(void);
s32 MagicUpdateKnight4(void);
s32 MagicUpdateKnight5(void);
s32 MagicUpdateKnight6(void);
s32 MagicUpdateKnight7(void);
s32 MagicUpdateKnight8(void);
s32 MagicUpdateKnight9(void);
s32 MagicUpdateKnight10(void);
s32 MagicUpdateKnight11(void);
s32 MagicUpdateKnight12(void);
s32 MagicUpdateArthur(void);
void MagicStartTunnelA(void);
void MagicStartTunnelB(void);
void MagicStartTunnelRays(void);
void MagicStartTunnelMist(void);
void MagicStartTunnelPulse(void);
void MagicStartTunnelCore(void);
void MagicStartOutwardRays(void);
void MagicDrawShatter(void);

// Looks where the targets are and starts a ring of a slash at each of them.
#define TRIGGER_SLASH_RINGS(effect, spawn)                                                                             \
    if (!g_BattlePaused) {                                                                                             \
        if ((effect)->frame == 0) {                                                                                    \
            s32 i;                                                                                                     \
            for (i = 0; i < NUM_BATTLE_ACTOR; i++) {                                                                   \
                if ((g_MagicTargets >> i) & 1) {                                                                       \
                    MagicGetBoneLocalPos(i, FIRST_BONE(i), &g_MagicTargetPos[i]);                                      \
                }                                                                                                      \
            }                                                                                                          \
        }                                                                                                              \
        MagicAnimationRegister(g_MagicTargets, 0, 0, spawn);                                                           \
        if (++(effect)->frame > 0) {                                                                                   \
            (effect)->startFrame = EFFECT_DONE;                                                                        \
        }                                                                                                              \
    }

// The renderers select the primitive type internally and return the next free byte.
void* MagicAddScrolledModel(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* prim, s32 offset, s32 flip);
void* MagicAddShards(ModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* prim, MATRIX* mats, u32* colors);
void* MagicAddShiftedModel(MovedModelRenderDesc* desc, OT_TYPE* ot, s32 shift, void* prim);

#endif
