//! PSYQ=3.3 CC1=2.6.3
#include "dispatch.h"
#include "effect.h"
#include "effect_prims.h"

// Stars flicker over the target, then it is hit in three bursts of sparks.
#define SPARK_COUNT 222
#define SPARKS_PER_BURST 18

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 size;   // the radius of the target; of a star and of the hit: the scale
    s16 spread; // twice the radius
    s16 drop;   // how far below the middle of the target the stars start
    s16 height; // of the space the stars appear in
    s16 length; // of a spark
    s16 speed;  // of a spark
    s16 kind;   // of a star: the frame it appeared in; of a burst: its first spark
    s16 pad1A[3];
} HOST_SLOT MagicPunchEffect;

typedef struct {
    SVECTOR pos;
    SVECTOR tail; // the other end of the line, from pos
    SVECTOR velocity;
} MagicSpark;

extern MagicPunchEffect g_BattleEffectSlots[];
s32 g_MagicTarget;
s32 g_MagicSparkCount; // the next free spark
MagicSpark g_MagicSparks[SPARK_COUNT];

// Frames of the attack
#define STARS_START 1
#define STARS_END 8
#define BURSTS_START 8
#define HIT_FRAME 9
#define BURSTS_END 11
#define ATTACK_LAST_FRAME 24
#define SPARK_LAST_FRAME 8 // black by then
#define HIT_LAST_FRAME 11  // of the animation

extern SpriteRenderDesc g_MagicStar;

// Work area in the scratchpad.
typedef struct {
    s32 pad00;
    s32 p;
    s32 otz;
    s32 flag;
    CVECTOR head;
    CVECTOR tail;
    CVECTOR fadedHead;
    CVECTOR fadedTail;
    SVECTOR end;
} MagicSparkWork;

extern SpriteRenderDesc g_MagicHit;

// Of a spark, blue, green and red
#define HEAD_COLOR 0x1C1450
#define TAIL_COLOR 0x6050F0

// Seen for two frames, the second time at half the size. The second and the fifth star make the screen flash.
void MagicDrawStar(void) {
    MagicPunchEffect* effect = CURRENT_EFFECT;
    s16 size;

    if (effect->frame != 0) {
        size = effect->size >> 1;
    } else {
        size = effect->size;
    }
    BattleSetBillboardMatrix(&effect->pos, size, 0);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicStar, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame > 0) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->kind == 2 || effect->kind == 5) {
            if (effect->frame != 0) {
                BattleScreenFlashOut(1);
            } else {
                BattleScreenFlashIn(1);
            }
        }
        effect->frame++;
    }
}

// One burst of sparks: lines that fade to black.
void MagicDrawSparks(void) {
    MagicPunchEffect* effect = CURRENT_EFFECT;
    MagicSparkWork* work;
    SVECTOR unused[2]; // the original reserves this space
    LINE_G2* prim;
    s32 fade;
    s32 index;
    s32 i;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    work = (MagicSparkWork*)PSX_SCRATCHPAD(0x000);
    prim = g_MagicPrimBuffer;
    fade = effect->frame << 9;
    SetFarColor(0, 0, 0);
    PRIM_WORD(work->head) = HEAD_COLOR;
    PRIM_WORD(work->tail) = TAIL_COLOR;
    DpqColor(&work->head, fade, &work->fadedHead);
    DpqColor(&work->tail, fade, &work->fadedTail);
    work->fadedHead.cd = PRIM_LINE_G2 | PRIM_TRANS;
    index = effect->kind;
    for (i = 0; i < SPARKS_PER_BURST; i++) {
        work->end.vx = g_MagicSparks[index].pos.vx + g_MagicSparks[index].tail.vx;
        work->end.vy = g_MagicSparks[index].pos.vy + g_MagicSparks[index].tail.vy;
        work->end.vz = g_MagicSparks[index].pos.vz + g_MagicSparks[index].tail.vz;
        work->otz = RotTransPers(&g_MagicSparks[index].pos, (s32*)&prim->x0, &work->p, &work->flag);
        RotTransPers(&work->end, (s32*)&prim->x1, &work->p, &work->flag);
        setlen(prim, 4);
        PRIM_WORD(prim->r0) = PRIM_WORD(work->fadedHead);
        PRIM_WORD(prim->r1) = PRIM_WORD(work->fadedTail);
        addPrim(&g_CurrentDb->ot[work->otz >> 2], prim);
        if (!g_BattlePaused) {
            g_MagicSparks[index].pos.vx += g_MagicSparks[index].velocity.vx;
            g_MagicSparks[index].pos.vy += g_MagicSparks[index].velocity.vy;
            g_MagicSparks[index].pos.vz += g_MagicSparks[index].velocity.vz;
        }
        if (++index >= SPARK_COUNT) {
            index = 0;
        }
        prim++;
    }
    g_MagicPrimBuffer = prim;
    if (effect->frame >= SPARK_LAST_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicDrawHit(void) {
    MagicPunchEffect* effect = CURRENT_EFFECT;

    g_MagicHit.frameIndex = effect->frame;
    BattleSetBillboardMatrix(&effect->pos, effect->size, -(effect->size >> 2));
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicHit, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= HIT_LAST_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicUpdatePunch(void) {
    VECTOR direction;
    VECTOR base;
    s32 i;     // or the scale of a star of full size
    s32 index; // or a random scale
    s32 sum;
    s32 speed; // or the length of the line
    MagicPunchEffect* effect;
    MagicPunchEffect* child;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->frame >= STARS_START && effect->frame < STARS_END) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawStar)];
        child->pos.vx = effect->pos.vx + rand() % effect->spread - effect->size;
        child->pos.vy = effect->pos.vy - rand() % effect->height + effect->drop;
        child->pos.vz = effect->pos.vz + rand() % effect->spread - effect->size;
        i = (effect->size << 12) / 400;
        index = rand() % 4096 + 0x800;
        child->size = (i * index) >> 12;
        child->kind = effect->frame;
    }
    if (effect->frame >= BURSTS_START && effect->frame < BURSTS_END) {
        if (effect->frame == HIT_FRAME) {
            BattleScreenFlashIn(1);
        }
        if (effect->frame == HIT_FRAME + 1) {
            BattleScreenFlashOut(4);
        }
        index = g_MagicSparkCount;
        g_BattleEffectSlots[BattleEffectRegister(MagicDrawSparks)].kind = index;
        base.vx = rand() % effect->spread - effect->size;
        base.vy = rand() % effect->spread - effect->size;
        base.vz = rand() % effect->spread - effect->size;
        for (i = 0; i < SPARKS_PER_BURST; i++) {
            g_MagicSparks[index].pos = effect->pos;
            direction.vx = rand() % effect->spread - effect->size + base.vx;
            direction.vy = rand() % effect->spread - effect->size + base.vy;
            direction.vz = rand() % effect->spread - effect->size + base.vz;
            VectorNormal(&direction, &direction);
            sum = direction.vx + direction.vy + direction.vz;
            speed = effect->length + (sum & 0x1F);
            g_MagicSparks[index].tail.vx = (speed * direction.vx) >> 12;
            g_MagicSparks[index].tail.vy = (speed * direction.vy) >> 12;
            g_MagicSparks[index].tail.vz = (speed * direction.vz) >> 12;
            speed = sum < 0 ? effect->speed >> 1 : 0;
            speed += effect->speed + (sum & 0xF) + (direction.vx & 0xF);
            g_MagicSparks[index].velocity.vx = (speed * direction.vx) >> 12;
            g_MagicSparks[index].velocity.vy = (speed * direction.vy) >> 12;
            g_MagicSparks[index].velocity.vz = (speed * direction.vz) >> 12;
            // The original mixes up the axes here.
            g_MagicSparks[index].pos.vx += g_MagicSparks[index].tail.vy;
            g_MagicSparks[index].pos.vy += g_MagicSparks[index].velocity.vz;
            g_MagicSparks[index].pos.vz += g_MagicSparks[index].tail.vx;
            if (++index >= SPARK_COUNT) {
                index = 0;
            }
        }
        g_MagicSparkCount = index;
    }
    if (effect->frame == HIT_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawHit)];
        child->pos = effect->pos;
        child->size = (effect->size << 12) / 350;
    }
    if (effect->frame == HIT_FRAME) {
        BattleQueueTargetImpact(g_MagicTarget);
    }
    if (effect->frame >= ATTACK_LAST_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

// Everything is measured by the target, up to a limit.
void MagicBeginAnimation(void) {
    MagicPunchEffect* effect = CURRENT_EFFECT;
    s32 radius;
    s32 size;
    s32 height;

    effect->startFrame = EFFECT_DONE;
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdatePunch)];
    BattleGetPartPosition(g_MagicTarget, FIRST_BONE(g_MagicTarget), &effect->pos);
    radius = g_BattleModels[g_MagicTarget].collisionRadius + 224;
    if (radius > MAX_UNIT_RADIUS_SMALL) {
        radius = MAX_UNIT_RADIUS_SMALL;
    }
    size = radius;
    effect->size = size;
    effect->spread = size * 2;
    height = -(effect->pos.vy >> 1);
    effect->drop = height;
    effect->height = height * 3;
    effect->length = size / 10 + 140;
    effect->speed = size / 8 + 55;
}

void MagicStart(s32 targets, s32 unusedCaster) {
    s32 i;
    s32 count;

    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    COUNT_TARGETS(i, count, (targets >> i) & 1, g_MagicTarget);
    BattleEffectRegister(MagicBeginAnimation);
    g_MagicSparkCount = 0;
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targets), SFX_GOBLIN_PUNCH);
}
