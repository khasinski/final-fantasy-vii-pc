//! PSYQ=3.3 CC1=2.6.3

#include "common.h"
#include "magic/magic.h"
#include "magic/magic_private.h"
#include "magic/sennkoku.h"
#include "battle/battle.h"

// Death Sentence (死の宣告 / Sennkoku) and Roulette (ルーレット / Roulette).

// Hit timeline, in frames of the effect slot.
#define START_EVENT_FRAME 1
#define SOUND_FRAME 17
#define END_EVENT_FRAME 32
#define APPLY_FRAME 36
#define TIMELINE_LENGTH 50

// Roulette pointer spin.
#define SPIN_STEPS 48
#define POINTER_WIDTH 24
#define POINTER_HEIGHT 16
#define PHASE_HIT_EVENT 10
#define PHASE_END 45

#define SENNKOKU_PAGE_SIZE 0xC000

// g_SennkokuMode
#define MODE_DEATH_SENTENCE 0
#define MODE_ROULETTE 1

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    u16 rotY;
    char pad[0x12];
} HOST_SLOT SennkokuData;

// Scratchpad layout while drawing the pointer.
typedef struct {
    char pad0[4];
    s32 p;
    char pad1[4];
    s32 flag;
    char pad2[0x20];
    SVECTOR pos;
    char pad3[0x78];
    DVECTOR corner[4];
} SennkokuScratch;

extern SennkokuData g_BattleEffectSlots[];

static void SennkokuMainSetup(s32 targetMask);

// TIM uploaded on setup
u32 g_SennkokuImage[80]; // from the disc
u32 g_SennkokuEffectModel[4763]; // from the disc
// frames per cursor step; slows towards the end
s32 g_SennkokuSpinDelayTable[48] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 2, 2, 3, 3, 4, 4, 6, 6,
};
u8 g_SennkokuPrimBuffer[2][SENNKOKU_PAGE_SIZE];
void* g_SennkokuBufferPtr;
SennkokuData* g_SennkokuFlipEffect; // slot running SennkokuDoubleBufferFlip
s32 g_SennkokuCandidateMask;
s32 g_SennkokuTargetMask;
s32 g_SennkokuTargetUnit; // first set bit of the target mask
s32 g_SennkokuMode;
s32 g_SennkokuCandidateUnits[NUM_BATTLE_ACTOR];
s32 g_SennkokuCursor;
s32 g_SennkokuCandidateCount;
s32 g_SennkokuStep;
s32 g_SennkokuStepDelay;
s32 g_SennkokuPhase;

// Never registered: the effect draws into the battle's own primitive buffer.
static void SennkokuDoubleBufferFlip(void) {
    u8* buf;

    buf = g_SennkokuPrimBuffer[1];
    if (g_DbIndex == 0) {
        buf = g_SennkokuPrimBuffer[0];
    }
    g_SennkokuBufferPtr = buf;
    if (g_BattleEffectCount < 2) {
        *(s32*)g_SennkokuFlipEffect = EFFECT_DONE;
    }
}

void* MAGIC_DeathSentence(s32 targetMask, s32 callbackArg) {
    g_SennkokuMode = MODE_DEATH_SENTENCE;
    SennkokuMainSetup(targetMask);
    return (EffectModel*)g_SennkokuEffectModel;
}

void* MAGIC_Roulette(s32 targetMask, s32 callbackArg) {
    g_SennkokuMode = MODE_ROULETTE;
    SennkokuMainSetup(targetMask);
    return (EffectModel*)g_SennkokuEffectModel;
}

static void SennkokuHitTimeline(void) {
    SennkokuData* effect;
    BattleEvent* event;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    if (effect->frame == START_EVENT_FRAME) {
        event = BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_START);
        event->pos = effect->pos;
        event->u.rotY = effect->rotY;
    } else if (effect->frame == SOUND_FRAME) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), SFX_1A4);
    } else if (effect->frame == END_EVENT_FRAME) {
        BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_END);
    }

    if (effect->frame >= TIMELINE_LENGTH) {
        effect->startFrame = EFFECT_DONE;
    }
    if (g_BattlePaused == 0) {
        if (effect->frame == APPLY_FRAME) {
            BattleQueueTargetImpact(g_SennkokuTargetUnit);
        }
        effect->frame++;
    }
}

static void SennkokuRouletteSpinTick(void) {
    SennkokuScratch* scratch;
    SennkokuData* effect;
    SennkokuData* hit;
    POLY_FT4* prim;
    s32 unit;

    effect = &g_BattleEffectSlots[g_BattleEffectCursor];
    scratch = (SennkokuScratch*)getScratchAddr(0);
    if (g_SennkokuPhase == 0 && g_BattlePaused == 0) {
        g_SennkokuStepDelay--;
        if (g_SennkokuStepDelay <= 0) {
            g_SennkokuCursor++;
            if (g_SennkokuCursor >= g_SennkokuCandidateCount) {
                g_SennkokuCursor = 0;
            }
            g_SennkokuStep++;
            if (g_SennkokuStep >= SPIN_STEPS) {
                if (g_SennkokuTargetUnit == g_SennkokuCandidateUnits[g_SennkokuCursor]) {
                    g_SennkokuPhase = 1;
                }
                g_SennkokuStepDelay = g_SennkokuSpinDelayTable[SPIN_STEPS - 1];
            } else {
                g_SennkokuStepDelay = g_SennkokuSpinDelayTable[g_SennkokuStep];
            }
            unit = g_SennkokuCandidateUnits[g_SennkokuCursor];
            BattleGetPartPosition(unit, g_BattleModels[unit].boneIndices[0], &scratch->pos);
            BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&scratch->pos), SFX_1E3);
        }
    }

    unit = g_SennkokuCandidateUnits[g_SennkokuCursor];
    g_BattleTrianglesTested = g_SennkokuTargetMask;
    g_BattleTrianglesDrawn = g_SennkokuCandidateMask;
    BattleGetPartPosition(unit, g_BattleModels[unit].boneIndices[0], &scratch->pos);
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTransPers(&scratch->pos, (s32*)&scratch->corner[0], &scratch->p, &scratch->flag);
    scratch->corner[1] = scratch->corner[2] = scratch->corner[3] = scratch->corner[0];

    // The pointer is a 24x16 sprite beside the unit, mirrored for the enemy side. Each word below packs
    // (u, v, clut) for vertex 0, (u, v, tpage) for vertex 1 and (u, v) for vertices 2 and 3.
    prim = g_BattlePrim;
    if (unit < START_ENEMY) {
        scratch->corner[0].vx -= POINTER_WIDTH;
        scratch->corner[2].vx -= POINTER_WIDTH;
        *(u32*)&prim->u0 = 0x78480018;
        *(u32*)&prim->u1 = 0x4D0000;
        *(u32*)&prim->u2 = 0x1018;
        *(u32*)&prim->u3 = 0x1000;
    } else {
        scratch->corner[1].vx += POINTER_WIDTH;
        scratch->corner[3].vx += POINTER_WIDTH;
        *(u32*)&prim->u0 = 0x78480000;
        *(u32*)&prim->u1 = 0x4D0018;
        *(u32*)&prim->u2 = 0x1000;
        *(u32*)&prim->u3 = 0x1018;
    }
    scratch->corner[2].vy += POINTER_HEIGHT;
    scratch->corner[3].vy += POINTER_HEIGHT;
    *(u32*)&prim->x0 = *(u32*)&scratch->corner[0];
    *(u32*)&prim->x1 = *(u32*)&scratch->corner[1];
    *(u32*)&prim->x2 = *(u32*)&scratch->corner[2];
    *(u32*)&prim->x3 = *(u32*)&scratch->corner[3];
    setlen(prim, 9);
    *(u32*)&prim->r0 = 0x808080;
    prim->code = 0x2E; // POLY_FT4, semi-transparent
    addPrim(&g_CurrentDb->ot[3], prim);
    prim++;
    g_BattlePrim = prim;

    if (g_SennkokuPhase != 0) {
        if (g_SennkokuPhase == PHASE_HIT_EVENT) {
            hit = &g_BattleEffectSlots[BattleEffectRegister(SennkokuHitTimeline)];
            hit->pos = effect->pos;
            hit->rotY = effect->rotY;
        }
        if (g_SennkokuPhase >= PHASE_END) {
            effect->startFrame = EFFECT_DONE;
        }
        g_SennkokuPhase++;
    }
    if (g_BattlePaused == 0) {
        effect->frame++;
    }
}

static void SennkokuStartTask(void) {
    SennkokuData* slots;
    SennkokuData* spin;
    u32 candidates;
    s32 count;
    s32 i;

    g_BattleEffectSlots[g_BattleEffectCursor].startFrame = EFFECT_DONE;
    slots = g_BattleEffectSlots;
    if (g_SennkokuMode != MODE_DEATH_SENTENCE) {
        spin = &slots[BattleEffectRegister(SennkokuRouletteSpinTick)];
        BattleGetPartPosition(g_SennkokuTargetUnit, g_BattleModels[g_SennkokuTargetUnit].boneIndices[10], &spin->pos);
        spin->rotY = g_BattleModels[g_SennkokuTargetUnit].rootRot.vy;

        // every unit in the battle that is not downed
        candidates = g_BattleData.targetableMask & ~g_BattleData.downedActors;
        g_SennkokuCandidateMask = candidates;
        count = 0;
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if (candidates & (1 << i)) {
                g_SennkokuCandidateUnits[count++] = i;
            }
        }
        g_SennkokuCandidateCount = count;
        g_SennkokuCursor = rand() % count;
        g_SennkokuStep = 0;
        g_SennkokuPhase = 0;
        g_SennkokuStepDelay = g_SennkokuSpinDelayTable[0];
    } else {
        spin = &slots[BattleEffectRegister(SennkokuHitTimeline)];
        BattleGetPartPosition(g_SennkokuTargetUnit, g_BattleModels[g_SennkokuTargetUnit].boneIndices[10], &spin->pos);
        spin->rotY = g_BattleModels[g_SennkokuTargetUnit].rootRot.vy;
    }
}

static void SennkokuMainSetup(s32 targetMask) {
    s32 i;
    s32 count;

    BattleSetLoadTimToVram(g_SennkokuImage, 0, 0, 0);
    g_SennkokuTargetMask = targetMask;
    i = 0;
    count = 0;
    for (; i < NUM_BATTLE_ACTOR; i++) {
        if ((targetMask >> i) & 1) {
            count++;
            if (count == 1) {
                g_SennkokuTargetUnit = i;
            }
        }
    }
    BattleEffectRegister(SennkokuStartTask);
}
