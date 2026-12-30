//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"

#define LEAF_COUNT 60

// Leaves whirl over to the targets, gather there and scatter.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of the attack: where the targets are
    s16 kind;
    s16 radius;
    s16 angle;
    s16 turn;
    s16 pad1C[2];
} HOST_SLOT MagicLeafEffect;

// The life of a leaf: it whirls around the caster, moves to the targets, is drawn together above them and flies away.
#define LEAVE_FRAME 10
#define ARRIVE_FRAME 25
#define SCATTER_FRAME 35
#define LEAF_FRAMES 45
#define FULL_LEVEL 8

#define LEAF_KINDS 3
#define HIT_FRAME 40
#define FADE_START 43
#define ATTACK_FRAMES 50

extern MagicLeafEffect g_BattleEffectSlots[];
extern s16 g_MagicLeafLevel;
extern VECTOR g_MagicLeafScale;
extern ModelRenderDesc g_MagicLeaf;
extern s32* g_MagicLeafModels[LEAF_KINDS];
s32 g_MagicTargets;

void MagicDrawLeaf(void) {
    MATRIX matrix;
    MATRIX view;
    SVECTOR offset;
    SVECTOR rotation;
    s32 flag;
    MagicLeafEffect* effect = CURRENT_EFFECT;

    offset.vx = (rsin(effect->angle) * effect->radius) >> 12;
    offset.vz = (rcos(effect->angle) * effect->radius) >> 12;
    rotation.vx = effect->turn;
    rotation.vy = effect->turn << 1;
    rotation.vz = 0;
    RotMatrixYXZ(&rotation, &matrix);
    ScaleMatrix(&matrix, &g_MagicLeafScale);
    matrix.t[0] = effect->pos.vx + offset.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz + offset.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicLeaf.flags = g_MagicLeafLevel != FULL_LEVEL ? MODEL_SEMI_TRANS : 0;
    g_MagicLeaf.color = g_MagicLeafLevel << 4;
    g_MagicLeaf.model = g_MagicLeafModels[effect->kind];
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicLeaf, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame >= LEAVE_FRAME && effect->frame < ARRIVE_FRAME) {
            effect->pos.vx += effect->velocity.vx;
            effect->pos.vz += effect->velocity.vz;
        }
        if (effect->frame >= ARRIVE_FRAME && effect->frame < SCATTER_FRAME) {
            effect->pos.vy += (-1600 - effect->pos.vy) / 8;
            effect->radius -= effect->radius / 6;
        }
        if (effect->frame == SCATTER_FRAME) {
            offset.vx = 0;
            offset.vy = 0;
            offset.vz = 400;
            rotation.vx = rand() % 4096;
            rotation.vy = rand() % 4096;
            rotation.vz = 0;
            RotMatrix(&rotation, &matrix);
            matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&offset, &effect->velocity, &flag);
        }
        if (effect->frame >= SCATTER_FRAME) {
            effect->radius += 200;
            effect->pos.vx += effect->velocity.vx;
            effect->pos.vz += effect->velocity.vz;
            effect->pos.vy += effect->velocity.vy;
        }
        effect->angle += 0x100;
        effect->turn += 0x80;
        if (++effect->frame == LEAF_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicUpdateAttack(void) {
    SVECTOR unused[2]; // the original reserves this space
    SVECTOR velocity;
    MATRIX unused2; // the original reserves this space
    MagicLeafEffect* effect = CURRENT_EFFECT;
    MagicLeafEffect* leaf;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        velocity.vx = (effect->velocity.vx - effect->pos.vx) / (ARRIVE_FRAME - LEAVE_FRAME);
        velocity.vz = (effect->velocity.vz - effect->pos.vz) / (ARRIVE_FRAME - LEAVE_FRAME);
        for (i = 0; i < LEAF_COUNT; i++) {
            leaf = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawLeaf)];
            leaf->angle = rand() % 4096;
            leaf->kind = rand() % LEAF_KINDS;
            leaf->turn = rand() % 4096;
            leaf->radius = rand() % (3000 - ((rsin(i * 25 + 500) * 2500) >> 12));
            leaf->pos.vx = effect->pos.vx;
            leaf->pos.vy = -i * 40;
            leaf->pos.vz = effect->pos.vz;
            leaf->velocity.vx = velocity.vx;
            leaf->velocity.vy = velocity.vy; // uninitialized in original; overwritten at SCATTER_FRAME before read
            leaf->velocity.vz = velocity.vz;
        }
    }
    if (effect->frame == HIT_FRAME) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_MagicTargets >> i) & 1) {
                BattleQueueTargetImpact(i);
                BattleSpawnKeyframeEffectOnUnitScaled(i, 0x27, 0x1800);
            }
        }
    }
    if (effect->frame < FULL_LEVEL) {
        g_MagicLeafLevel++;
    }
    if (effect->frame >= FADE_START) {
        g_MagicLeafLevel--;
    }
    if (++effect->frame == ATTACK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicStart(s32 targets, s32 caster) {
    MagicLeafEffect* effect;

    BattleEffectRegister(MagicFlipPage);
    g_MagicTargets = targets;
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateAttack)];
    BattleGetPartPosition(caster, FIRST_BONE(caster), &effect->pos);
    BattleEntityGetCenter(targets, &effect->velocity);
    BattlePlaySoundAtActor(0x68, caster, AKAO_PAN_CENTER);
}
