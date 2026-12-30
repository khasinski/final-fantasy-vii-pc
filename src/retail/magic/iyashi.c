//! PSYQ=3.3 CC1=2.6.3
#include "iyashi.h"
#include "attack_target.h"
#include "effect_prims.h"

// Healing Wind (Iyashi): the hands of the caster glow while ribbons swirl in towards their feet, then sparkles circle
// every target.

#define GLOW_FADE_FRAMES 10
#define GLOW_HOLD_FRAMES 30
#define GLOW_SCALE 0x800

#define SPARKLE_SPAWN_FRAMES 30
#define SHINE_LIFETIME 4

// Of the attack
#define RIBBON_START 11
#define RIBBON_SPAWN_FRAMES 80
#define SPARKLE_START 52

#define TRAIL_LENGTH 8
#define RIBBON_COUNT 100
#define RIBBON_FRAMES 20
#define RIBBON_WIDTH_STEP 20

// The two bones the glow stays between.
#define HAND_BONE1 12
#define HAND_BONE2 17

typedef struct {
    s16 startFrame;
    s16 frame;
    s16 target;
    s16 pad0;
    SVECTOR pos; // of the sparkle spawner: from the target, before turning
    u16 angle;
    u16 angleStep;
    SpriteAnim* frames;
    s16 scale;
    s16 pad1A[3];
} HOST_SLOT MagicHealEffect;

typedef struct {
    s16 used;
    s16 head; // next entry of trail to write
    u16 angle;
    u16 angleStep;
    s16 frame;
    s16 pad0;
    SVECTOR offset; // from the caster, before turning
    s16 pad14[4];
    SVECTOR trail[TRAIL_LENGTH];
} MagicRibbon;

extern MagicHealEffect g_BattleEffectSlots[];
MagicRibbon g_MagicRibbons[RIBBON_COUNT];
u8 g_MagicPages[2][HOST_PACKETS(MAGIC_PAGE_SIZE)];

void MagicDrawGlow(void) {
    MATRIX matrix;
    VECTOR hand1;
    VECTOR hand2;
    s32 flag;
    MagicHealEffect* effect = CURRENT_EFFECT;
    s32 frame;
    s16 scale;

    BattleComputeRelativeMatrix(&g_BattleWorldView.m, &g_BattleModels[g_MagicCaster].bones[HAND_BONE1].m, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTrans(&g_MagicHandOffset, &hand1, &flag);
    BattleComputeRelativeMatrix(&g_BattleWorldView.m, &g_BattleModels[g_MagicCaster].bones[HAND_BONE2].m, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTrans(&g_MagicHandOffset, &hand2, &flag);
    effect->pos.vx = (hand1.vx + hand2.vx) / 2;
    effect->pos.vy = (hand1.vy + hand2.vy) / 2;
    effect->pos.vz = (hand1.vz + hand2.vz) / 2;
    frame = effect->frame;
    if (frame < GLOW_FADE_FRAMES) {
        scale = frame * GLOW_SCALE / GLOW_FADE_FRAMES;
    } else {
        frame -= GLOW_FADE_FRAMES;
        if (frame < GLOW_HOLD_FRAMES) {
            scale = GLOW_SCALE;
        } else {
            frame -= GLOW_HOLD_FRAMES;
            if (frame < GLOW_FADE_FRAMES) {
                scale = -(frame * GLOW_SCALE) / GLOW_FADE_FRAMES + GLOW_SCALE;
            } else {
                effect->startFrame = EFFECT_DONE;
                return;
            }
        }
    }
    BattleSetBillboardMatrix(&effect->pos, scale, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicGlow, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicDrawSparkle(void) {
    MagicHealEffect* effect = CURRENT_EFFECT;

    g_MagicSparkle.frames = effect->frames;
    g_MagicSparkle.frameIndex = effect->frame;
    BattleSetBillboardMatrix(&effect->pos, effect->scale, 0);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSparkle, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame >= effect->frames->frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Circles a target from 1000 above the ground down to it, leaving a sparkle every frame.
void MagicSpawnSparkles(void) {
    MATRIX matrix;
    SVECTOR pos;
    MagicHealEffect* effect = CURRENT_EFFECT;
    MagicHealEffect* child;

    if (g_BattlePaused) {
        return;
    }
    g_MagicSparkleRotation.vy = effect->angle;
    RotMatrixYXZ(&g_MagicSparkleRotation, &matrix);
    ApplyMatrixSV(&matrix, &effect->pos, &pos);
    pos.vx += g_BattleModels[effect->target].rootTrans.vx;
    pos.vy += g_BattleModels[effect->target].rootTrans.vy;
    pos.vz += g_BattleModels[effect->target].rootTrans.vz;
    child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSparkle)];
    child->pos = pos;
    if (effect->frame & 1) {
        child->frames = &g_MagicSparkleFrames1;
    } else {
        child->frames = &g_MagicSparkleFrames2;
    }
    child->scale = 0x1000;
    effect->angle = (effect->angle + effect->angleStep) & 0xFFF;
    effect->pos.vy += 33;
    if (++effect->frame >= SPARKLE_SPAWN_FRAMES) {
        BattleQueueTargetImpact(effect->target);
        effect->startFrame = EFFECT_DONE;
    }
}

// Not used by the effect.
void MagicDrawShine(void) {
    MagicHealEffect* effect = CURRENT_EFFECT;

    g_MagicShine.u = effect->frame * 32 + 128;
    BattleSetBillboardMatrix(&effect->pos, 0x1000, -128);
    g_MagicPrimBuffer = BattleEffectSpriteAdd(&g_MagicShine, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame >= SHINE_LIFETIME) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Quads through the last positions of the ribbon, narrower and brighter
// towards its head. It grows to its full length at first and shrinks at the end.
void MagicDrawRibbon(MagicRibbon* ribbon) {
    SVECTOR v0, v1, v2, v3;
    s32 p;
    s32 flag;
    POLY_G4* prim;
    s32 width;
    s32 color;
    s32 pos;
    s32 length;
    s32 i;
    s32 otz;

    color = G4_CODE_TRANS;
    if (ribbon->frame <= TRAIL_LENGTH) {
        length = ribbon->frame;
    } else if (ribbon->frame <= RIBBON_FRAMES - TRAIL_LENGTH) {
        length = TRAIL_LENGTH;
    } else if (ribbon->frame <= RIBBON_FRAMES) {
        length = RIBBON_FRAMES - ribbon->frame;
    } else {
        return;
    }
    if (length < 2) {
        return;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    width = length * RIBBON_WIDTH_STEP;
    pos = (ribbon->head - length) & (TRAIL_LENGTH - 1);
    for (i = 1; i < length; i++) {
        v0.vx = v1.vx = ribbon->trail[pos].vx;
        v0.vy = ribbon->trail[pos].vy - width;
        v1.vy = ribbon->trail[pos].vy + width;
        v0.vz = v1.vz = ribbon->trail[pos].vz;
        pos = (pos + 1) & (TRAIL_LENGTH - 1);
        v2.vx = v3.vx = ribbon->trail[pos].vx;
        width -= RIBBON_WIDTH_STEP;
        v2.vy = ribbon->trail[pos].vy - width;
        v3.vy = ribbon->trail[pos].vy + width;
        v2.vz = v3.vz = ribbon->trail[pos].vz;
        prim = g_MagicPrimBuffer;
        otz = RotAverage4(&v0, &v1, &v2, &v3, (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                          &p, &flag);
        if (otz > 0) {
            PRIM_WORD(prim->r0) = PRIM_WORD(prim->r1) = color;
            color += 0x101010;
            setlen(prim, 8);
            PRIM_WORD(prim->r2) = PRIM_WORD(prim->r3) = color;
            AddPrim(&g_CurrentDb->ot[otz >> 2], prim);
            g_MagicPrimBuffer = prim + 1;
        }
    }
}

void MagicUpdateRibbon(MagicRibbon* ribbon) {
    MATRIX matrix;
    SVECTOR pos; // unused: left over, MagicSpawnSparkles puts its sparkle there

    if (!g_BattlePaused) {
        g_MagicRibbonRotation.vy = ribbon->angle;
        RotMatrixYXZ(&g_MagicRibbonRotation, &matrix);
        ApplyMatrixSV(&matrix, &ribbon->offset, &ribbon->trail[ribbon->head]);
        ribbon->trail[ribbon->head].vx += g_MagicCasterPos->vx;
        ribbon->trail[ribbon->head].vy += g_MagicCasterPos->vy;
        ribbon->trail[ribbon->head].vz += g_MagicCasterPos->vz;
        ribbon->head = (ribbon->head + 1) & (TRAIL_LENGTH - 1);
        ribbon->angle = (ribbon->angle + ribbon->angleStep) & 0xFFF;
        ribbon->offset.vx -= ribbon->offset.vx >> 2;
        ribbon->offset.vy -= ribbon->offset.vy >> 3;
        if (++ribbon->frame >= RIBBON_FRAMES) {
            ribbon->used = 0;
            return;
        }
    }
    MagicDrawRibbon(ribbon);
}

void MagicUpdateRibbons(void) {
    s32 count = 0;
    s32 i;
    MagicHealEffect* effect = CURRENT_EFFECT;

    for (i = 0; i < RIBBON_COUNT; i++) {
        if (g_MagicRibbons[i].used) {
            MagicUpdateRibbon(&g_MagicRibbons[i]);
            count++;
        }
    }
    if (count == 0) {
        effect->startFrame = EFFECT_DONE;
    }
}

MagicRibbon* MagicAddRibbon(void) {
    s32 i;

    for (i = 0; i < RIBBON_COUNT; i++) {
        if (g_MagicRibbons[i].used == 0) {
            g_MagicRibbons[i].used = 1;
            return &g_MagicRibbons[i];
        }
    }
    return NULL;
}

void MagicUpdateHeal(void) {
    MATRIX unused[2]; // the original reserves this space
    MagicHealEffect* effect = CURRENT_EFFECT;
    MagicHealEffect* child;
    MagicRibbon* ribbon;
    s32 frame;
    s32 i;
    s32 radius;
    s32 height;

    if (!g_BattlePaused) {
        frame = effect->frame;
        if (frame == 0) {
            BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(MODEL_POS(g_MagicCaster)), 0x22);
        }
        if (frame == RIBBON_START) {
            BattleEffectRegister(MagicDrawGlow);
            BattleEffectRegister(MagicUpdateRibbons);
        }
        if (frame == SPARKLE_START) {
            for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                if ((g_MagicTargets >> i) & 1) {
                    child = &g_BattleEffectSlots[BattleEffectRegister(MagicSpawnSparkles)];
                    child->target = i;
                    child->pos.vx = g_BattleModels[i].collisionRadius;
                    child->pos.vy = -1000;
                    child->pos.vz = 0;
                    child->angle = rand() & 0xFFF;
                    child->angleStep = 0x200;
                }
            }
        }
        if (frame >= RIBBON_START) {
            frame -= RIBBON_START;
            if (frame < RIBBON_SPAWN_FRAMES && (frame & 3) == 0) {
                ribbon = MagicAddRibbon();
                if (ribbon != NULL) {
                    radius = frame * 25 + 1000;
                    height = frame * 6 + 500;
                    ribbon->offset.vx = rand() % radius + radius;
                    ribbon->offset.vy = -(rand() % height) - height;
                    ribbon->offset.vz = 0;
                    ribbon->angle = rand() & 0xFFF;
                    ribbon->angleStep = (rand() & 0x3F) + 0x80;
                    ribbon->head = 0;
                    ribbon->frame = 0;
                }
            }
        }
        if (effect->frame == RIBBON_START + RIBBON_SPAWN_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
        effect->frame++;
    }
}

void MagicFlipPage(void) {
    MagicHealEffect* effect = CURRENT_EFFECT;

    g_MagicPrimBuffer = g_MagicPages[effect->frame];
    if (g_BattleEffectCount < 2) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame ^= 1;
}

void MagicStart(s32 targetMask, s32 caster) {
    s32 i;

    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicFlipPage);
    BattleEffectRegister(MagicUpdateHeal);
    g_MagicTargets = targetMask;
    g_MagicCaster = caster;
    g_MagicCasterModel = &g_BattleModels[caster];
    // The root has the layout of a BattleModelSub. Reached as rootTrans of the BattleModel, it gives other code.
    g_MagicCasterPos = &MODEL_ROOT(g_BattleModels[caster])->trans;
    for (i = 0; i < RIBBON_COUNT; i++) {
        g_MagicRibbons[i].used = 0;
    }
}
