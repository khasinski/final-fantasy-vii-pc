#ifndef BATTLE_PRIVATE_H
#define BATTLE_PRIVATE_H

// for the battle module only: BATTLE, BATINI and BATRES, and the battle and magic code of the full game
#include "battle/battle.h"
#include "battle/battle_menu.h"
#include "magic/magic.h"
#include "battle/battle_random.h"
#include "main/overlay.h"

#define HIT_OPCODE_DELIM 0x08
#define BATTLE_EVENT_QUEUE_SIZE 128

// Battle timers
// The timer accumulators are fixed-point values: the low *_FRAC_BITS bits are a fraction
// carried to the next update, the rest is whole ticks. Status timers count down one per
// tick. The HP change uses the same split, giving whole HP.
// See the Battle Mechanics FAQ for more details.
#define BATTLE_TIMER_FRAC_BITS 13       // global and var timers: 8192 per tick
#define BATTLE_CONST_TIMER_FRAC_BITS 12 // const timer: 4096 per tick
#define BATTLE_HP_CHANGE_FRAC_BITS 15

#define BATTLE_CONST_SPEED_NORMAL ((1 << BATTLE_CONST_TIMER_FRAC_BITS) / 60) // 1 tick per 60 updates

#define BATTLE_TICKS(x) ((x) >> BATTLE_TIMER_FRAC_BITS)
#define BATTLE_CONST_TICKS(x) ((x) >> BATTLE_CONST_TIMER_FRAC_BITS)
#define BATTLE_HP_DELTA(x) ((x) >> BATTLE_HP_CHANGE_FRAC_BITS)
#define BATTLE_TIMER_FRAC(x) ((x) & ((1 << BATTLE_TIMER_FRAC_BITS) - 1))
#define BATTLE_CONST_FRAC(x) ((x) & ((1 << BATTLE_CONST_TIMER_FRAC_BITS) - 1))
#define BATTLE_HP_FRAC(x) ((x) & ((1 << BATTLE_HP_CHANGE_FRAC_BITS) - 1))

// Timer accumulators are double buffered: BattleAdvanceTimers adds into the current set
// from the VSync interrupt, while BattleProcessTimers (BATTLE_Main) flips the index and
// consumes the other set, so an interrupt arriving mid-consume never loses an update.
// volatile: shared with the interrupt handler, so it must be re-read from memory.
extern volatile s32 g_BattleTimerBufferIndex;

// Added to by BattleAdvanceTimers, on every VSync while the time runs.
// Var timers scale with the Battle Speed setting and Haste/Slow, const timers only
// with Haste/Slow, and the global timer only counts down Stop.
extern s32 g_BattleGlobalTimerAccum[2];
extern s32 g_BattleVarTimerAccum[2][NUM_BATTLE_ACTOR];
extern s32 g_BattleConstTimerAccum[2][NUM_BATTLE_ACTOR];

// Fractions carried over between BattleProcessTimers calls
extern s32 g_BattleVarTimerFrac[NUM_BATTLE_ACTOR];
extern s32 g_BattleConstTimerFrac[NUM_BATTLE_ACTOR];
extern s32 g_BattleHpChangeFrac[NUM_BATTLE_ACTOR];

enum QueueMethod {
    QUEUE_LOAD_IMAGE,
    QUEUE_STORE_IMAGE,
    QUEUE_MOVE_IMAGE,
    QUEUE_CLEAR_IMAGE,
};

// low nibble of a stack entry's header byte; also the width of memory reads/writes
typedef enum {
    /* 0x00 */ WIDTH_BIT,  // 1 bit
    /* 0x01 */ WIDTH_BYTE, // 8 bits
    /* 0x02 */ WIDTH_HALF, // 16 bits
    /* 0x03 */ WIDTH_WORD  // 32 bits in memory; stack entries and script constants keep the low 24 bits
} ScriptVmValueWidth;

// Opcodes of BattleOpcodeMakeMath and BattleScriptCompare
typedef enum {
    /* 0x30 */ SCRIPT_OP_ADD = 0x30,
    /* 0x31 */ SCRIPT_OP_SUB,
    /* 0x32 */ SCRIPT_OP_MUL,
    /* 0x33 */ SCRIPT_OP_DIV,
    /* 0x34 */ SCRIPT_OP_MOD,
    /* 0x35 */ SCRIPT_OP_AND,
    /* 0x36 */ SCRIPT_OP_OR,
    /* 0x37 */ SCRIPT_OP_NOT,
    /* 0x40 */ SCRIPT_OP_EQ = 0x40,
    /* 0x41 */ SCRIPT_OP_NE,
    /* 0x42 */ SCRIPT_OP_GE,
    /* 0x43 */ SCRIPT_OP_LE,
    /* 0x44 */ SCRIPT_OP_GT,
    /* 0x45 */ SCRIPT_OP_LT,
} ScriptVmOpcode;

// Start of the script addresses of g_BattleState and of a unit's BattleUnit; below are the unit's own variables
#define SCRIPT_ADDR_BATTLE 0x2000
#define SCRIPT_ADDR_UNIT 0x4000

// Kind of a VM stack entry: the high nibble of its header byte
typedef enum {
    OPERAND_VALUE, // Stores a single value on the stack, loads into each unit's var slot with a mask of ALL_UNITS_MASK
    OPERAND_ADDRESS, // Stores and loads a 16-bit (bit) address; the header's width is the size of the data it points to
    OPERAND_SET      // Stores and loads a value per unit, filtered with a mask
} ScriptVmOperandKind;

// BattleActionQueueEntry.type
typedef enum {
    /* 0x00 */ QUEUE_ENTRY_FADE_OUT,
    /* 0x01 */ QUEUE_ENTRY_ACTION,
    /* 0x02 */ QUEUE_ENTRY_MESSAGE,
    /* 0x03 */ QUEUE_ENTRY_EFFECT_ONLY, // no animation of the unit: a reflected spell, or one repeated by Quadra Magic
    /* 0x04 */ QUEUE_ENTRY_SCALE,
    /* 0x05 */ QUEUE_ENTRY_SHOW_STATUS,
} BattleQueueEntryType;

// What the actors do on the screen, drained by BattleQueue1Execute
typedef struct {
    /* 0x00 */ s8 actorSlot;      // -1 ends the queue
    /* 0x01 */ s8 type;           // BattleQueueEntryType
    /* 0x02 */ s8 attackEffectId; // message: not 0 = with sound
    /* 0x03 */ s8 cmdIndex;       // message: frames on the screen, 0 = as BattleGetMessageDuration has it
    /* 0x04 */ s8 reserved4;      // always 0
    /* 0x05 */ s8 animId;         // message: delay; scale: target scale, 16 = full size
    /* 0x06 */ s16 param;         // action: displayed action index; message: string ID; scale: frames
    /* 0x08 */ s16 cameraId;
    /* 0x0A */ s16 targetIndex; // first g_BattleQueueTargets entry, -1 = none
} BattleActionQueueEntry;       // size:0xC

// The start of every slot; an id of -1 frees it
typedef struct {
    s16 id;
    s16 state;
    u8 pad[0x1C];
} BattleSlotHeader;

// A model moving in a straight line, a jump or a hop
typedef struct {
    s16 id;
    s16 state;
    s16 framesLeft;
    s16 stepY;
    s16 actor;
    s16 target;
    s16 stepX;
    s16 stepZ;
    s32 landingY;  // a hop keeps its row of g_BattleHopHeights here
    s32 riseY;     // jump: step of each frame of the rise; jump across: height reached while moving
    u8 delay;      // a hop counts its frames here
    u8 riseFrames; // jump across: frames of the fall after the move
    u8 moveFrames;
    u8 pad[5];
} BattleMoveSlot;

// A model sliding by a constant step
typedef struct {
    s16 id;
    s16 state;
    s16 framesLeft;
    s16 pad0;
    s16 actor;
    s16 stepX;
    s16 stepZ;
    u8 pad1[0x12];
} BattleSlideSlot;

typedef struct {
    s16 id;
    s16 state;
    s16 framesLeft;
    s16 pad0;
    s16 actor;
    s16 stepY;
    u8 pad1[0x14];
} BattleRiseSlot;

typedef struct {
    s16 id;
    s16 state;
    s16 framesLeft;
    s16 pad0;
    s16 actor;
    s16 startAngle;
    s16 endAngle;
    s16 step;
    u8 pad1[0x10];
} BattleTurnSlot;

typedef struct {
    s16 id;
    s16 state;
    s16 framesLeft;
    s16 actor;
    s16 stepR;
    s16 stepG;
    s16 stepB;
    s16 stepAlpha;
    u8 pad[0x10];
} BattleModelFadeSlot;

// Death animation of an enemy
typedef struct {
    s16 id;
    s16 state;
    s16 framesLeft;
    s16 playSound;
    s16 actor;
    s16 red;
    u8 pad[0x14];
} BattleDeathSlot;

// One effect slot driven by BattleAnimationUpdate, allocated by
// MagicAnimationRegister.
typedef struct {
    s16 targetCursor; // bit index into TargetMask; -1 retires the slot
    s16 frameCounter; // counts up to FrameStep
    s16 targetMask;
    s16 callbackArg; // handed to Callback as its second argument
    s16 frameStep;   // 0 fans out to every target in one frame
    s16 pad0;
    void (*Callback)(s32, s32);
    char pad1[0x10];
} MagicAnimationData;

// Shows the name of the running action
typedef struct {
    s16 id;
    s16 state;
    s16 framesLeft;
    s16 delayLeft;
    u8 pad[0x18];
} BattleActionNameSlot;

typedef struct {
    s16 id;
    s16 state;
    s16 framesLeft;
    s16 impactIndex;
    s16 target;
    s16 damage;
    s16 attacker;
    s16 damageFlags;
    s32 sfxId;
    s32 effectId; // -1 for none
    u8 noDamage;
    u8 targetIndex;
    u8 pad[6];
} BattleImpactSlot;

typedef struct {
    s16 cursor; // -1 once every target is sent
    s16 frame;
    s16 delay;
    s16 interval;
    s16 targetMask;
    u8 pad[0x16];
} BattleTargetEventSlot;

// Brightness of the full-screen fade, 8.8 fixed point
typedef struct {
    s16 id;
    s16 state;
    s32 level;
    s32 pad0;
    s32 step;
    u8 pad1[0x10];
} BattleScreenRampSlot;

// g_BattleStageTint.level on its way to a new value, 16.16 fixed point
typedef struct {
    s16 id;
    s16 state;
    s32 level;
    s32 step;
    s32 framesLeft;
    u8 pad[0x10];
} BattleStageRampSlot;

// The pillars of light around a unit that casts
typedef enum {
    PILLAR_GROW,
    PILLAR_BURST,
    PILLAR_SHRINK,
    PILLAR_SPARKS, // PILLAR_GROW and a shower of sparks
} BattlePillarType;

typedef struct {
    s16 id;
    s16 frame;
    SVECTOR pos;
    u8 pad[0x10];
    void (*spawnCallback)(void); // BattlePillarRepeatTick: the pillar to start again and again
} BattlePillarSlot;

typedef struct {
    s16 palette; // -1 frees the slot
    s16 frame;
    SVECTOR pos;
    s16 dirX;
    s16 dirY;
    u8 pad0[4];
    s16 perpX;
    s16 perpY;
    u8 pad1[8];
} BattleSparkSlot;

typedef struct {
    s16 flags; // -1 frees the slot
    s16 frame;
    SVECTOR pos;
    s8* script;
    s16 pad0;
    s16 scale;
    u8 pad1[4];
    s16 depthBias;
    u8 pad2[6];
} BattleKeyframeEffectSlot;

typedef struct {
    s16 animAndFlags; // index into g_BattleParticleAnims, and KEYFRAME_MIRROR; -1 frees the slot
    s16 frame;
    SVECTOR pos;
    u8 pad0[6];
    s16 scale;
    s16 offsetX;
    s16 offsetY;
    s16 depthBias;
    s16 clutBias;
    u8 pad1[4];
} BattleKeyframeParticleSlot;

typedef struct {
    s16 id; // BattleEffectDustClouds keeps its actor here
    s16 frame;
    SVECTOR pos;
    s16 delay;
    s16 scaleX;
    s16 scaleY;
    s16 actor;
    u8 pad[0xC];
} BattleSparkleSlot;

// Light on the ground under a shot or a hit
typedef struct {
    s16 dark; // -1 frees the slot
    s16 state;
    s16 pad0;
    s16 pad1;
    SVECTOR pos;
    u8 pad2[0x10];
} BattleGroundGlowSlot;

typedef struct {
    s16 bounces; // -1 frees the slot
    s16 pad0;
    s16 pad1;
    s16 actor;
    SVECTOR pos;
    SVECTOR velocity;
    s16 facing;
    u8 pad2[6];
} BattleBounceParticle;

typedef struct {
    s16 id;
    s16 state;
    s16 framesLeft;
    s16 param; // sound, icon or unit to use when the time is up
    s16 actor;
    u8 pad[0x16];
} BattleDelaySlot;

typedef struct {
    s16 id;
    s16 state;
    s16 framesLeft;
    u8 pad[0x1A];
} BattleFadeSlot;

typedef struct {
    s16 id;
    s16 state;
    s16 framesLeft;
    s16 pad0;
    s16 lowerY;
    s16 upperY;
    u8 pad1[0x14];
} BattleBandsSlot;

typedef struct {
    s16 id;
    s16 scaleStep;
    s16 framesLeft;
    s16 actor;
    u8 pad[0x18];
} BattleModelScaleSlot;

typedef struct {
    s16 id;
    s16 state;
    s16 framesLeft;
    s16 pad0;
    s16 colorStep;
    u8 pad1[0x16];
} BattleScreenFadeSlot;

typedef struct {
    s16 id;
    s16 pillarType; // BattlePillarType
    s16 soundId;
    u8 pad[0x1A];
} BattlePillarStartSlot;

typedef struct {
    s16 id;
    u8 pad0[6];
    s16 actor;
    u8 pad1[0xA];
    s32 iconId; // keyframe effect, and KEYFRAME_MIRROR
    u8 pad2[8];
} BattleHitIconSlot;

typedef struct {
    s16 id;
    s16 scriptId; // stops when the actor has started another one
    s16 framesLeft;
    s16 actor;
    u8 pad0[8];
    u8* script;
    s32 pad1;
    u8 scriptPos;
    u8 pad2[7];
} BattleTextureScriptSlot;

typedef struct {
    s16 id;
    s16 state;
    s16 framesLeft;
    s16 screenX;
    s16 screenY;
    s16 baseY;
    s16 frame;
    s16 damage;
    s32 actor;
    s32 damageFlags;
    u8 pad[8];
} BattleDamagePopupSlot;

typedef struct {
    s16 id;
    s16 state;
    s16 framesLeft;
    s16 pad0;
    s16 actor;
    s16 baseZ;
    u8 pad1[0x14];
} BattleModelShakeSlot;

typedef struct {
    s16 id;
    s16 state;
    s16 framesLeft;
    s16 pad0;
    s16 impactIndex;
    s16 targetIndex;
    u8 pad1[0x14];
} BattleImpactCommitSlot;

// One piece of a trail: a quad between this edge and the next one, both fading out
typedef struct BattleTrailSlot {
    s16 id;
    s16 state;
    SVECTOR base;
    SVECTOR tip;
    s32 color;
    s32 colorStep;
    struct BattleTrailSlot* next;
} BattleTrailSlot;

// The moving bone or weapon that leaves the trail
typedef struct {
    s16 id;
    s16 frame;
    MATRIX* matrix;
    BattleTrailSlot* last;
    s32 color;
    s32 colorStep;
    s16 tipZ; // of the other end of the edge, seen from the bone
    s16 duration;
    u8 pad[8];
} BattleTrailSpawnerSlot;

typedef struct {
    s16 id;
    s16 frame;
    s32* model;
    s16 actor;
    u8 pad[0x16];
} BattleActorFlashSlot;

#define GUN_FIRE_NO_CASINGS 0x80

typedef struct {
    s16 id;
    s16 elapsed;
    s16 target;
    s16 actor;
    s16 delay;
    s16 flags; // number of frames, and GUN_FIRE_NO_CASINGS
    u8 pad[0xE];
    s16 depth;
    MATRIX* matrix;
} BattleGunFireSlot;

typedef union {
    BattleSlotHeader base;
    BattleDamagePopupSlot damagePopup;
    BattleModelShakeSlot modelShake;
    BattleImpactCommitSlot impactCommit;
    BattleTrailSpawnerSlot trailSpawner;
    BattleTrailSlot trail;
    BattleActorFlashSlot actorFlash;
    BattleGunFireSlot gunFire;
    BattlePillarSlot pillar;
    BattleSparkSlot spark;
    BattleKeyframeEffectSlot keyframeEffect;
    BattleKeyframeParticleSlot keyframeParticle;
    BattleSparkleSlot sparkle;
    BattleGroundGlowSlot groundGlow;
    BattleBounceParticle bounceParticle;
    BattleDelaySlot delay;
    BattleFadeSlot fade;
    BattleBandsSlot bands;
    BattleModelScaleSlot modelScale;
    BattleScreenFadeSlot screenFade;
    BattlePillarStartSlot pillarStart;
    BattleHitIconSlot hitIcon;
    BattleTextureScriptSlot textureScript;
} HOST_SLOT BattleDetachedSlot;

typedef union {
    BattleSlotHeader base;
    BattleMoveSlot move;
    BattleSlideSlot slide;
    BattleRiseSlot rise;
    BattleTurnSlot turn;
    BattleModelFadeSlot modelFade;
    BattleDeathSlot death;
} BattleMovementSlot;

typedef union {
    BattleSlotHeader base;
    MagicAnimationData magicAnimation;
    BattleActionNameSlot actionName;
    BattleImpactSlot impact;
    BattleTargetEventSlot targetEvent;
    BattleScreenRampSlot screenRamp;
    BattleStageRampSlot stageRamp;
    BattleModelScaleSlot modelScale;
    BattleFadeSlot fade;
    BattleDeathSlot death;
} HOST_SLOT BattleEffectSlot;

typedef struct {
    s32 method; // enum QueueMethod
    RECT* rect;
    u32* ptr;
    s32 x;
    s32 y;
} BattleImageQueueEntry;

typedef struct {
    short vx, vy, vz;
} ShortVectorXYZ;

// Offsets in an unpacked file from its start, the number of them stands in front. A file of an enemy or a stage
// ends with its texture; that of a player with the texture and the models of 16 weapons.
typedef union {
    u32 offsets[1];
    u8 bytes[1];
} BattleUnpackedFile;

#define MODEL_FILE_WEAPONS 16
#define MODEL_FILE_TEXTURE(offsets) ((offsets)[(offsets)[0]])
#define PLAYER_FILE_TEXTURE(offsets) ((offsets)[(offsets)[0] - MODEL_FILE_WEAPONS])
#define PLAYER_FILE_WEAPON(offsets, count, weapon) ((offsets)[(count) + (weapon) - (MODEL_FILE_WEAPONS - 1)])

#define PLAYER_WEAPON_ANIMS 52 // animations of the weapon follow those of the unit
#define ENEMY_WEAPON_ANIMS 16
#define EFFECT_ANIMS 44 // replaced by those of a limit break
#define NUM_EFFECT_ANIMS 8

// Follows the vertices of a model
typedef struct {
    s16 triangleCount;
    s16 tpage; // bits 0x19F of the texture page; the loaders add the unit's page
} BattleModelPrimHeader;

// A model as BattleModelAddPrims reads it
typedef struct {
    s32 vertexBytes; // from vertices to the BattleModelPrimHeader
    u8 vertices[1];
} BattleModelMesh;

// A packed animation, see BattleModelReadAnimStream
typedef struct {
    u16 pad0; // nothing reads it
    u16 size; // of data, in bytes
    u8 shift; // rotations are kept without this many low bits
    u8 data[1];
} BattleAnimStream;

// Two ends of a trail's edge
typedef struct {
    SVECTOR base;
    SVECTOR tip;
} BattleTrailEdge;

#define TRAIL_PRIM_CODE 0x3A // semi-transparent POLY_G4

// Scripts of a unit's AI (BattleRunUnitScript)
typedef enum {
    /* 0x00 */ AI_SCRIPT_START,
    /* 0x01 */ AI_SCRIPT_MAIN,
    /* 0x02 */ AI_SCRIPT_HIT,
    /* 0x03 */ AI_SCRIPT_KO,
    /* 0x04 */ AI_SCRIPT_PHYS_HIT,
    /* 0x05 */ AI_SCRIPT_MAG_HIT,
    /* 0x06 */ AI_SCRIPT_BATTLE_END, // run by BATRES
    /* 0x07 */ AI_SCRIPT_BEFORE_ACTION,
    /* 0x08 */ NUM_AI_SCRIPTS,
} BattleAiScriptType;

// AttackData.flags as loaded into g_CurrentAction->attackFlags
typedef enum {
    ATTACK_DAMAGES_HP = 0x1, // clear = damages MP
    ATTACK_MAGICAL = 0x4,
    ATTACK_NO_DRAIN = 0x10,
    ATTACK_DRAIN_SAME = 0x20, // drains only what it damages, clear = both HP and MP
    ATTACK_USE_AFFINITY = 0x80,
    ATTACK_HITS_LIVING = 0x100,
    ATTACK_NO_REFLECT = 0x200,
    ATTACK_USE_DEFENCE = 0x400,
    ATTACK_NO_DEAD_TARGETS = 0x800, // together with ATTACK_HITS_LIVING
    ATTACK_NO_SURE_CRITICAL = 0x2000,
} BattleAttackFlags;

// g_CurrentAction->actionFlags and hitFlags
typedef enum {
    ACTION_MISS = 0x1,
    ACTION_NO_DAMAGE = 0x2, // nothing to show over the target
    ACTION_STEAL = 0x4,
    ACTION_LONG_REACH = 0x10,
    ACTION_COVERED = 0x20, // another unit took the hit
    ACTION_HP_ABSORB = 0x40,
    ACTION_MP_ABSORB = 0x80,
    ACTION_MULTI_TARGET = 0x200, // queued for several targets
    ACTION_ADDED_CUT = 0x800,
    ACTION_KEEP_CAMERA = 0x1000,
    ACTION_MORPH = 0x2000,
    ACTION_BARRIER = 0x4000,
    ACTION_M_BARRIER = 0x8000,
    ACTION_END_POSE = 0x10000,
    ACTION_MULTI_TARGET_ANIM = 0x20000,
    ACTION_SHOW_MISS = 0x40000,
    ACTION_SKIP_DEAD_TARGETS = 0x80000,
    ACTION_ALL_USED_UP = 0x100000, // no "All" uses left: one random target
    ACTION_FIXED_TARGETS = 0x200000,
    ACTION_MIMED = 0x400000,
    ACTION_STATUS_UNCHANGED = 0x800000,
    ACTION_TARGET_DEPARTED = 0x1000000, // can target units that left the battle
} BattleActionFlags;

typedef enum {
    DAMAGE_HEAL = 0x1,
    DAMAGE_CRITICAL = 0x2,
    DAMAGE_MP = 0x4,
} BattleDamageFlags;

// Damage values that are shown as a word
typedef enum {
    DAMAGE_TEXT_MISS = -1, // also as long as the damage isn't known
    DAMAGE_TEXT_DEATH = -2,
    DAMAGE_TEXT_RECOVERY = -3,
} BattleDamageText;

typedef enum {
    FACING_BACK_ATTACK = 0x1,
    FACING_TURN_TARGET = 0x2,
} BattleFacingFlags;

// BattleQueueTargetEntry.flags and BattleActionTarget.flags
typedef enum {
    TARGET_ENTRY_HIT = 0x1,
    TARGET_ENTRY_REFLECT = 0x2,
    TARGET_ENTRY_KILL = 0x4,
    TARGET_ENTRY_STATUS = 0x8, // the unit's status changed
    TARGET_ENTRY_BARRIER = 0x10,
    TARGET_ENTRY_M_BARRIER = 0x20,
} BattleTargetEntryFlags;

// g_BattlePassFlags
typedef enum {
    PASS_PENDING = 0x1, // g_BattleNextPassTargetMasks has targets
    PASS_REFLECTED = 0x2,
    PASS_QUADRA = 0x4,
    PASS_FIRST = 0x8, // never tested
} BattlePassFlags;

typedef enum {
    ELEMENT_EARTH = 0x8,
    ELEMENT_POISON = 0x10,
    ELEMENT_RESTORATIVE = 0x200,
    ELEMENT_CUT = 0x400,
    ELEMENT_HIT = 0x800,
    ELEMENT_PUNCH = 0x1000,
    ELEMENTS_MELEE = ELEMENT_CUT | ELEMENT_HIT | ELEMENT_PUNCH,
    ELEMENTS_MAGIC = 0x1FF,     // Fire to Holy
    ELEMENTS_PHYSICAL = 0x7E00, // Restorative to Shout
} BattleElementFlags;

// Affinity types: rows of BattleGetAffinityMasks, bit numbers of BattleAffinityFlags
typedef enum {
    AFFINITY_TYPE_NORMAL = 3,
    AFFINITY_TYPE_HALF = 4,
    AFFINITY_TYPE_NULLIFY = 5,
    AFFINITY_TYPE_ABSORB = 6,
    NUM_AFFINITY_TYPES = 8,
} BattleAffinityType;

// SCENE affinity IDs 0..31 denote elements and 32..63 denote statuses.
// The damage formula combines both rows. AI queries stop at the first matching type.
typedef union {
    struct {
        s32 elements[NUM_AFFINITY_TYPES];
        s32 statuses[NUM_AFFINITY_TYPES];
    } byType;
    s32 flat[2 * NUM_AFFINITY_TYPES];
} BattleAffinityMasks;

// g_BattleWork.imprisonedType, the lowest two bits of the status mask
typedef enum {
    IMPRISONED_STOP,
    IMPRISONED_DRAIN, // paralysed and losing HP
    IMPRISONED_RESERVED,
    IMPRISONED_STOP_POSE, // like IMPRISONED_STOP with its own idle pose
} BattleImprisonedType;

// BattleQueueEvent queues, by where they are processed
typedef enum {
    EVENT_QUEUE_VSYNC, // BattleVSyncUpdate
    EVENT_QUEUE_FRAME, // BattleFrameUpdate
    EVENT_QUEUE_MAIN,  // BATTLE_Main
    NUM_EVENT_QUEUES,
} BattleEventQueue;

typedef enum {
    VSYNC_EVENT_RESET_ATB,
    VSYNC_EVENT_RESET_LIMIT,
    VSYNC_EVENT_RESET_TURN,
    VSYNC_EVENT_RECEIVE_ITEM,
    VSYNC_EVENT_CLOSE_MENU,
    VSYNC_EVENT_END_TURN,
    VSYNC_EVENT_CHECK_TURN,
    VSYNC_EVENT_SET_BACKLOG,
    VSYNC_EVENT_ADD_BERSERK,
    VSYNC_EVENT_REMOVE_BERSERK,
    VSYNC_EVENT_MANIPULATE,
    VSYNC_EVENT_STEAL_PARTY_ITEM,
    VSYNC_EVENT_MENU_LIST_FLAGS,
    VSYNC_EVENT_ENEMY_SKILL,
    VSYNC_EVENT_FLUSH_ENEMY_TURNS,
    VSYNC_EVENT_RESUME_PARTY_TURNS,
    VSYNC_EVENT_REMOVE_ITEM,
} BattleVSyncEvent;

typedef enum {
    FRAME_EVENT_NOP,
    FRAME_EVENT_LIMIT_BREAK_TEXT,
    FRAME_EVENT_ITEM_STOLEN,
} BattleFrameEvent;

// 0-15 are the ends of the status timers (BattleStatusTimerIndex)
typedef enum {
    MAIN_EVENT_NOP = NUM_STATUS_TIMERS,
    MAIN_EVENT_RESET_LIMIT,
    MAIN_EVENT_ENEMY_SKILL,
    MAIN_EVENT_REMOVE_PLAYERS,
    MAIN_EVENT_ITEM_STOLEN_TEXT,
    MAIN_EVENT_MENU_LIST_FLAGS,
    MAIN_EVENT_SENSED,
    MAIN_EVENT_ATTACK_EFFECT,
    MAIN_EVENT_MAX_HP_MP,
    MAIN_EVENT_LAST_NOP,
} BattleMainEvent;

// g_BattleDialogAnswer
typedef enum {
    DIALOG_NO = 0x1,
    DIALOG_YES = 0x3,
    DIALOG_CONFIRMED = 0x2, // the bit that tells them apart
} BattleDialogAnswer;

// SysSetEngineErrorCode codes
typedef enum {
    BATTLE_ERROR_NO_ATTACK = 0x20,
    BATTLE_ERROR_LIMIT_DIVISOR = 0x22,
    BATTLE_ERROR_ENEMY_LIMIT = 0x25,
    BATTLE_ERROR_LIMIT_DATA = 0x26,
    BATTLE_ERROR_INVENTORY = 0x27,
    BATTLE_ERROR_QUEUE_FULL = 0x28,
} BattleErrorCode;

// Attacks of the kernel's table with a special role
typedef enum {
    ATTACK_ID_TOAD = 10,
    ATTACK_ID_DEATH_SENTENCE = 54, // the end of the countdown
    ATTACK_ID_FAT_CHOCOBO = 0x60,
    ATTACK_ID_GUNGE_LANCE = 0x61,
    ATTACK_ID_TIFA_LIMITS = 0x62, // 7 of them
    ATTACK_ID_SLOTS = 0x69,       // Cait Sith's 7 results after the random summon
} BattleAttackId;

// BattleModel.animId: the script a unit runs
typedef enum {
    ANIM_STEP_FORWARD = 0x3,
    ANIM_STEP_BACK = 0x4,
    ANIM_COVER = 0x9,
    ANIM_REFLECT = 0xA, // also learning an Enemy Skill
    ANIM_USE_ITEM = 0x20,
    ANIM_USE_ITEM_ON_ENEMY = 0x21,
    // The same for every unit: BattleExecuteUnitAnimScript puts its own scripts in place of 0x2E to 0x3B
    ANIM_HURT = 0x2E,        // the unit's HP or MP change without an attack, such as by poison
    ANIM_ABSORB = ANIM_HURT, // the attacker gets what it drained
    ANIM_KILLED = 0x2F,      // an enemy dies without having been hit (CMD_KO)
    ANIM_HURT_TURN = 0x30,   // hit under Stop: only turns to the enemy
    // BUG: slides along z the same way in every battle type, so in a back attack the unit goes the wrong way
    ANIM_TO_BACK_ROW = 0x31,  // slides away from the enemy by BACK_ROW_DISTANCE
    ANIM_TO_FRONT_ROW = 0x32, // and towards it
    ANIM_NO_REACTION = 0x33,  // has no script: the unit's animation goes on
    ANIM_SELF_EFFECT = 0x34,  // an attack's effect on the unit itself
    ANIM_EFFECT_WAIT = 0x35,  // a burst of light and 25 frames of waiting: a Limit that failed
    ANIM_CAST_SUMMON = 0x36,  // the pose of a spell and its pillar of light, but no effect follows: it failed
    ANIM_CAST_ENEMY_SKILL = 0x37,
    ANIM_CAST_MAGIC = 0x38,
    ANIM_APPEAR = 0x39, // a revived enemy fades in
    ANIM_NONE = 0x3A,
    ANIM_IDLE = 0x3B,
    ANIM_LIMITS = 0x3C, // one per Limit
    ANIM_END_SEQUENCE = 0x47,
} BattleActionAnim;

// AccessoryRecord.specialEffect
typedef enum {
    ACCESSORY_EFFECT_HASTE,
    ACCESSORY_EFFECT_BERSERK,
    ACCESSORY_EFFECT_CURSE,
    ACCESSORY_EFFECT_REFLECT,
    ACCESSORY_EFFECT_SNEAK_GLOVE,
    ACCESSORY_EFFECT_HYPNO_CROWN,
    ACCESSORY_EFFECT_BARRIER,
} BattleAccessoryEffect;

// BattleModel.animId of the party's commands, see g_BattleCmdDefaults. The number after each of them, from
// ANIM_STEAL on also after ANIM_ATTACK, is the animation for several targets (g_BattleMultiTargetAnims).
typedef enum {
    ANIM_HURT_FROG = 0x5,
    ANIM_ATTACK = 0x14,
    ANIM_SLASH_ALL = 0x15, // or an attack on several targets
    ANIM_2X_CUT = 0x16,    // two cuts
    ANIM_2X_CUT_2 = 0x17,
    ANIM_4X_CUT = 0x18, // four cuts
    ANIM_4X_CUT_2 = 0x19,
    ANIM_4X_CUT_3 = 0x1A,
    ANIM_4X_CUT_4 = 0x1B,
    ANIM_FLASH = 0x1C,
    ANIM_MAGIC = 0x1D,
    ANIM_ENEMY_SKILL = 0x1E,
    ANIM_SUMMON = 0x1F,
    ANIM_STEAL = 0x22,
    ANIM_MUG = 0x24,
    ANIM_SENSE = 0x26,
    ANIM_MORPH = 0x28,
    ANIM_DEATHBLOW = 0x2A,
    ANIM_MANIPULATE = 0x2C,
} BattleCommandAnim;

// BattleActor.deathType: how a killed unit leaves the screen. The model file of an enemy has it in the bits
// DEATH_TYPE_MASK; BattleStartDeath picks the tick function.
typedef enum {
    DEATH_FADE = 0,
    DEATH_BREAK_APART = 1,
    DEATH_MELT = 2,
    DEATH_TWIST = 3,
    DEATH_MORPH = 7, // turned into an item
    DEATH_RISE = 8,  // killed by Flash
    DEATH_BREAK_APART_2 = 10,
    DEATH_BOSS = 17, // from here on Morph and Flash leave the type alone; Morph still gives the item
    DEATH_BOSS_2 = 18,
} BattleDeathType;

#define BATTLE_UNIT_NONE NUM_BATTLE_ACTOR       // the event or message isn't about a unit
#define FORMATION_SCRIPT_SLOT EFFECT_MODEL_SLOT // unit slot of the formation's AI script
#define LUCKY_7777 7777                         // HP of All Lucky 7s
#define BATTLE_STRING(slot) ((slot) + 0x100)    // string ID of a g_BattleStringBuffer slot
#define SEQUENCE_ACTION_CRITICAL 0x80           // sequenceActions: surely a critical hit
#define NUM_CHARACTER_LIMITS 12                 // SysGetLimitCmdId slots
#define MAX_DEFENCE 512
#define STATUS_BIT_PETRIFY 14
#define STATUS_BIT_D_SENTENCE 21
#define COIN_MAX 600000 // gil of one Coin command

#define ITEM_RATE_DROP 0 // top bits of SceneEnemy.dropItemRates
#define ITEM_RATE_STEAL 0x80

// BATINI, BATRES and CO.BIN are read to the first and unpacked to the second. Files that are unpacked while
// they are read, and the effects, only need the second.
#define BATTLE_LOAD_ADDR PSX_RAM(0x801C0000)
#define BATTLE_UNPACK_ADDR PSX_RAM(0x801B0000)

// Menus refreshed on demand by BattleRefreshMenu
typedef enum {
    /* 0x00 */ MENU_LIST_COMMAND,
    /* 0x01 */ MENU_LIST_MAGIC,
    /* 0x02 */ MENU_LIST_SUMMON,
    /* 0x03 */ MENU_LIST_ENEMY_SKILL,
} BattleMenuList;

// BattleTurnWork.menuListFlags: lower nibble is used as "refresh"
// flags, while the upper nibble is used as "disabled" flags
typedef enum {
    /* 0x01 */ MENU_LIST_DIRTY_COMMAND = 1 << MENU_LIST_COMMAND,
    /* 0x02 */ MENU_LIST_DIRTY_MAGIC = 1 << MENU_LIST_MAGIC,
    /* 0x04 */ MENU_LIST_DIRTY_SUMMON = 1 << MENU_LIST_SUMMON,
    /* 0x08 */ MENU_LIST_DIRTY_ENEMY_SKILL = 1 << MENU_LIST_ENEMY_SKILL,
    /* 0x0F */ MENU_LIST_DIRTY_ALL = 0xF,
    /* 0x10 */ MENU_LIST_DISABLED_COMMAND = 0x10 << MENU_LIST_COMMAND, // unused
    /* 0x20 */ MENU_LIST_DISABLED_MAGIC = 0x10 << MENU_LIST_MAGIC,
    /* 0x40 */ MENU_LIST_DISABLED_SUMMON = 0x10 << MENU_LIST_SUMMON,
    /* 0x80 */ MENU_LIST_DISABLED_ENEMY_SKILL = 0x10 << MENU_LIST_ENEMY_SKILL,
} BattleMenuListFlags;

// AttackData.damageCalcID and g_CurrentAction->formulaIds: the script of the hit roll (g_BattleHitFormulaOffs)
// and the damage formula
#define FORMULA_IDS(hit, damage) ((hit) << 4 | (damage))

// Places in g_BattleDmgFormulaJmpTbl. g_BattleFormulaModifierFlagsTable gives access to 16 more.
typedef enum {
    /* 0x00 */ DMG_FORMULA_NONE,
    /* 0x01 */ DMG_FORMULA_PHYSICAL,
    /* 0x02 */ DMG_FORMULA_MAGICAL,
    /* 0x03 */ DMG_FORMULA_CURRENT_PERCENT, // of the target's HP or MP
    /* 0x04 */ DMG_FORMULA_MAX_PERCENT,
    /* 0x05 */ DMG_FORMULA_CURE,
    /* 0x06 */ DMG_FORMULA_FIXED,
    /* 0x07 */ DMG_FORMULA_ITEM,
    /* 0x08 */ DMG_FORMULA_FULL_CURE,
    /* 0x09 */ DMG_FORMULA_THROW,
    /* 0x0A */ DMG_FORMULA_COIN,
    /* 0x10 */ DMG_FORMULA_SPECIAL = 0x10,
} BattleDmgFormulaId;

extern u8 g_BattleFormulaModifierFlagsTable[16];

typedef void (*BattleFormula)(void);

// hit formulas, indexed by g_BattleHitFormulaOpcodeStream opcodes
extern const BattleFormula g_BattleHitFormulaJmpTbl[];

// damage formulas, indexed by g_CurrentAction->dmgFormulaId
extern BattleFormula g_BattleDmgFormulaJmpTbl[];

extern VECTOR g_BattleWorldScale;
extern SVECTOR g_BattleStatusDigitCorners[2][4];
extern s16 g_BattleBreakApartSteps[]; // height steps of the bones by frames left, all upwards
extern s16 g_BattlePopupDigits[4];
extern u16 g_UltimaWeaponBrightness; // HP ratio of its owner
extern u16 g_UltimaWeaponLastBrightness;
extern s32 g_UltimaWeaponColorOffsets[];
// Places of the party by battle setup type, for one or three members and for two
extern ShortVectorXYZ g_BattlePartyPositions[NUM_SETUP][NUM_PARTY];
extern ShortVectorXYZ g_BattlePairPositions[NUM_SETUP][2];
extern s16 g_BattlePartyRotations[NUM_SETUP][NUM_PARTY];
extern s16 g_BattlePairRotations[NUM_SETUP][2];
typedef struct {
    u8 mode; // blends the model with the colour: 0 = no, 1 = half, 2 = three quarters
    u8 r;
    u8 g;
    u8 b;
} BattleStatusTint;

// g_BattleStatusTints; the entries 2 and 4 are not used
typedef enum {
    TINT_NONE = 0,
    TINT_POISON = 1,
    TINT_BERSERK = 3,
    TINT_PETRIFY = 5,
    TINT_PEERLESS = 6,
    TINT_MANIPULATE = 7,
    TINT_DARKNESS = 8,
    TINT_REGEN = 9,
    TINT_SLOW_NUMB = 10,
} BattleTint;

extern BattleStatusTint g_BattleStatusTints[];
extern u8 g_BattleBandFadeOut[2];
extern u8 g_BattleBandSolid[2];
extern u8 g_BattleBandFadeIn[2];
extern s16 g_BattleEffectModelCamera[12];
extern s32 g_BattleFrogModel[];
extern s32 g_BattleTransformFiles[];
extern s16 g_BattleGunMuzzleDepths[16];
// scripts of the animations every unit can play
extern u8 g_BattleHurtScript[];
extern u8 g_BattleKilledScript[];
extern u8 g_BattleHurtTurnScript[];
extern u8 g_BattleNoAnimScript[];
extern u8 g_BattleIdleScript[];
extern u8 g_BattleAppearScript[];
extern u8 g_BattleSelfEffectScript[];
extern u8 g_BattleToBackRowScript[];
extern u8 g_BattleToFrontRowScript[];
extern u8 g_BattleCastPillarScript[];
extern u8 g_BattleSkillPillarScript[];
extern u8 g_BattleSummonPillarScript[];
extern u8 g_BattleEffectWaitScript[];
extern s32 g_BattleMimedActionsLeft; // dispatches that skip turn counting, starting with Mime itself
extern u8 g_BattleEscapeSoundPlayed;
extern short g_BattleHopHeights[9][8]; // height change of each frame of a hop
extern Yamada g_BattleMagicFiles[];    // MAGIC/*.BIN
extern s16 g_BattleItemFileIds[70];
extern s16 g_BattleMagicFileIds[54];
extern s16 g_BattleEnemySkillFileIds[24];
extern s16 g_BattleSummonFileIds[18];
extern s16 g_BattleEnemyAttackFileIds[];
extern s16 g_BattleLimitFileIds[80];
extern s16 g_BattleThrowFileIds[128];
extern MagicEntry g_BattleItemEntries[70];
extern MagicEntry g_BattleMagicEntries[54];
extern MagicEntry g_BattleEnemySkillEntries[24];
extern MagicEntry g_BattleEnemyAttackEntries[];
extern MagicEntry g_BattleLimitEntries[80];
extern MagicEntry g_BattleThrowEntries[127];
extern BattleImageQueueEntry* g_BattleImageQueueEnd;
extern s32 g_BattleClutRectIndex;
extern s32 g_BattleTextureRectIndex;
// Frame buffer palettes of the battle effects, one per line
#define EFFECT_CLUT(n) getClut(112, 480 + (n))
extern BattleSpriteDesc g_BattleSparkleSprite;
extern MATRIX g_BattleSparkleMatrix;
extern BattleSpriteDesc g_BattleDustSprite;
extern MATRIX g_BattleBillboardMatrix;
extern s8* g_BattleKeyframeSubScripts[17];
extern SpriteAnim* g_BattleParticleAnims[8];
extern s8* g_BattleKeyframeScripts[72];
extern MATRIX g_BattleParticleMatrix;
extern s32 g_BattleEventWriteIndex;
extern s32 g_BattleEventReadIndex;
extern BattleScreenRampSlot* g_BattleScreenRamp;
extern BattleStageRampSlot* g_BattleStageRamp;
extern s32 g_BattleTrailHistoryIndex;
extern s32 g_BattleBarrierModel[];
extern s32 g_BattleMBarrierModel[];
extern s32 g_BattleReflectModel[];
extern ModelRenderDesc g_BattleBarrierDesc;
extern s32 g_BattleBurstModel[];
extern s32 g_BattlePillarModel[];
extern ModelRenderDesc g_BattlePillarDesc;
extern ModelRenderDesc g_BattleShellCasingModel;
extern SVECTOR g_BattleGroundGlowVertex0;
extern SVECTOR g_BattleGroundGlowVertex1;
extern SVECTOR g_BattleGroundGlowVertex2;
extern SVECTOR g_BattleGroundGlowVertex3;
extern MATRIX g_BattleGroundGlowMatrix;
extern SVECTOR g_BattleGroundGlowRot;
extern MATRIX g_BattleMuzzleFlashMatrix;
extern ModelRenderDesc g_BattleMuzzleFlashModel;
extern MATRIX g_BattlePillarGrowMatrix;
extern SpriteRenderDesc g_BattleSparkSprite;
extern s16 g_BattleSparkPalettes[];
extern MATRIX* g_BattlePillarGrowViewMatrix;
extern MATRIX g_BattleBurstMatrix;
extern MATRIX* g_BattleBurstViewMatrix;
extern MATRIX g_BattlePillarShrinkMatrix;
extern MATRIX* g_BattlePillarShrinkViewMatrix;

extern s32 g_BattleCmdOpcodeOffs[];
extern s32 g_BattleStringBufferPos; // next free byte of g_BattleStringBuffer
extern s32 g_BattleStringSlot;      // next g_BattleStringOffsets slot
extern u8 g_BattleVictoryHandled;
extern s32 g_BattleActionQueueIndex;
extern s32 g_BattleActionQueueTargIndex;
extern s32 g_BattleImpactIndex;
extern s32 g_BattleSavedActionQueueIndex;
extern s32 g_BattleSavedActionQueueTargIndex;

// 16-entry ring of actions queued from the VSync interrupt (ATB fills, the battle menu) by
// BattleQueuePendingAction; BattleFrameUpdate drains it into g_BattleWork.actionQueue once per frame.
// The writer only advances WriteIdx and the reader only advances ReadIdx, so no locking is needed.
// The ring leaves one entry free to distinguish a full queue from an empty one.
#define PENDING_ACTION_CAPACITY 16
extern BattleActionEntry g_BattlePendingActions[PENDING_ACTION_CAPACITY];
extern s32 g_BattlePendingActionReadIdx;
extern s32 g_BattlePendingActionWriteIdx;
extern s32 g_BattleBacklogState; // bit 0: an action of PRIORITY_COMMAND is running, bit 1: more turns are waiting
extern s32 g_BattleBacklogTime;  // time spent in state 3; the timers stop after 0x4000
extern s32 g_BattleFrameCount;   // frames since the battle started
extern volatile s32 g_BattleDialogAnswer; // 0 until the player answers
extern ActiveCharCommandMenu g_BattleOriginalAttackCmd[NUM_PARTY];
extern ActiveCharCommandMenu g_BattleFallbackAttackCmd[NUM_PARTY];
// Reservations are searched by owner and item. Returns use a separate ring.
#define NUM_ITEM_RESERVATIONS 16
#define ITEM_RETURN_QUEUE_SIZE 16
#define ITEM_RESERVATION_EMPTY (-1) // signed, unlike the inventory's u16 ITEM_NONE
extern s32 g_BattleIncomingItemReadIdx;
extern s32 g_BattleIncomingItemWriteIdx;
extern s16 g_BattleIncomingItemQueue[ITEM_RETURN_QUEUE_SIZE];

// Items out of the list: used by queued actions, or received (BATTLE_UNIT_NONE) and not yet added. itemId -1 marks a
// free entry, see BattleReleaseUnitReservedItems
typedef struct {
    /* 0x00 */ s16 unitSlot;
    /* 0x02 */ s16 itemId;
} BattleReservedItem; // size:0x4

extern BattleReservedItem g_BattleReservedItems[NUM_ITEM_RESERVATIONS];

extern s8 g_BattleStringBuffer[];
extern u16 g_BattleStringOffsets[];

typedef struct {
    u8 unitSlot; // 0xFF marks a free entry
    u8 callbackId;
    u16 param;
} BattleCallbackEvent;
extern BattleCallbackEvent g_BattleCallbackEvent[][BATTLE_EVENT_QUEUE_SIZE];

extern u8 g_BattleHitFormulaOpcodeStream[];
extern s32 g_BattleEventQueueReadIdx[];
extern s32 g_BattleEventQueueWriteIdx[];
extern s32 g_BattleHitFormulaOffs[];
extern s32 g_BattlePassFlags;
extern BattleTargetMask g_BattlePassTargetMasks[NUM_BATTLE_ACTOR];
extern BattleTargetMask g_BattleNextPassTargetMasks[NUM_BATTLE_ACTOR];
extern s8 g_BattleReflectTargets[];
extern BattleTargetMask g_BattleReflectedMask;
extern s32 g_BattleScriptActionPriority;
extern s32 g_BattleScriptArg;
extern AkaoCmd g_BattleMenuSoundCmd;
extern DR_MODE* g_BattlePrimEnd0;
extern DR_MODE* g_BattlePrimEnd1;
extern RECT g_BattleModelClutRect;
extern RECT g_BattleClutRects[];
extern RECT g_BattleTextureRects[];
extern BattleImageQueueEntry g_BattleImageQueue[];
extern s32 g_BattleEventTypes[16];
extern BattleEvent g_BattleEventArgs[16];
extern BattleTrailEdge g_BattleTrailHistory[2];
extern EffectModel* g_BattleEffectModel;
extern u8 g_BattleActorsReady;
#define ATB_FULL 0xFFFF // atbGauge

#define NUM_PLAYER_ANIM_SCRIPTS 74
#define NUM_ENEMY_ANIM_SCRIPTS 32

// Settings in the model file of a party member or enemy. The scripts are offsets
// from its start, turned into pointers once the file is loaded.
typedef struct {
    s16 modelId;
    u8 deathType;
    u8 pad0;
    u16 collisionRadius;
    u16 shadowScaleX;
    u16 shadowScaleZ;
    u16 shadowOffsetZ;
    u16 height;
    u16 approachRange;
    u16 iconHeight;
    u8 boneIndices[16];
    u16 pad1;
    u32 textureScripts[8]; // HostPtr
    u16 cameraScale[4];
    u16 cameraViews[2][6];
    u16 cameraHeight;
    u16 pad2;
    u32 animScripts[NUM_PLAYER_ANIM_SCRIPTS]; // HostPtr; only NUM_ENEMY_ANIM_SCRIPTS in enemy files
} BattleModelSettings;

typedef struct {
    s32 numOffsets;
    s32 skeletonOffset;
    u32 settings;                  // an offset until the file is loaded, then for MODEL_SETTINGS
    s32 animations[1];             // offsets, then those of the texture and the weapons, see MODEL_FILE_TEXTURE
} BattleModelFile;
#define MODEL_SETTINGS(file) ((BattleModelSettings*)HostPtr((file)->settings))

typedef struct {
    s16 modelIndex;
    ShortVectorXYZ position;
    s32 flags; // UnitStateFlags, copied from the formation entry
} BattleEnemyModelMapping;
extern BattleEnemyModelMapping g_BattleEnemyMappings[];

typedef struct {
    u8 count;
    s32 modelIds[NUM_ENEMY_TYPES];
    u8 enemyCount;
    BattleEnemyModelMapping enemies[NUM_ENEMY];
} BattleEnemyModelFiles;

typedef struct {
    s16 file;
    s16 actor;
} BattlePlayerModelFile;

extern BattleEnemyModelFiles g_BattleEnemyModelFiles;
// Moves the camera, or its target, to a point. Steps are in 1/16 of a unit.
typedef struct {
    s16 id;
    s16 state;
    s16 framesLeft;
    s16 toX;
    s16 toY;
    s16 toZ;
    s16 fromX;
    s16 fromY;
    s16 fromZ;
    s16 variant;
    s16 stepX;
    s16 stepY;
    s16 stepZ;
    s16 duration;
    s16 pad0;
    s16 elapsed;
    u8 pad1[8];
} BattleCameraMoveSlot;

// Keeps the camera, or its target, at an offset from a bone.
typedef struct {
    s16 id;
    s16 state;
    s16 framesLeft;
    s16 z;
    s16 actor;
    s16 bone;
    s16 variant;
    s16 x;
    s32 y;
    s16 pad0;
    s16 pad1;
    u8 focused; // the actor is the unit in focus (CAM_POS_FOLLOW_FOCUS)
    u8 pad2[0xF];
} BattleCameraFollowSlot;

typedef struct {
    s16 id;
    s16 state;
    s16 framesLeft;
    s16 heightStep;
    s16 angleStep;
    s16 radius; // in units of 8, radiusStep too
    s16 angle;
    s16 radiusStep;
    s16 pad0[4];
    u8 variant;
    u8 pad1[0xF];
} BattleCameraOrbitSlot;

typedef union {
    BattleSlotHeader base;
    BattleCameraMoveSlot move;
    BattleCameraFollowSlot follow;
    BattleCameraOrbitSlot orbit;
} BattleCameraSlot;

extern BattleCameraSlot g_BattleCameraSlots[];
extern s16 g_BattleCameraCursor;
extern s16 g_BattleCameraScriptId;
enum BattleEffectModelState {
    EFFECT_MODEL_STARTING = 0,
    EFFECT_MODEL_RUNNING = 1,
    EFFECT_MODEL_ENDING = 0xFF,
};
extern u8 g_BattleEffectModelState;
extern u8 g_BattleModelFadeFrames;
extern u8 g_BattleCameraVariant;
// Entries of g_BattleModelFiles: the party members, then
#define ENEMY_MODEL_FILE 3 // three enemy types
#define FROG_MODEL_FILE 6
extern BattleModelFile* g_BattleModelFiles[7];
extern s8 g_BattleImpactNoDamage;
// Untinted palettes of a model
typedef struct {
    u16 colors[3][16];
} BattleUnitClut;

extern BattleUnitClut g_BattleUnitCluts[];
extern s32 g_BattleSavedEffectAnims[NUM_PARTY][NUM_EFFECT_ANIMS];
extern u8 g_BattleBackgroundB;
typedef struct {
    /* 0x00 */ s16 targetSlot;
    /* 0x02 */ s16 damage;
    /* 0x04 */ s16 damageFlags;
    /* 0x06 */ u16 currentHp;
    /* 0x08 */ u16 currentMp;
    /* 0x0A */ s16 impactSfxId;
    /* 0x0C */ s16 impactEffectId;
} BattleImpactData; // size:0xE

extern BattleImpactData g_BattleImpacts[128];
extern u8 g_BattleTargetActor;
extern u8 g_BattleGraphReset;
extern u8 g_BattleDefeatHandled;
extern u8 g_BattleEscapeHandled;
// g_BattleWaitFlags: what the battle has to wait for
#define BATTLE_WAIT_SCRIPT 1 // a script of a unit or of the camera has set toggle 0 of g_BattleEffectToggles
#define BATTLE_WAIT_MESSAGE 2

extern u16 g_BattleWaitFlags;

extern s16 g_BattleMBarrierTargetMask;
extern u8 g_BattleBackgroundG;
extern u8 g_BattleBackgroundR;
extern u8 g_BattleSetupType;
extern MATRIX g_BattleCameraMatrix;
extern void (*g_BattleCameraCallbacks[16])(void);
extern s32 g_BattleFrameScanlines;
extern s16 g_BattleCameraCount;
extern u8 g_BattleLastHitActor;
extern BattlePlayerModelFile g_BattlePlayerModelFiles[NUM_PARTY];

// A unit hit by an action of g_BattleActionQueue; BattleEndQueueTargets ends each action's list.
// sourceSlot is the unit the hit comes from: the actor, the reflector of a reflected action, the
// unit covered by targetSlot, or targetSlot itself.
typedef struct {
    /* 0x00 */ s8 targetSlot; // -1 ends the list
    /* 0x01 */ s8 sourceSlot;
    /* 0x02 */ s8 hurtAnimId;
    /* 0x03 */ s8 impactIndex; // in g_BattleImpacts, -1 = none
    /* 0x04 */ u16 flags;      // BattleTargetEntryFlags
    /* 0x06 */ u16 pad;
    /* 0x08 */ u32 targetStatus;
} BattleQueueTargetEntry; // size:0xC

extern BattleQueueTargetEntry g_BattleQueueTargets[0x80];
extern u8 g_BattleRandomAnimStart;
extern s16 g_BattleEffectModelStartRotY;
extern u8 g_BattleCameraReturning;
extern s32 g_BattleStartFlag;
extern u8 g_BattleMultiTarget;
extern u8 g_BattlePlayerModelData[];
extern u8 g_BattleEnemyModelData[];

typedef struct {
    s16 parent;
    u16 z;
    s32 modelOffset;
} BattleModelBoneEntry;

#define BONE_ENTRIES(skeleton) ((BattleModelBoneEntry*)(skeleton))

extern u16 g_BattlePresentMaskCopy;
extern u16 g_BattleLimitReadyMaskCopy;
extern u8 g_BattleRenderCounter;
extern s8 g_BattleLoadVsyncMode;
// Where the units are on the screen. The positions are worked out while the
// scene is drawn and copied to prevX/prevY once the frame is shown; those are
// what the sound panning, the hit icons, the target cursor and the search for a target use.
typedef struct {
    s16 prevX;
    s16 prevY;
    u16 x;
    s16 y;
} ModelScreenPos;

extern ModelScreenPos g_BattleModelScreenPos[NUM_BATTLE_ACTOR];

extern s32 g_BattleVsyncCount;
extern u16 g_BattleTintedCluts[][3][16];
extern u8 g_BattleCdromBusy;
extern u8 g_BattleActingSlot;
extern s16 g_BattleMovementCursor;
extern u8 g_BattleGameOverMusicStarted;
extern u8 g_BattleCameraHeld;
extern u8 g_BattleActionQueuePos;
extern u8 g_BattleEffectModelNotSummon;

extern BattleMovementSlot g_BattleMovementSlots[10];
extern BattleDetachedSlot g_BattleDetachedSlots[60];
extern BattleEffectSlot g_BattleEffectSlots[100];
extern u8 g_BattleStartTimer;
extern s16 g_BattleBarrierTargetMask;
extern u8 g_BattleIdleAnimIds[NUM_BATTLE_ACTOR];

extern BattleActionQueueEntry g_BattleActionQueue[0x40];
extern u8 g_BattleIndexedImpactCount;
extern s16 g_BattleStageTimers[];
extern void (*g_BattleMovementCallbacks[10])(void);
extern s16 g_BattleMovementCount;
extern void (*g_BattleDetachedCallbacks[60])(void);
typedef enum {
    /* 0x00 */ BATTLE_PHASE_LOAD_ENEMIES,
    /* 0x01 */ BATTLE_PHASE_WAIT_ENEMIES,
    /* 0x02 */ BATTLE_PHASE_WAIT_PLAYERS,
    /* 0x03 */ BATTLE_PHASE_INTRO,
    /* 0x04 */ BATTLE_PHASE_RUNNING,
    /* 0x05 */ BATTLE_PHASE_ENDED,
    /* 0x06 */ BATTLE_PHASE_INIT_ENEMIES,
    // a battle that directly follows another one
    /* 0x07 */ BATTLE_PHASE_NEXT_LOAD_ENEMIES,
    /* 0x08 */ BATTLE_PHASE_NEXT_WAIT_ENEMIES,
    /* 0x09 */ BATTLE_PHASE_NEXT_INIT_ENEMIES,
    /* 0x0A */ BATTLE_PHASE_NEXT_INTRO,
} BattlePhase;
extern u8 g_BattlePhase;
u8 g_BattleEnemyMarkerHidden;     // retail only
u8 g_BattleEnemyMarkerHiddenOnce; // retail only
extern u8 g_BattlePartyCount;
extern ShortVectorXYZ g_BattleEffectModelStartPos;
extern ShortVectorXYZ g_BattleHomePositions[];
// What the current action did to one target, from its BattleQueueTargetEntry
typedef struct {
    u8 slot;
    u8 pad;
    u16 flags;  // BattleTargetEntryFlags
    u32 status; // after the action
} BattleActionTarget;

extern BattleActionTarget g_BattleActionTargets[];
extern s8 g_BattleMoveDelay;
extern s32 g_BattleSavedWeaponAnims[NUM_PARTY][NUM_EFFECT_ANIMS];
extern u16 g_BattleScreenFadeB;
extern u16 g_BattleScreenFadeG;
extern u8 g_BattleLoadStep; // enemy model files loaded so far; 3 once the party's are loaded
extern u8 g_BattleEffectToggles[];
extern u16 g_BattleScreenFadeR;

// Additional effects of the attacks: g_CurrentAction->effectId, -1 = none
typedef enum {
    /* 0x00 */ ACTION_EFFECT_RANDOM_HITS,       // hits [modifier] times at random targets (Comet2, Stardust)
    /* 0x01 */ ACTION_EFFECT_GUNGE_LANCE,       // Gunge Lance follows if no hit lands (Odin)
    /* 0x02 */ ACTION_EFFECT_FAT_CHOCOBO,       // [modifier]/256 chance to become Fat Chocobo (Choco/Mog)
    /* 0x03 */ ACTION_EFFECT_VINCENT_TRANSFORM, // Vincent's Limits
    /* 0x04 */ ACTION_EFFECT_BACK_ATTACK,       // back attack on targets facing [modifier] (Sewer Tsunami)
    /* 0x05 */ ACTION_EFFECT_ESCAPE,            // the party flees (Escape, Smoke Bomb)
    /* 0x06 */ ACTION_EFFECT_STEAL_GIL,         // up to level * 20 gil (Hold-up)
    /* 0x07 */ ACTION_EFFECT_STEAL_ITEM,        // one random item per enemy (Mug, Gimme)
    /* 0x08 */ ACTION_EFFECT_TOY_BOX,           // one of 7 random toys
    /* 0x09 */ ACTION_EFFECT_SAME_LEVEL,        // damage x8 if both levels match (Goblin Punch)
    /* 0x0A */ ACTION_EFFECT_STATUS_COUNT, // damage x (1 + bad statuses of the actor, two count double) (Master Fist)
    /* 0x0B */ ACTION_EFFECT_NEAR_DEATH,   // damage x2 near death, x4 under Death Sentence (Powersoul)
    /* 0x0C */ ACTION_EFFECT_KO_ALLIES,    // damage x (1 + KO'd party members) (Princess Guard)
    /* 0x0D */ ACTION_EFFECT_TARGET_LEVEL, // power = average level of the targeted enemies (Conformer)
    /* 0x0E */ ACTION_EFFECT_REVIVE_PARTY, // revives the party at full HP (Phoenix)
    /* 0x0F */ ACTION_EFFECT_SLOTS,        // Cait Sith's Slots
    /* 0x10 */ ACTION_EFFECT_CAIT_SITH_TRANSFORM, // merges the party into Cait Sith, fails with one member
    /* 0x11 */ ACTION_EFFECT_REMOVE_PLAYER,       // takes a party member out as if KO'd (Eat, Whirlsand)
    /* 0x12 */ ACTION_EFFECT_BLOW_AWAY,           // takes a party member out as escaped (Blown Away)
    /* 0x13 */ ACTION_EFFECT_TIFA_REELS,          // one attack per reel (Tifa's Limits)
    /* 0x14 */ ACTION_EFFECT_FILL_LIMITS,         // fills the other members' Limit bars (Fury Brand)
    /* 0x15 */ ACTION_EFFECT_TARGET_STATS,        // target's attack and defence +[modifier - 100]% (Hero Drink)
    /* 0x16 */ ACTION_EFFECT_ACTOR_EVADE,         // actor's evade +[modifier - 100]% (Lunatic High)
    /* 0x17 */ ACTION_EFFECT_ACTOR_ATTACK,        // actor's attack +[modifier - 100]% (Howling Moon)
    /* 0x18 */ ACTION_EFFECT_FOLLOW_UP_SAME,      // attack [modifier] follows on the same targets (Finishing Touch)
    /* 0x19 */ ACTION_EFFECT_SWITCH_ROW,          // switches a party member's row (Electromag)
    /* 0x1A */ ACTION_EFFECT_FOLLOW_UP_OTHERS,    // attack [modifier] follows on the other enemies (Blade Beam)
    /* 0x1B */ ACTION_EFFECT_ENEMY_ESCAPE,        // an enemy leaves as escaped
    /* 0x1C */ ACTION_EFFECT_TARGET_DEFENCE,   // target's defence and magic defence +[modifier - 100]% (Dragon Force)
    /* 0x1D */ ACTION_EFFECT_BRING_BACK,       // can target units that left, bringing them back (Free Character)
    /* 0x1E */ ACTION_EFFECT_POWER_FROM_HP,    // HP Shout
    /* 0x1F */ ACTION_EFFECT_POWER_FROM_MP,    // Limited Moon
    /* 0x20 */ ACTION_EFFECT_POWER_FROM_AP,    // the weapon's materia (Missing Score)
    /* 0x21 */ ACTION_EFFECT_POWER_FROM_KILLS, // Death Penalty
    /* 0x22 */ ACTION_EFFECT_POWER_FROM_LIMIT, // the Limit bar and level (Premium Heart)
    /* 0x23 */ ACTION_EFFECT_REMOVE_ENEMY,     // no gil or items from the enemy (Remove)
} BattleActionEffect;

// When BattleApplyActionEffect runs during an action
typedef enum {
    /* 0x00 */ EFFECT_PHASE_BEFORE_FORMULA, // T0: before the damage formula (only when power != 0)
    /* 0x01 */ EFFECT_PHASE_AFTER_FORMULA,  // T1: after the damage formula (only when power != 0)
    /* 0x02 */ EFFECT_PHASE_SETUP,          // T2: when the effect is assigned (BattleSetActionEffect)
    /* 0x03 */ EFFECT_PHASE_AFTER_DAMAGE,   // T3: per target, after the damage step
    /* 0x04 */ EFFECT_PHASE_LANDED_HIT,     // T4: per target, when the hit lands
    /* 0x05 */ EFFECT_PHASE_ACTION_END,     // T5: after each attacking unit's hits, every pass
} BattleEffectPhase;

// battle_turn.c
void BattleInitScriptContext(); // the callers leave out the third argument
s32 AkaoDispatchCommand(AkaoCmd* cmd);

// BattleOpcodeCycle reads little-endian instructions at pc. The operand stack grows down from its end.
// Each decoded operand has a row indexed by unit slot. Binary operators pop the right operand into
// row 1 and the left into row 0. BattleOpcodeStoreVal pushes the result from row 0.
typedef struct {
    /* 0x000 */ s32 unitSlot;
    /* 0x004 */ s32 pc;
    /* 0x008 */ s32 sp;
    /* 0x00C */ s32 opcode;
    /* 0x010 */ s32 opcodeParam;
    /* 0x014 */ s32 opcodeGroup;
    /* 0x018 */ s32 operandKind[2];  // ScriptVmOperandKind
    /* 0x020 */ s32 operandWidth[2]; // ScriptVmValueWidth
    /* 0x028 */ u16 operandMask[2];  // valid unit slots in each row, ignored for addresses
    /* 0x02C */ u32 operandValues[2][NUM_BATTLE_ACTOR];
    /* 0x07C */ u8 stack[512]; // sp starts at 512, then points at the top operand's header
} BattleScriptVm;              // size:0x27C

// Both start at scratchpad address 0x1F800000. A script running opcode 96
// also exposes operandValues[1][6] as attackFlags at byte 0x6C. Loading a
// scalar element mask copies it into all ten slots of that row.
typedef union {
    BattleCurrentAction action;
    BattleScriptVm script;
} BattleScratch;

// Resolving a counter's actionId gives a command and its relative attack index.
typedef struct {
    /* 0x00 */ s32 cmdIndex;
    /* 0x04 */ s32 attackIndex;
} BattleAutoAction; // size:0x8

// Two saved actions can be pending for a single Mime of a W-command.
#define MIME_CONTEXT_EMPTY 0xFFFF
#define MIME_EFFECTS_MASK 0xFF
#define MIME_QUADRA_SHIFT 8

extern u8* g_BattleScript;
extern BattleScriptVm* g_BattleScriptVm;

extern u8 g_BattleItemListDirty;

// The scripts are for HostPtr.
void BattleExecuteUnitAnimScript(s16 actor, u32* scripts, s32* anims, void* data);
extern u8 g_BattlePlayerWeaponData[NUM_PARTY][0x100C];
void SysMemCopy(void* dst, const void* src, u32 size);

typedef struct {
    s16 stringId;
    s16 playSound;
    u8 delay;
    u8 duration;
} BattleBannerMessage;

#define NUM_RAIN_DROPS 256

typedef struct {
    BattleModelSub bones[NUM_RAIN_DROPS];
    u8 pad[0x400];
    u8 state[NUM_RAIN_DROPS][2]; // frame of the splash (0 while falling) and the column of its texture
} StageParticles;

typedef union {
    EffectModelHeader header;
    struct {
        s32 numOffsets;
        s32 layoutOffset;
        s32 modelOffset;
    } modelHeader;
    u8 bytes[0x8D04];
    struct {
        u8 modelData[0x5104];
        StageParticles particles;
    } stage;
} BattleStageFile;

// The first model of a stage file is replaced by this
typedef struct {
    u8 type;      // BattleStageType
    u8 firstPart; // the ground is part 1 and those from 5 up to this one, the background parts 2 to 4
} BattleStageLayout;

enum BattleStageType {
    STAGE_TYPE_MOVING, // a vehicle, the road scrolls past it
    STAGE_TYPE_NORMAL,
    STAGE_TYPE_ELEVATOR, // the walls of the shaft scroll upwards
    STAGE_TYPE_TURNING,
    STAGE_TYPE_SPINNING,
    STAGE_TYPE_NORMAL_SORTED, // the ground is sorted with the units
};

enum BattleStageHideFlags {
    STAGE_HIDE_PARTS = 0x1, // all but the ground and the rain
    STAGE_HIDE_GROUND = 0x2,
    STAGE_HIDE_BACKGROUND = 0x4, // parts 2 to 4
    STAGE_HIDE_RAIN = 0x8,
};

#define STAGE_ID_NO_SHADOWS 57
#define STAGE_ID_RAIN 58
#define STAGE_ID_FINAL 78 // needs the video memory of the other stages' tables, has no fixed camera

// Savemap.config
#define CONFIG_CAMERA_MASK 0x300
#define CONFIG_CAMERA_FIXED 0x100

#define BATTLE_END_HANDLED 100

// Drawing primitives of the two frame buffers
// 0x1C000 bytes from 0x80168000 and from 0x80184000 on the PS1. A packet grows by up to 16 bytes here.
#define BATTLE_PRIMS_SIZE 0x40000
extern _Alignas(16) u8 g_BattlePrimBuffers[2][BATTLE_PRIMS_SIZE];
#define BATTLE_PRIMS_0 g_BattlePrimBuffers[0]
#define BATTLE_PRIMS_1 g_BattlePrimBuffers[1]
#define BATTLE_PRIMS_END (g_BattlePrimBuffers[1] + BATTLE_PRIMS_SIZE)

#define BATTLE_MUSIC_BUFFER ((u32*)PSX_RAM(0x801D0000))

// Files are unpacked here before their parts go to their places
#define BATTLE_UNPACK_BUFFER ((u32*)BATTLE_UNPACK_ADDR)
#define BATTLE_CAMERA_BUFFER ((u32*)PSX_RAM(0x801A0000))
#define PLAYER_MODEL_SIZE 0xF000

#define NEXT_BATTLE_OPENING_CAMERA 84
#define NO_PLAYER_MODEL_FILE 200
#define BACK_ROW_DISTANCE 516

// Spare bone at the root of a unit, the cursor over the acting party member hangs on it
#define CURSOR_BONE 49

// Bit 31 of a model offset is a flag: a mirrored bone, a semi-transparent part of a stage
#define MODEL_OFFSET_MASK 0x7FFFFFFF
#define STAGE_MODEL(index) (g_BattleStage.bytes + (g_BattleStage.header.offsets[index] & MODEL_OFFSET_MASK))

#define SCRATCH_S32(index) (*(s32*)getScratchAddr(index))
#define SCRATCH_VECTOR ((VECTOR*)getScratchAddr(0))
#define SCRATCH_MATRIX ((MATRIX*)getScratchAddr(0))

typedef struct {
    CVECTOR in;
    CVECTOR out;
    s16 semiTransBit;
    s32 depth;
} ClutTintScratch;

typedef struct {
    MATRIX* parent;
    MATRIX matrix;
} BattleMatrixScratch;

typedef struct {
    u8 running;
    u8 opcode;
    u8 pad[2];
    u8* sequence;
    s16 value;
    s16 angle;
} BattleCameraInterpreterScratch;

extern s32 g_BattleCameraFiles[];
extern RECT g_BattleCaitSithClutRect;
extern BattleModelSub g_BattleStageBones[10];
extern BattleStageFile g_BattleStage;
extern Yamada g_BattleEventFiles[];
extern u8 g_BattleSequenceImpact;
extern u8 g_BattleCoveredActor;
extern u16 g_BattleStatusChangedMask;
extern u8 g_BattleKeepTargetFacing;
extern u8 g_BattleCameraFocusSlot;
extern BattleModelSub g_BattlePartyAnchors[NUM_PARTY];
extern u8 g_BattleActionTargetCount;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 pad;
    u16 cursor; // 0xFF = start the script over
    u16 wait;
    u8 followFacing; // offsets turn with the unit; from the unit in focus, with the side it is attacked from
    u8 linear;       // moves are linear instead of eased
} BattleCameraPosState;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 pad0;
    u16 cursor;
    u16 wait;
    u8 linear;
    u8 pad1;
} BattleCameraTargetState;

// Commands of the scripts that move the camera
enum BattleCameraPosOp {
    CAM_POS_PLAY_SOUND = 0xD5,
    CAM_POS_FLASH = 0xD6,
    CAM_POS_SET_TOGGLE = 0xD7,
    CAM_POS_MOVE_TO_LISTED_TARGET = 0xD8,
    CAM_POS_SET_CURRENT = 0xD9,
    CAM_POS_EASED = 0xDA,
    CAM_POS_LINEAR = 0xDB,
    CAM_POS_FOLLOW_FACING = 0xDC,
    CAM_POS_SELECT_PLACEMENT = 0xDD,
    CAM_POS_FOCUS_EFFECT_MODEL = 0xDE,
    CAM_POS_FOCUS_ALL_TARGETS = 0xDF,
    CAM_POS_MOVE_TO_VIEW = 0xE0,
    CAM_POS_SET_PLACEMENT = 0xE1,
    CAM_POS_MOVE_TO_PLACEMENT = 0xE2,
    CAM_POS_MOVE_TO_UNIT = 0xE3,
    CAM_POS_MOVE_TO_ACTOR = 0xE4,
    CAM_POS_MOVE_TO_FOCUS = 0xE5,
    CAM_POS_MOVE_TO = 0xE6,
    CAM_POS_FOLLOW_ACTOR = 0xE7,
    CAM_POS_FOLLOW_FOCUS = 0xE9,
    CAM_POS_FOLLOW_UNIT = 0xEB,
    CAM_POS_SET_UNIT = 0xEF,
    CAM_POS_SET_ACTOR = 0xF0,
    CAM_POS_IGNORE_FACING = 0xF1,
    CAM_POS_AROUND_ACTOR = 0xF2,
    CAM_POS_AROUND_FOCUS = 0xF3,
    CAM_POS_WAIT = 0xF4,
    CAM_POS_SET_WAIT = 0xF5,
    CAM_POS_SET_FOCUS = 0xF7,
    CAM_POS_ORBIT = 0xF8,
    CAM_POS_SET = 0xF9,
    CAM_POS_LOOP = 0xFE,
    CAM_POS_END = 0xFF,
};

// Commands of the scripts that move the point the camera looks at
enum BattleCameraTargetOp {
    CAM_TARGET_MOVE_TO_LISTED_TARGET = 0xD8,
    CAM_TARGET_SET_CURRENT = 0xD9,
    CAM_TARGET_EASED = 0xDB,
    CAM_TARGET_LINEAR = 0xDC,
    CAM_TARGET_SELECT_PLACEMENT = 0xDD,
    CAM_TARGET_FOCUS_EFFECT_MODEL = 0xDE,
    CAM_TARGET_FOCUS_ALL_TARGETS = 0xDF,
    CAM_TARGET_MOVE_TO_VIEW = 0xE0,
    CAM_TARGET_SET_PLACEMENT = 0xE1,
    CAM_TARGET_MOVE_TO_PLACEMENT = 0xE2,
    CAM_TARGET_MOVE_TO_UNIT = 0xE3,
    CAM_TARGET_MOVE_TO_ACTOR = 0xE4,
    CAM_TARGET_MOVE_TO_FOCUS = 0xE5,
    CAM_TARGET_MOVE_TO = 0xE6,
    CAM_TARGET_FOLLOW_ACTOR = 0xE8,
    CAM_TARGET_FOLLOW_FOCUS = 0xEA,
    CAM_TARGET_FOLLOW_UNIT = 0xEC,
    CAM_TARGET_SET_UNIT = 0xF0,
    CAM_TARGET_WAIT = 0xF4,
    CAM_TARGET_SET_WAIT = 0xF5,
    CAM_TARGET_SET_FOCUS = 0xF8,
    CAM_TARGET_SET_ACTOR = 0xF9,
    CAM_TARGET_SET = 0xFA,
    CAM_TARGET_LOOP = 0xFE,
    CAM_TARGET_END = 0xFF,
};

#define CAM_LOOP_RESTART 0xC0 // operand of the LOOP commands

// Camera scripts with these ids are not in the loaded camera file's list
enum BattleCameraScriptId {
    CAM_SCRIPT_KEEP = -4,
    CAM_SCRIPT_VICTORY = -3,
    CAM_SCRIPT_OPENING = -2,
    CAM_SCRIPT_IDLE = -1,
};

#define NUM_CAMERA_VARIANTS 3   // of every script
#define CAMERA_VARIANT_RETURN 3 // no script: the way back to the placement of the formation

// Header of a loaded camera file, NUM_CAMERA_VARIANTS pointers for each script
typedef struct {
    u32 positionScripts; // PS1 addresses, as in the file
    u32 targetScripts;
    u32 victoryPositionScripts;
    u32 victoryTargetScripts;
} BattleCameraFile;

#define g_BattleCameraFile (*(BattleCameraFile*)BATTLE_CAMERA_BUFFER) // the file is linked for this address

// Values of g_BattleCameraFocusSlot besides an actor slot
#ifdef RETAIL_JP
#define CAM_FOCUS_ALL_TARGETS 0xFF
#else
#define CAM_FOCUS_ALL_TARGETS 15
#endif

extern s32 g_BattleCursorModel[];
extern u8 g_BattleCameraTargetOnGround;
extern u8 g_BattleIdleCameraScript[];
extern u8 g_BattleIdleTargetScript[];
extern u8* g_BattleOpeningCameraScripts[];
extern u8* g_BattleOpeningTargetScripts[];
extern BattleCameraPosState g_BattleCameraPosStates[NUM_CAMERA_VARIANTS + 1];
extern BattleCameraTargetState g_BattleCameraTargetStates[NUM_CAMERA_VARIANTS + 1];

extern u8 g_BattlePopupHeights[];
extern SVECTOR g_BattleStatusIconPos[1];
extern u8 g_BattleStatusIconFrameU[4];
extern u16 g_BattleStatusIconTimer;
extern SVECTOR g_BattleRainSplashCorners[4];
extern SVECTOR g_BattleRainDropEnds[2];
extern SVECTOR g_BattleStatusDigitsPos[1];
extern s16 g_BattleStatusDigits[4];
extern BattleBannerMessage g_BattleMessageQueue[64];
extern MATRIX g_BattleIconMatrix;
extern SVECTOR g_BattleStatusIconCorners[4];

// Values of attackEffectId that the engine treats in a special way: most bring a model of their own.
// The number is counted separately for each command.
enum BattleModelEffect {
    LIMIT_EFFECT_BLADE_BEAM = 2,
    LIMIT_EFFECT_OMNISLASH = 6,
    LIMIT_EFFECT_MOG_DANCE = 57,
    LIMIT_EFFECT_TOY_SOLDIER = 58,
    LIMIT_EFFECT_DEATH = 61,
    SKILL_EFFECT_ANGEL_WHISPER = 5,
    SKILL_EFFECT_CHOCOBUCKLE = 18,
    SKILL_EFFECT_DEATH_SENTENCE = 20,
    SKILL_EFFECT_ROULETTE = 21,
    ENEMY_EFFECT_JOKER = 50,
    ENEMY_EFFECT_RAISE = 144,
    MAGIC_EFFECT_RAISE = 7,
    MAGIC_EFFECT_ARAISE = 8,
    MAGIC_EFFECT_CONFU = 12,
    MAGIC_EFFECT_DEATH = 24,
    MAGIC_EFFECT_ESCAPE = 25,
    MAGIC_EFFECT_FAIGA = 29, // these five have another file for several targets
    MAGIC_EFFECT_BRIZAGA = 32,
    MAGIC_EFFECT_THUNDAGA = 35,
    MAGIC_EFFECT_BIOGA = 41,
    MAGIC_EFFECT_GRAVIGA = 44,
    ITEM_EFFECT_DEATH = 24,
    ITEM_EFFECT_CONFU = 29,
};

// What the camera scripts keep in the scratchpad
typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 argument; // actor index, duration or shift of a distance
    s32 unit;
    s32 bone; // or row of cameraViews
    s32 variant;
    s32 listedUnit;
    ModelRenderDesc model; // of the cursor over a unit
} BattleCameraScratch;

extern u8 g_BattleMenuPartySlot;    // whose turn the menu is for
extern u8 g_BattleMenuLimitSlot;    // party member that uses the Limit
extern s16 g_BattleMenuTargetFlags; // TargetFlags
extern s32 g_BattleMenuInputLocked; // the frame's button press has been used
extern u16 g_BattleTargetMask;      // units that can be picked
extern s32 g_BattleEventLog[];
extern u32 g_BattleCoinAmount;
extern u8 g_BattleOpeningCamera; // index into g_BattleOpeningCameraScripts
extern SVECTOR g_BattleOrigin;

// battle.c
extern u8 g_BattleTurnOrder[0x10];
extern u8 g_BattlePartyScriptOverride[12];

// battle_turn.c
extern u16 g_BattleTimeStopped;
extern u8 g_BattleStartFXFlags; // START_FX_*, applied at the start of the battle by batini
extern u8 g_BattleItemMenuRowCount;
extern void (*g_BattleActionHandlers[31])();

// battle_menu.c
extern BattleManipulateAttack g_BattleManipulateAttacks[NUM_ENEMY][16];

// battle_camera.c
#define CAMERA_SCRATCH_PTR(field) getScratchAddr((uintptr_t) & ((BattleCameraScratch*)0)->field / sizeof(s32))

// Lives in the scratchpad, behind the words of SCRATCH_S32()
typedef struct {
    u8 run;
    u8 op;
    u8* script;
    s16 angle;
    union {
        s16 slot;        // detached effect slot
        s16 spacing;     // combined distance between two models
        s16 delay;       // frames before gunfire / sparkle / magic
        s16 muzzleIndex; // index into muzzleDepths
        s16 fileIndex;   // index into g_BattleTransformFiles
    } a1;
    union {
        s16 targetY;    // vertical offset / target Y
        s16 flags;      // gunfire flags
        s16 scaleX;     // sparkle X scale
        s16 weaponKind; // Vincent transform weapon class
        s16 slot;       // delayed magic detached slot
    } a2;
    union {
        s16 targetActor; // linked script actor index
        s16 depth;       // gunfire Z depth
        s16 scaleY;      // sparkle Y scale
        s16 fileIndex;   // Vincent weapon-kind transform file index
        s16 animId;      // idle/current anim after transform
    } a3;
    s16 frames; // also a script number or a place in boneIndices
    s16 distance;
    u8 slot;
    u8 color; // retail only: 0 to 7, in the unit's half of a clut of unit 4
    SVECTOR pos;
} AnimScriptWork;

extern s32 (*const g_BattleRndMasterJmpTbl[3])(s32);
extern void MAGIC_SummonEffect(s32 targetMask, s16 caster); // of the file loaded last

// battle.c
void BattleCmdScriptDispatch(BattleActionEntry*);
void BattleClearFocusedActor(s32 unitSlot);
void BattleAttemptStealFromEnemy(void);
void BattleApplyMateriaEffects(s32 effects);

// battle_queue.c
void BattleMorphEnemy(void);
void BattleSetEnabledMagicIndex(s32 unitSlot);
void BattleKeepLastTargetKillFlag(void);
void BattleQueueActorAnim(s32 animId);
s32 BattleGetHurtAnimScript(void);
void BattleAddSequenceAction(s32 actionIndex);
void BattleSaveActionQueuePos(void);
void BattleRestoreActionQueuePos(void);
BattleActionQueueEntry* BattleActionQueueAlloc(void);
BattleQueueTargetEntry* BattleQueueTargetAlloc(void);
BattleImpactData* BattleAllocImpactData(BattleQueueTargetEntry* entry);
void BattleEndQueueTargets(void);
void BattleActionQueueAdd(s32 unitSlot, s32 type, s32 animId, s32 param);
void BattleSetLastMsgTimeAndSfx(s32 duration, s32 playSound);
void BattleClearLastEntryCamera(void);

// battle_turn.c
void BattleQueueMessage(s32 stringId);
s32 BattleCheckActionBlocked(void);
void BattleOpcodeCycle(s32 unitSlot, u8* script, s32 presetIdx);
void BattleQueuePendingAction(s16 unitSlot, s16 cmdIndex, s16 attackIndex, u16 targetMask);
void BattleRunFrameIfActionQueued(void);
void BattleCommitImpactHpMp(s32 targetIndex, s16 index);
s32 BattleSquareSelectNextScene(void);
s32 BattleAskOtherParty(void);
u8 BattleSetModelRootBone(s32 unitSlot, s32 boneIndex);
void BattleRefreshMenu(s32 unitSlot, s32 menuType);
void BattleProcessIncomingItems(void);
void BattleProcessEventQueue(s32);
void BattleSetQuadraMagic(s32 level);
s32 BattleApplyActionEffect(s32 effectPhase);
void BattleApplyVincentLimitTransform(void);
void BattleSetPowerFromWeaponMateriaAp(void);
void BattleResolveCover(BattleQueueTargetEntry*);
void BattleResolveAffinityPreDamage(void);
void BattleResolveAffinityPostDamage(void);
void BattleCreateImpactData(BattleQueueTargetEntry*, s16, u16, s16, s16);
void BattleSelectHurtAnim(s32);
void BattleCalcTargStats(s32);
void BattleClearHitResult(void);
s32 BattleUnitIsImmuneToAttack(s32);
s32 BattleRollStatusHit(void);
void BattleApplyDamageAndChargeLimitGauge(void);
void BattleAddPendingAbsorb(s32, s32, s32, s32);
void BattleDmgFormulaRun(void);
void BattleSetDamageNone(void);
void BattleSetDamageAsPhysical(void);
void BattleSetDamageAsMagical(void);
void BattleSetDamageFromCurrent(void);
void BattleSetDamageFromMax(void);
void BattleSetDamageAsCure(void);
void BattleSetDamageAsFixed(void);
void BattleSetDamageAsItem(void);
void BattleSetDamageAsFullCure(void);
void BattleSetDamageAsThrow(void);
void BattleSetDamageAsCoin(void);
void BattleSetDamageAsCurrentHp(void);
void BattleSetDamageAsMaxHpMinusCurrentHp(void);
void BattleSetDamageAsDice(void);
void BattleSetDamageAsTargetHpMinusOne(void);
void BattleSetDamageAsPlayTime(void);
void BattleSetDamageAsKillCount(void);
void BattleCalcAffinityFlags(void);
s32 BattleProcessStatusChanges(void);
s32 BattleGetStatusProtectionMask(s32 unitSlot, s32 inAction, s32 isRevive);
void BattleSelectTargets(void);
void BattleProcessTimers(void);
void BattleAdvanceTimers(void);
void BattleUpdatePartyGauges(void);
s32 BattleCalcDefPercent(s32);
void BattleResolveAttackFacing(void);
u16 BattlePickEnemyItem(SceneEnemy*, s32, s32, s32);
void BattleAddStringToDisplay(s32, s32, s32, u16*);
void BattleTransferUnitState(s32 successorSlot, s32 sourceSlot);
s32 BattleOpcodeGetRndBit(u16);
void BattleReleaseUnitReservedItems(s16 unitSlot);
void BattleCancelQueuedActions(s32 unitSlot, s32 minPriority);
void BattleUpdateBacklogState(s32 isBusy);
void BattleQueueImmediateAction(s32 unitSlot, s32 priority, s32 cmdIndex, s32 attackIndex, s32 targetMask);
s32 BattleGetAttackCommandId(s32 unitSlot);
void BattleRunUnitScript(s32 unitSlot, s32 scriptType, s32 priority);
extern u16 g_BattleVictoryMusicPending;
extern u16 g_BattleGameOverMusicPending;
s32 BattleGetSceneAttackIndex(s32 attackId);
void BattleProcessUnitKilled(s32 attackerSlot, s32 victimSlot, s32 byTimer);
// BattleCmdScriptDispatch's opcode handlers
void BattleActionWaitMessages(void);
void BattleResolveMagicActionIndex(void);
void BattleResolveSummonActionIndex(void);
void BattleActionUseItem(void);
void BattleSetupThrowAction(void);
void BattleSetupCoinThrowAction(void);
void BattleResolveEnemySkillActionIndex(void);
void BattleActionChangeRow(void);
void BattleActionDefend(void);
void BattleResolveLimitActionIndex(void);
void BattleActionResolveEnemyAttack(void);
void BattleActionManipulate(void);
void BattleActionShowMessage(void);
void BattleActionSelectTargets(void);
void BattleActionTargetSelf(void);
void BattleActionLoadAttack(void);
void BattleActionLoadItem(void);
void BattleActionLoadWeapon(void);
void BattleQueueCurrentActionEffect(void);
void BattleAction4xCut(void);
void BattleActionRunScript(void);
void BattleAction2xCut(void);
void BattleActionPoisonTick(void);
void BattleActionEnemyDeath(void);
void BattleActionSense(void);
void BattleActionMime(void);
void BattleActionFlash(void);
void BattleActionDeathblow(void);
void BattleActionMorph(void);
void BattleActionSetWeaponTargets(void);
void BattleActionExecute(void);
void BattleQueueFailedAction(s32 textId);
void BattleSetFormulaAndAttackStat(void);
s32 BattleOpcodeLoadVal(s32 row);
void BattleTurnOrderPass(void);
void BattleInitCharCmdState(s32 unitSlot);
void BattleInitTurnWorkHPMP(void);
void BattleUpdateUnitMasks(void);
void BattleAddAutoBattleActionByChance(s32 unitSlot, s32 trigger); // CounterTrigger
void BattleExecFormationAIScripts(void);
void BattleQueueEvent(s32 queue, s32 unitSlot, s32 callbackId, s32 param);
void BattleQueueEffect(s32 unitSlot, s32 animId, s32 actionId, s32 attackEffectId, s32 param, s32 flags,
                       s32 statusMask);

// battle_scene.c
void BattleNormalStartSeq(void);
void BattleNextStartSeq(void);
void BattleQueue1Execute(void);
void BattleCdromReadChain(void);
void BattleStopAllSounds(void);
void BattleDebugFillQueue(void);
void BattleBoneSetParentMatrix(MATRIX* parent, BattleModelSub* bone);
void BattleLoadPlayerModel(s32 actor);
void BattleLoadPlayerTexture(s32 actor);
void BattlePlayerInitModelWithSettings(u8 actorArg);
void BattleQueue1CameraInit(void);
void BattleResetSlot2Volume(void);
void BattleFadeOutMusic(void);
s16 BattleFindTargetIndex(s32 actor);
void BattlePlayMenuSound(u16 soundId);
void BattlePlaySoundAtActor(s32 sound, s16 actor, s32 pan);
void BattlePlaySoundSlot3(u16 soundId);
void BattleEnemyInitModelWithSettings(); // u8 actorArg
void BattleModelResetPose(u8 actor);
void BattleModelSetSemiTransparent(s16 actor);
void BattleModelStartFades(s16 actor);
void BattleDrawModel(s16 actor);
void BattleUpdateMatrixWithSelfAndParentAndSetToGte(BattleModelSub* modelSub);
void BattleUnitInitBonesAndMatrixes(s32 actorArg, void* skeleton, s32 isEnemy);
void BattlePlaySoundCentered(s32 soundId);

// battle_callback.c
s32 BattleMovementRegister(void (*callback)(void));
s32 BattleCameraRegister(void (*callback)(void));
void BattleCallbacksReset(void);
void BattleCameraResetCallbacks(void);
void BattleEffectUpdate(void);
void BattleMovementUpdate(void);
void BattleDetachedUpdate(void);
void BattleCameraUpdate(void);

// battle_camera.c
void BattleRunCameraScripts(s16 scriptId, s16 attackEffectId);
void BattleSelectCamera(s16 scriptId);

// battle_popup.c
void BattleDamagePopupTick(void);
void BattleDeathTwistTick(void);
void BattleDeathFadeTick(void);
void BattleDeathBreakApartTick(void);
void BattleDeathMeltTick(void);
void BattleDeathBossTick(void);
void BattleDeathMorphTick(void);
void BattleDeathRiseTick(void);
void BattleFadeToBlackTick(void);
OT_TYPE* BattleAddScreenFlash(u8 r, u8 g, u8 b);
s32 BattleGetMessageDuration(void);
void BattleDrawUnitMarkers(u8 actor);
void BattleUpdateUnitStatus(u8 actor);
void BattleOpeningBandsTick(void);
void BattleQueuedModelScaleTick(void);
void BattleInitRain(void);
void BattleDrawRain(void);
void BattleResetMessages(void);
void BattleShowMessage(s32 id, s32 delay, s32 duration, s32 playSound);
void BattleUpdateMessages(void);
void BattleSelectPlayerModelFiles(void);

// battle_model.c
void BattleStartEffectWithModel(s32 targetMask, s32 callbackArg);
void BattleStartSummon(void);
void BattleStoreUnitClut(u32* pTim, s32 unit);
void BattleLoadCaitSithPalette(void);
void BattleUpdateModelCluts(void);
void BattleEffectModelTick(void);

// battle_anim.c
void BattleReadUnitAnimFrame(s16 actor, s32* anims, u8* data);
void BattlePlaceModelInFront(u8 actor, u8 target, s16 distance, s16 y);
void BattleStartModelApproach(s16 actor, u8* script, s16 distance, void (*tick)(void), s16 frames, SVECTOR* pos);
void BattleGrenadeEffect(s32 targetMask, s16 actor);
void BattleImpactTick(void);
void BattleApplyImpactReaction(void);
void BattleSetPlayerEffectAnims(u8 actor, BattleUnpackedFile* file);
void BattleRestorePlayerEffectAnims(u8 actor);
void BattleStartSummonByEnemy(void);
void BattleLoadOverlaySector(s32 loc, s32 len);
void BattleDispatchModelRunMagic(u8 actor);
void BattleApplyToggleFlag(void);
void BattleSavePlayerEffectAnims(u8 actor);
void BattleGetModelBoneNumAndInitBones(s16* count, u8* data, s16 actor);
void BattleGetWeaponBoneNumAndInitBones(s16* count, u8* data, s16 actor);

// battle_icache.s
void BattleFlushInstructionCache(void);

// battle_vram.c
void BattleFlushImageQueue(void);

// battle_draw.s
s32 BattleModelAddTexturePage(BattleModelMesh* model, s32 page);

// battle_matrix.c
void BattleSparkleTick(void);
void BattleSpawnDelayedSparkle(s32 actor, SVECTOR* pos, s32 delay, s32 scaleX, s16 scaleY);
void BattleEffectSingleDustCloud(void);

// battle_hit.c
void BattleShellCasingTick(void);
void BattleGroundGlowTick(void);
void BattleMuzzleFlashTick(void);
void BattleGunFireTick(void);
void BattleSpawnGunFireAtMuzzle1(s32 target, s32 actor, s32 delay, s32 flags);
void BattleSpawnGunFireAtMuzzle2(s32 target, s32 actor, s32 delay, s32 flags);

// battle_keyframe.c
void BattleKeyframeParticleTick(void);
void BattleSpawnKeyframeEffect(SVECTOR* pos, s32 scriptAndFlags, s32 scale, s32 depthBias);

// battle_event.c
s32 BattleEventQueuePop(BattleEvent** args);
void BattleTargetImpactTick(void);
void BattleTargetSequenceTick(void);
void BattleTrailTick(void);
void BattleTrailSpawnerTick(void);
void BattleScheduleTargetImpacts(s32 targetMask, s32 delay, s32 interval);
void BattleScheduleTargetSequence(s32 delay, s32 interval);

// battle_flash.c
void BattleActorFlashTick(void);
void BattlePillarGrowTick(void);
void BattlePillarShrinkTick(void);
void BattleSparkTick(void);
void BattleSparkShowerTick(void);
void BattleSpawnPillar(s32 actor, s32 pillarType);
void BattleTriggerReflectFlash(s32 actor);
void BattleTriggerBarrierFlash(s32 actor);
void BattleTriggerMBarrierFlash(s32 actor);

// battle_sys.c
void BattleSetVsyncMode(s8 mode);
int BattleFlipDoubleBuffer(void);

// battle_menu.c
void BattleBannerUpdate(OT_TYPE* ot);
void BattleMenuSetListClip(s16 id);
void BattleTargetCursorReset(void);
void BattleTargetCursorUpdate(OT_TYPE* ot);
void BattleMenuResetPrimBuffer(void);
void BattleMenuDrawActiveWidgets(OT_TYPE* ot);
void BattleMenuUpdate(void);

// battle_window.c
s32 BattleMenuGetCloudHpRatio(void);
void BattleMenuUpdateHpMpBars(void);
void BattleMenuDrawStatus(void);
void BattleMenuDrawCommands(MenuTable* tables);
void BattleMenuDrawItems(void);
void BattleMenuDrawLimits(void);
void BattleMenuDrawMagic(void);
void BattleMenuDrawSummons(void);
void BattleMenuDrawEnemySkills(void);
void BattleMenuDrawCoin(void);
void BattleMenuDrawTargetStatus(void);
void BattleMenuDrawManipulate(void);
void BattleCaitSithSlotsReset(void);
s32 BattleCaitSithSlotsGetState(void);
void BattleMenuDrawCaitSithSlots(void);
void BattleCaitSithSlotsStoreResult(void);
void BattleTifaSlotsReset(void);
s32 BattleTifaSlotsGetState(void);
void BattleMenuDrawTifaSlots(void);
void BattleTifaSlotsStoreResult(void);
void BattleHandicapResetInput(void);
void BattleHandicapLoadReel(void);
s32 BattleHandicapIsReelStopped(void);
void BattleMenuDrawHandicap(void);
void BattleMenuDrawOtherPartyPrompt(void);
void BattleMenuSetTargetMask(void);
void BattleMenuInitTarget(void);
void BattleMenuUpdateTarget(void);

// Called between the files of the module, which the original did without a declaration.
void BattleActionQueueReset(void);
void BattleFrameUpdate(void);
s32 BattleExecuteQueuedActions(s32 priorityLimit);
void BattleUpdateEnemyAnim(s32 actor);

#endif
