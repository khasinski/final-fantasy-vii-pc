#ifndef RETAIL_MAGIC_SATAN_H
#define RETAIL_MAGIC_SATAN_H

#include "effect.h"

#define SATAN_SPIRITS 8
#define SATAN_TRAIL_LENGTH 8
#define SKULL_VERTICES 309 // of each of the three models of the face

// The last positions of a spirit, one less than there are items: head is the next free one, tail the oldest.
typedef struct {
    s32 head;
    s32 tail;
    s32 count;
    SVECTOR* items[SATAN_TRAIL_LENGTH];
} SatanQueue;

// The way of one spirit, in the space of the scene.
typedef struct {
    s32 frame; // when it starts, -1: never, or it has started
    SVECTOR start;
    SVECTOR target;
    SVECTOR secondTarget;
    VECTOR direction;
    s32 maxTurn;
    s32 speed;
    s32 secondMaxTurn;
} SatanPath;

#define SPIRIT_ARRIVED 0x80000000 // within nearDistance of the target
// The arrival has been dealt with: SPIRIT_ARRIVED is not set again before the spirit has been further away.
#define SPIRIT_ARRIVAL_SEEN 0x40000000
#define SPIRIT_FREE_ROLL 0x10000000 // never set
#define SPIRIT_LIMIT_TURN 0x04000000

// Something that flies to its target in a curve.
typedef struct {
    s32 flags;
    SVECTOR pos;
    SVECTOR lastPos;
    VECTOR direction;
    s32 pad24[4];
    SVECTOR target;
    VECTOR toTarget;
    s32 maxTurn;
    s32 turn;
    s32 wantedTurn;
    s32 speed;
    s32 lastSpeed;
    s32 distance;
    s32 nearDistance;
    VECTOR front; // of the model
    MATRIX rotation;
} SatanSpirit;

// The entry of g_BattleEffectSlots and g_BattleDetachedSlots, for all tasks of the effect.
typedef struct {
    s16 state;
    s16 frame;
    SVECTOR center;
    s16 scale;
    s16 path; // of the spirit; for the glow the growth of its scale
    s16 pad10[2];
    s16 phase; // of the scene, the ground, a spirit or the camera; for MagicWaitScenePart the SCENE_ flag it waits for
    s16 timer; // in the phase; for a spirit its number, for MagicUpdateSatan the frame at which the tint starts to go
    s16 pad18[4];
} HOST_SLOT SatanEffect;

extern SatanEffect g_BattleEffectSlots[];
extern SatanEffect g_BattleDetachedSlots[];
SatanQueue g_MagicQueues[SATAN_SPIRITS];
s32 g_MagicSpiritCount;
SatanSpirit g_MagicSpirits[SATAN_SPIRITS];
extern SatanPath g_MagicPaths[SATAN_SPIRITS];
extern s32 g_MagicSkullModel[];
extern s32 g_MagicSkullModel[];
#undef g_MagicSkullVerts
#define g_MagicSkullVerts ((SVECTOR*)(g_MagicSkullModel + 1)) // those in the model
s32 g_MagicTargetMask;
s32 g_MagicCasterIndex;
// Flags of the scene, for g_MagicFlags. The camera and the functions that wait see them too.
#define SCENE_LEAVE 0x2            // the camera has come to its end; only the unused one sets it
#define SCENE_FIRST_PART 0x40      // the first part is over, the battle may start the second
#define SCENE_SECOND_PART 0x80     // everything is over, the camera script stops too
#define SCENE_ENDING 0x10000000    // the ground has broken up
#define SCENE_ON_CASTER 0x20000000 // the caster is the only target: no spirits, the ground breaks up at once
#define SCENE_WAITING 0x40000000   // between the two parts: the ground and the scene stand still
#define SCENE_DONE 0x80000000      // no more pages to flip
s32 g_MagicFlags;
u8 g_MagicPages[2][HOST_PACKETS(0xC000)];
extern u32 g_MagicTimData[];

s32 g_MagicSceneFlipped; // the caster has a turn near 0, as the party usually does

void MagicMoveSpirit(SatanSpirit* spirit);
void MagicPushQueue(SatanQueue* queue, SVECTOR* item);
void MagicThrowSpirits(void);
void MagicDrawGlows(void);
void MagicRenderGround(RECT* rect);
void MagicInitSatanScene(void);
void MagicWaitScenePart(void);
void MagicSelectSatanPage(void);
void MagicStartSatan(s32 targetMask, s32 casterIndex);
void MagicStartSatanAlt(s32 targetMask, s32 casterIndex);
void MagicCopySkullVerts(SVECTOR* src);
void MagicDiffSkullVerts(SVECTOR* a, SVECTOR* b, SVECTOR* out);
void MagicInitSatanSpirits(void);
void MagicInitSatanQueues(void);

// Models, sprites and animation frames
extern s32 g_MagicSpiritModel[];
extern s32 g_MagicGlowModel[];
extern SpriteRenderDesc g_MagicTrailSprite;

// Positions and transforms
extern VECTOR g_MagicSpiritFront;
SVECTOR g_MagicTrails[SATAN_SPIRITS][SATAN_TRAIL_LENGTH];

// Drawing buffers and scratchpad pointers
extern POLY_FT4 g_MagicGroundMask;
extern POLY_F4 g_MagicGroundClear;
DR_ENV g_MagicDrawEnv;
DR_AREA g_MagicDrawArea;
DR_OFFSET g_MagicDrawOffset;

// Scene state and timing
u16 g_MagicDrawOffsetPos[2];

#endif
