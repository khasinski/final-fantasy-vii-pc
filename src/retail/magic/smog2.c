//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"

// Exhaust fumes: puffs shoot at the target and burst into smoke, lightning and twelve curling wisps.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of the task that starts the others: where the target is
    s16 size;         // of a puff: which of g_MagicPuffSizes
    s16 kind;         // of a burst: a BurstKind; of a wisp: the phase of its curl
    s16 target;
    s16 pad1A[3];
} HOST_SLOT MagicSmogEffect;

#define WISP_SEGMENTS 8
#define WISP_FRAMES 20
#define PUFF_FRAMES 8
#define PUFF_COUNT 6
#define SMOG_FRAMES 30 // of the task that starts the others

// Places in g_MagicBurstFrames
enum BurstKind {
    BURST_SMOKE,
    BURST_RAYS,
    BURST_LIGHTNING, // four of them, each flipped in another way
    BURST_IMPACT = BURST_LIGHTNING + 4,
    BURST_KINDS,
};

extern MagicSmogEffect g_BattleEffectSlots[];
SpriteRenderDesc g_MagicBurst;
extern s16 g_MagicBurstSizes[BURST_KINDS];
SpriteAnim* g_MagicBurstFrames[BURST_KINDS];
extern SpriteRenderDesc g_MagicPuff;
extern s16 g_MagicPuffSizes[PUFF_COUNT];

void MagicDrawBurst(void) {
    MagicSmogEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, g_MagicBurstSizes[effect->kind], 0);
    g_MagicBurst.frameIndex = effect->frame;
    g_MagicBurst.frames = g_MagicBurstFrames[effect->kind];
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBurst, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == g_MagicBurstFrames[effect->kind]->frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// A strip of smoke, bent into a sine wave.
void MagicAddWisp(s16 width, s16 phase, s16 step, s16 grey) {
    SVECTOR from[2];
    SVECTOR to[2];
    s32 p;
    s32 flag;
    u16 clut;
    u16 tpage;
    s32 color;
    s32 level;
    POLY_FT4* poly;
    s32 x;
    s32 x2;
    s32 otz;
    s16 i;

    level = grey;
    color = FT4_CODE_TRANS | (level << 16) | (level << 8) | level;
    tpage = GetTPage(0, 1, 960, 0);
    clut = GetClut(128, 483);
    poly = g_MagicPrimBuffer;
    for (i = 0; i < WISP_SEGMENTS; i++) {
        x = (rsin(phase + i * step) * width) >> 12;
        x2 = (rsin(phase + (i + 1) * step) * width) >> 12;
        from[0].vx = x - 64;
        from[1].vx = x + 64;
        from[0].vy = from[1].vy = i * 16 - 64;
        to[0].vx = x2 - 64;
        to[1].vx = x2 + 64;
        to[0].vy = to[1].vy = (i + 1) * 16 - 64;
        from[0].vx <<= 3;
        from[1].vx <<= 3;
        to[0].vx <<= 3;
        to[1].vx <<= 3;
        from[0].vy <<= 3;
        from[1].vy <<= 3;
        to[0].vy <<= 3;
        to[1].vy <<= 3;
        from[0].vz = from[1].vz = to[0].vz = to[1].vz = 0;
        otz = RotTransPers4(&from[0], &from[1], &to[0], &to[1], (s32*)&poly->x0, (s32*)&poly->x1, (s32*)&poly->x2,
                            (s32*)&poly->x3, &p, &flag);
        if (otz > 0) {
            setlen(poly, 9);
            PRIM_WORD(poly->r0) = color;
            poly->u1 = poly->u3 = 128;
            poly->v0 = poly->v1 = i * 16;
            poly->u0 = poly->u2 = 0;
            poly->v2 = poly->v3 = (i + 1) * 16;
            poly->tpage = tpage;
            poly->clut = clut;
            addPrim(&g_CurrentDb->ot[otz >> 2], poly);
            poly++;
        }
    }
    g_MagicPrimBuffer = poly;
}

void MagicDrawWisp(void) {
    MagicSmogEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x1800, 0);
    MagicAddWisp(8, effect->kind, 0x320, 120 - effect->frame * 6);
    effect->kind += 0x100; // also while the battle is paused
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vx -= effect->velocity.vx / 8;
        effect->velocity.vy -= effect->velocity.vy / 8;
        effect->velocity.vz -= effect->velocity.vz / 8;
        if (++effect->frame == WISP_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawPuff(void) {
    MagicSmogEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, (s16)(g_MagicPuffSizes[effect->size] * 3 >> 1), 0);
    g_MagicPuff.color.r = g_MagicPuff.color.g = g_MagicPuff.color.b = 0x80 - effect->frame * 4;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicPuff, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (++effect->frame == PUFF_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

#define SPAWN_BURST(range)                                                                                             \
    child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBurst)];                                                \
    child->pos.vx = effect->velocity.vx + rand() % (range) - (range) / 2;                                              \
    child->pos.vy = effect->velocity.vy + rand() % (range) - (range) / 2;                                              \
    child->pos.vz = effect->velocity.vz + rand() % (range) - (range) / 2;

void MagicUpdateSmog(void) {
    MagicSmogEffect* effect = CURRENT_EFFECT;
    MagicSmogEffect* child;
    MATRIX matrix;
    SVECTOR direction;
    SVECTOR offset;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        direction.vx = effect->velocity.vx - effect->pos.vx;
        direction.vy = effect->velocity.vy - effect->pos.vy;
        direction.vz = effect->velocity.vz - effect->pos.vz;
        BattleMatrixFromDirection(&direction, &matrix);
        offset.vx = 0;
        offset.vy = 0;
        offset.vz = 300;
        ApplyMatrixSV(&matrix, &offset, &offset);
        for (i = 0; i < PUFF_COUNT; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPuff)];
            child->velocity.vx = direction.vx / 14;
            child->velocity.vy = direction.vy / 14;
            child->velocity.vz = direction.vz / 14;
            child->pos.vx = effect->pos.vx + offset.vx * (PUFF_COUNT - i);
            child->pos.vy = effect->pos.vy + offset.vy * (PUFF_COUNT - i);
            child->pos.vz = effect->pos.vz + offset.vz * (PUFF_COUNT - i);
            child->size = i;
        }
    }
    if (effect->frame == PUFF_FRAMES) {
        SPAWN_BURST(600);
        child->kind = BURST_RAYS;
        for (i = 0; i < 4; i++) {
            SPAWN_BURST(1200);
            child->kind = BURST_SMOKE;
        }
        for (i = 0; i < 12; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawWisp)];
            child->pos.vx = effect->velocity.vx;
            child->pos.vy = effect->velocity.vy;
            child->pos.vz = effect->velocity.vz;
            offset.vx = 0;
            offset.vy = 0;
            offset.vz = 200;
            direction.vx = rand() % 4096;
            direction.vy = rand() % 4096;
            direction.vz = 0;
            RotMatrixYXZ(&direction, &matrix);
            ApplyMatrixSV(&matrix, &offset, &child->velocity);
            child->kind = 0;
        }
    }
    if (effect->frame >= 9 && effect->frame < 28) {
        SPAWN_BURST(1000);
        child->kind = BURST_IMPACT;
        SPAWN_BURST(1000);
        child->kind = rand() % 4 + BURST_LIGHTNING;
    }
    if (effect->frame == 25) {
        BattleQueueTargetImpact(effect->target);
    }
    if (++effect->frame == SMOG_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicSpawnSmog(s32 target, s32 caster) {
    MagicSmogEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSmog)];

    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_ATTACK], &effect->pos);
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->velocity);
    effect->target = target;
}

void MagicStart(s32 targets, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 4, MagicSpawnSmog);
    BattlePlaySoundAtActor(0x8A, caster, AKAO_PAN_CENTER);
}
