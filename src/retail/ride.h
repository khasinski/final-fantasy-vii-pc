#ifndef RIDE_H
#define RIDE_H

#include <game.h>

// What the roller coaster (JET) and the motorcycle game (HIGHWAY) have in common. Both overlays carry their own copy of
// this code, compiled with different options. One source of each module includes each part:
//   ride_nodes.inc    jet_node.c     highway_node.c      the models in the scene
//   ride_models.inc   jet_model.c    highway_model.c     pools of models and triangles
//   ride_frustum.inc  jet_collide.c  highway_collide.c   what lies between the sides of the picture
//   ride_prims.inc    jet_buffer.c   highway_buffer.c    the primitives of a frame
//   ride_objects.inc  jet_object.c   highway_object.c    the free places in the list of objects
//   ride_path.inc     jet_object.c   highway_camera.c    places on a path
//   ride_tim.inc      jet.c          highway_track.c     loading of pictures
//   ride_audio.inc    jet.c          highway_race.c      the end of the music
// project.inc is the same for their assembly.
//
// jet_private.h and highway_private.h set these parameters before they include this header:
//   RIDE_HIGHWAY         only set in HIGHWAY, whose copy has a few functions and fields more, but no lines
//   RIDE_NODES           number of nodes
//   RIDE_MODELS          number of models that fit into the pool
//   RIDE_MODEL_IDS       number of models in the data file
//   RIDE_TRIANGLES, RIDE_TEXTURED_TRIS, RIDE_MODEL_INFO  the places in the data file
//   RIDE_PROJECTION      distance of the screen from the eye
//   RIDE_OBJECT          type of the objects, with the members index, active, node, position and rotation
//   RIDE_PATH_X(x, dx)   X of a place on a path, dx behind the point x of the file
// They also define struct RidePrimBuffer, because each game needs other numbers of primitives.

#define COPY_MATRIX(to, from)                                                                                          \
    (to)->m[0][0] = (from)->m[0][0];                                                                                   \
    (to)->m[0][1] = (from)->m[0][1];                                                                                   \
    (to)->m[0][2] = (from)->m[0][2];                                                                                   \
    (to)->m[1][0] = (from)->m[1][0];                                                                                   \
    (to)->m[1][1] = (from)->m[1][1];                                                                                   \
    (to)->m[1][2] = (from)->m[1][2];                                                                                   \
    (to)->m[2][0] = (from)->m[2][0];                                                                                   \
    (to)->m[2][1] = (from)->m[2][1];                                                                                   \
    (to)->m[2][2] = (from)->m[2][2];                                                                                   \
    (to)->t[0] = (from)->t[0];                                                                                         \
    (to)->t[1] = (from)->t[1];                                                                                         \
    (to)->t[2] = (from)->t[2]

enum RideRotOrder { RIDE_ROT_YXZ = 0, RIDE_ROT_ZYX = 1, RIDE_ROT_XYZ = 2 };

// Bring the node of an object to its place, using enum RideRotOrder.
#define RIDE_PLACE_OBJECT(obj, order)                                                                                  \
    {                                                                                                                  \
        (obj)->node->m.t[0] = (obj)->position.vx;                                                                      \
        (obj)->node->m.t[1] = (obj)->position.vy;                                                                      \
        (obj)->node->m.t[2] = (obj)->position.vz;                                                                      \
        if (order == RIDE_ROT_YXZ) {                                                                                   \
            RotMatrixYXZ(&(obj)->rotation, &(obj)->node->m);                                                           \
        }                                                                                                              \
        if (order == RIDE_ROT_ZYX) {                                                                                   \
            RotMatrixZYX(&(obj)->rotation, &(obj)->node->m);                                                           \
        }                                                                                                              \
        if (order == RIDE_ROT_XYZ) {                                                                                   \
            RotMatrix(&(obj)->rotation, &(obj)->node->m);                                                              \
        }                                                                                                              \
    }

// Positions on a path are 16.16 numbers of points.
#define RIDE_PATH_POINT 0x10000

// Both games pass the number of a pad, but InputReadPadsRaw takes no parameter and returns the keys of both. Its
// prototype allows that only through a cast.
#define RIDE_READ_PADS() (((u32 (*)(s32))InputReadPadsRaw)(1))

// Set dir to the direction of the pad as on a numeric keypad: 8 is up, 9 up and right. Without a key it stays.
#define RIDE_SET_PAD_DIR(dir, keys)                                                                                    \
    {                                                                                                                  \
        if ((keys) & PAD_LEFT) {                                                                                       \
            dir = 4;                                                                                                   \
        }                                                                                                              \
        if ((keys) & PAD_RIGHT) {                                                                                      \
            dir = 6;                                                                                                   \
        }                                                                                                              \
        if ((keys) & PAD_UP) {                                                                                         \
            dir = 8;                                                                                                   \
            if ((keys) & PAD_LEFT) {                                                                                   \
                dir = 7;                                                                                               \
            }                                                                                                          \
            if ((keys) & PAD_RIGHT) {                                                                                  \
                dir = 9;                                                                                               \
            }                                                                                                          \
        }                                                                                                              \
        if ((keys) & PAD_DOWN) {                                                                                       \
            dir = 2;                                                                                                   \
            if ((keys) & PAD_LEFT) {                                                                                   \
                dir = 1;                                                                                               \
            }                                                                                                          \
            if ((keys) & PAD_RIGHT) {                                                                                  \
                dir = 3;                                                                                               \
            }                                                                                                          \
        }                                                                                                              \
    }

typedef struct {
    /* 0x00 */ SVECTOR v0;
    /* 0x08 */ SVECTOR v1;
    /* 0x10 */ SVECTOR v2;
    /* 0x18 */ CVECTOR c0;
    /* 0x1C */ CVECTOR c1;
    /* 0x20 */ CVECTOR c2;
} RideTriangle; // size: 0x24

// Only HIGHWAY draws these, with HighwayDrawDepthFT3 and HighwayDrawBackdropFT3. The words with the texture go to the
// packet as they are.
typedef struct {
    /* 0x00 */ SVECTOR v0;
    /* 0x08 */ SVECTOR v1;
    /* 0x10 */ SVECTOR v2;
    /* 0x18 */ s32 reserved18;
    /* 0x1C */ u32 uv0Clut;
    /* 0x20 */ u32 uv1TPage;
    /* 0x24 */ u32 uv2;
} RideTexturedTriangle; // size: 0x28

typedef struct {
    /* 0x00 */ s16 polyCount; // of both kinds; not read
    /* 0x02 */ s16 unused2;   // only cleared
    /* 0x04 */ s16 triCount;
    /* 0x06 */ s16 texturedTriCount;
    /* 0x08 */ s16 unused8; // only cleared
    /* 0x0A */ s16 : 16;
    /* 0x0C */ RideTriangle* tris;
    /* 0x10 */ RideTexturedTriangle* texturedTris;
    /* 0x14 */ s16 boundsMinX; // the bounds are not read here, JET takes them from RideModelInfo
    /* 0x16 */ s16 boundsMaxX;
    /* 0x18 */ s16 boundsMinZ;
    /* 0x1A */ s16 boundsMaxZ;
    /* 0x1C */ s16 radius; // only set in HIGHWAY
    /* 0x1E */ s16 : 16;
} RideModel; // size: 0x20

// Argument block for the GTE renderers in project.s.
typedef struct {
    /* 0x0 */ RideTriangle* tris;
    /* 0x4 */ POLY_G3* prim;
    /* 0x8 */ OT_TYPE* ot;
    /* 0xC */ RideModel* model;
} RideModelDrawArgs; // size: 0x10

// A model with its place in the scene. The nodes of every depth below the root node form a list, between a head and a
// tail that RideNodesInit links.
typedef struct RideNode {
    /* 0x00 */ RideModel* model;
    /* 0x04 */ MATRIX m;
    /* 0x24 */ struct RideNode* parent;
    /* 0x28 */ s16 modelId;
    /* 0x2A */ s16 index;
    /* 0x2C */ u16 depth;
    /* 0x2E */ char pad2E[2];
    /* 0x30 */ struct RideNode* prev;
    /* 0x34 */ struct RideNode* next;
} RideNode; // size: 0x38

typedef struct {
    /* 0x00 */ s16 triCount;
    /* 0x02 */ s16 texturedTriCount;
    /* 0x04 */ SVECTOR boundsMax;
    /* 0x0C */ SVECTOR boundsMin;
#ifdef RIDE_HIGHWAY
    /* 0x14 */ s16 radius;
    /* 0x16 */ s16 : 16;
#endif
} RideModelInfo; // size: 0x14, in HIGHWAY 0x18

// ride_nodes.inc
#define RIDE_NODE_DEPTHS 10

extern RideNode g_RideNodeListHeads[RIDE_NODE_DEPTHS];
extern RideNode g_RideNodeListTails[RIDE_NODE_DEPTHS];
extern RideNode g_RideNodePool[RIDE_NODES];
extern s16 g_RideNodeFreeList[RIDE_NODES];
extern s16 g_RideNextFreeNode;
extern RideNode g_RideRootNode;

void RideNodesInit(void);
void RideNodeInit(RideNode* node, s16 index);
RideNode* RideNodeAlloc(s16 modelId, s32 unused1, s32 unused2, s32 unused3, RideNode* parent, s32 x, s32 y, s32 z,
                        s16 rotX, s16 rotY, s16 rotZ);
#ifdef RIDE_HIGHWAY
void RideNodeSetTransform(RideNode* node, SVECTOR* rot, VECTOR* pos);
RideNode* RideNodeAllocYXZ(s16 modelId, RideNode* parent, VECTOR* pos, SVECTOR* rot);
#endif
void RideNodeFree(RideNode* node);
s16 RideNodeIndexAlloc(void);
void RideNodeIndexFree(s16 index);
void RideNodeLink(RideNode* node, RideNode* parent);
void RideNodeUnlink(RideNode* node);

// ride_models.inc
extern RideModelInfo* g_RideModelInfo;
extern RideModel* g_RideModelTable[RIDE_MODEL_IDS];
extern RideModel g_RideModelPool[RIDE_MODELS];
extern u32 g_RideModelCount;
extern RideTriangle* g_RideTriangles;
extern s32 g_RideTriangleCursor;
extern RideTexturedTriangle* g_RideTexturedTris;
extern s32 g_RideTexturedTriCursor;

void RideModelsReset(void);
RideModel* RideModelBuild(s32 infoIndex);
RideModel* RideModelAlloc(void);
RideTriangle* RideTrianglesAlloc(s32 count);
RideTexturedTriangle* RideTexturedTrisAlloc(s32 count);

// ride_frustum.inc
extern VECTOR g_RideLeftPlaneNormal;
extern VECTOR g_RideRightPlaneNormal;
extern s32 g_RideLeftPlaneInsideRef; // Its sign is that of the points inside, like the next one.
extern s32 g_RideRightPlaneInsideRef;
extern s32 g_RideLeftPlaneDistance;
extern s32 g_RideRightPlaneDistance;
extern s32 g_RideLeftNormalLength;
extern s32 g_RideRightNormalLength;

void RideFrustumInit(void);
s32 RideVectorInsidePlanes(VECTOR* point);
s32 RideSVectorInsidePlanes(SVECTOR* point);
s32 RideLeftPlaneSide(s32 x, s32 y, s32 z);
s32 RideRightPlaneSide(s32 x, s32 y, s32 z);
s32 RideSphereInsidePlanes(VECTOR* center, s16 radius);
s32 RideSphereInsideLeftPlane(s32 x, s32 y, s32 z, s16 radius);
s32 RideSphereInsideRightPlane(s32 x, s32 y, s32 z, s16 radius);

// ride_prims.inc
typedef struct RidePrimBuffer RidePrimBuffer;

void RidePrimsInit(RidePrimBuffer* prims);
void RidePrimCursorsReset(RidePrimBuffer* prims);

// ride_path.inc
void RidePathSample(u32 pathPosition, SVECTOR* path, VECTOR* position, u8 keepYZ);

// ride_tim.inc
void RideLoadTim(u32* tim);

// ride_audio.inc
void RideAudioFadeOut(void);

#endif
