//! PSYQ=3.3 CC1=2.6.3
#include "flame.h"

s32 g_MagicStyle;
MagicFlame g_MagicFlames[FLAME_COUNT];
extern SpriteRenderDesc g_MagicFire;
extern SVECTOR* g_MagicFirePos;
extern s32 g_MagicMixedClut;
extern MagicStreamWork* g_MagicStreamWork;
extern SVECTOR g_MagicRightMuzzle;
extern SVECTOR g_MagicLeftMuzzle;
extern MagicMuzzleWork* g_MagicMuzzleWork;

void MagicStart(s32 targets, s32 caster) {
    g_MagicStyle = MAGIC_FLAME_RED;
    MagicStartRight(targets, caster);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targets), 0x1DE);
}

void MagicStartRightBlue(s32 targets, s32 caster) {
    g_MagicStyle = MAGIC_FLAME_BLUE;
    MagicStartRight(g_BattleCurrentTargetMask, caster);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(g_BattleCurrentTargetMask), 0x1FA);
}

void MagicStartLeftBlue(s32 targets, s32 caster) {
    g_MagicStyle = MAGIC_FLAME_BLUE;
    MagicStartLeft(g_BattleCurrentTargetMask, caster);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(g_BattleCurrentTargetMask), 0x1FA);
}

void MagicStartBothRed(s32 targets, s32 caster) {
    g_MagicStyle = MAGIC_FLAME_RED;
    MagicStartBoth(targets, caster);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targets), 0x1DE);
}

void MagicStartBothBlue(s32 targets, s32 caster) {
    g_MagicStyle = MAGIC_FLAME_BLUE;
    MagicStartBoth(targets, caster);
}

void MagicStartBothMixed(s32 targets, s32 caster) {
    g_MagicStyle = MAGIC_FLAME_MIXED;
    MagicStartBoth(targets, caster);
    BattleAkaoCommand(AKAO_PLAY_TWO_SOUNDS, BattleEntityGetStereoPan(targets), 0x1DE, 0x1FA);
}

void MagicStartMuzzlesRed(s32 targets, s32 caster) {
    g_MagicStyle = MAGIC_FLAME_RED;
    MagicStartMuzzles(targets, caster);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targets), 0x1DE);
}

void MagicDrawFlame(MagicFlame* flame) {
    s32 way = rsin(flame->turn * flame->frame / 20);

    g_MagicFirePos->vx = flame->pos.vx + ((flame->reach.vx * way) >> 12);
    g_MagicFirePos->vy = flame->pos.vy + ((flame->reach.vy * way) >> 12) + flame->height;
    g_MagicFirePos->vz = flame->pos.vz + ((flame->reach.vz * way) >> 12);
    g_MagicFire.frameIndex = flame->frame * 10 / flame->lifetime | SPRITE_CLUT_BIAS;
    g_MagicFire.clutBias = flame->clut;
    BattleSetBillboardMatrix(g_MagicFirePos, 0x1800, -0x180);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicFire, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++flame->frame >= flame->lifetime) {
            flame->startFrame = EFFECT_DONE;
        } else {
            flame->height += flame->speed;
            flame->speed += flame->lift;
        }
    }
}

void MagicDrawFlames(void) {
    MagicStreamEffect* effect = CURRENT_EFFECT;
    s32 count;
    s32 i;

    count = 0;
    for (i = 0; i < FLAME_COUNT; i++) {
        if (g_MagicFlames[i].startFrame != EFFECT_DONE) {
            MagicDrawFlame(&g_MagicFlames[i]);
            count++;
        }
    }
    if (count == 0 && g_BattleEffectCount < 3) { // only this task and MagicFlipPage are left
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicClearFlames(void) {
    s32 i;

    for (i = FLAME_COUNT - 1; i >= 0; i--) {
        g_MagicFlames[i].startFrame = EFFECT_DONE;
    }
}

// Gives NULL when all are in use. MagicAddFlames does not check that: two streams start no more than 144.
MagicFlame* MagicAddFlame(void) {
    s32 i;

    for (i = 0; i < FLAME_COUNT; i++) {
        if (g_MagicFlames[i].startFrame == EFFECT_DONE) {
            g_MagicFlames[i].startFrame = 0;
            g_MagicFlames[i].frame = 0;
            return &g_MagicFlames[i];
        }
    }
    return NULL;
}

void MagicAddFlames(SVECTOR* pos, SVECTOR* direction, s32 frame, s32 count) {
    MagicFlame* flame;
    s32 scale; // 0x1000: as far as the target
    s32 i;

    for (i = 0; i < count; i++) {
        flame = MagicAddFlame();
        flame->lifetime = rand() % 15 + 10;
        flame->pos.vx = pos->vx + (rand() % 200 - 100);
        flame->pos.vy = pos->vy + (rand() % 200 - 100);
        flame->pos.vz = pos->vz + (rand() % 200 - 100);
        scale = ((rsin((frame << 12) / 6) << 10) >> 12) + 0xE00 + rand() % 0x400;
        flame->reach.vx = (direction->vx * scale) >> 12;
        flame->reach.vy = (direction->vy * scale) >> 12;
        flame->reach.vz = (direction->vz * scale) >> 12;
        flame->height = 0;
        flame->speed = 75;
        flame->lift = -(rand() % 15 + 5);
        flame->turn = rand() % 384 + 0x440;
        switch (g_MagicStyle) {
        case MAGIC_FLAME_RED:
            flame->clut = 0;
            break;
        case MAGIC_FLAME_BLUE:
            flame->clut = BLUE_CLUT;
            break;
        case MAGIC_FLAME_MIXED:
            flame->clut = g_MagicMixedClut;
            break;
        }
    }
    g_MagicMixedClut ^= BLUE_CLUT;
}

void MagicUpdateStream(void) {
    MagicStreamEffect* effect = CURRENT_EFFECT;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        MagicClearFlames();
        BattleEffectRegister(MagicDrawFlames);
    }
    if (effect->frame >= 0 && effect->frame < STREAM_FRAMES) {
        MagicAddFlames(&effect->pos, &effect->direction, effect->frame, FLAMES_PER_FRAME);
    }
    if (effect->frame == HIT_FRAME) {
        BattleQueueTargetImpact(effect->startFrame);
    }
    if (effect->frame == HIT_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

// The caster sweeps its two hands over all targets.
void MagicUpdateBoth(void) {
    MagicStreamEffect* effect = CURRENT_EFFECT;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        MagicClearFlames();
        BattleEffectRegister(MagicDrawFlames);
    }
    if (effect->frame >= 0 && effect->frame < STREAM_FRAMES) {
        g_MagicStreamWork->direction.vx = 0;
        g_MagicStreamWork->direction.vy = effect->angle;
        g_MagicStreamWork->direction.vz = 0;
        RotMatrixYXZ(&g_MagicStreamWork->direction, &g_MagicStreamWork->matrix);
        ApplyMatrixSV(&g_MagicStreamWork->matrix, &effect->direction, &g_MagicStreamWork->direction);
        BattleGetPartPosition(effect->startFrame, g_BattleModels[effect->startFrame].boneIndices[RIGHT_HAND],
                              &g_MagicStreamWork->pos);
        MagicAddFlames(&g_MagicStreamWork->pos, &g_MagicStreamWork->direction, effect->frame, FLAMES_PER_FRAME);
        g_MagicStreamWork->direction.vx = 0;
        g_MagicStreamWork->direction.vy = -effect->angle;
        g_MagicStreamWork->direction.vz = 0;
        RotMatrixYXZ(&g_MagicStreamWork->direction, &g_MagicStreamWork->matrix);
        ApplyMatrixSV(&g_MagicStreamWork->matrix, &effect->direction, &g_MagicStreamWork->direction);
        BattleGetPartPosition(effect->startFrame, g_BattleModels[effect->startFrame].boneIndices[LEFT_HAND],
                              &g_MagicStreamWork->pos);
        MagicAddFlames(&g_MagicStreamWork->pos, &g_MagicStreamWork->direction, effect->frame, FLAMES_PER_FRAME);
        effect->angle += effect->turn;
    }
    if (effect->frame == HIT_FRAME) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_MagicTargets >> i) & 1) {
                BattleQueueTargetImpact(i);
            }
        }
    }
    if (effect->frame == HIT_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

// The same from two points fixed to one part of the caster.
void MagicUpdateMuzzles(void) {
    MagicStreamEffect* effect = CURRENT_EFFECT;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        MagicClearFlames();
        BattleEffectRegister(MagicDrawFlames);
    }
    if (effect->frame >= 0 && effect->frame < STREAM_FRAMES) {
        BattleComputeRelativeMatrix(&g_BattleWorldView.m, &g_BattleModels[effect->startFrame].bones[MUZZLE_BONE].m,
                                    &g_MagicMuzzleWork->matrix);
        SetRotMatrix(&g_MagicMuzzleWork->matrix);
        SetTransMatrix(&g_MagicMuzzleWork->matrix);
        RotTrans(&g_MagicRightMuzzle, &g_MagicMuzzleWork->right, &g_MagicMuzzleWork->flag);
        RotTrans(&g_MagicLeftMuzzle, &g_MagicMuzzleWork->left, &g_MagicMuzzleWork->flag);
        g_MagicMuzzleWork->direction.vx = 0;
        g_MagicMuzzleWork->direction.vy = effect->angle;
        g_MagicMuzzleWork->direction.vz = 0;
        RotMatrixYXZ(&g_MagicMuzzleWork->direction, &g_MagicMuzzleWork->matrix);
        ApplyMatrixSV(&g_MagicMuzzleWork->matrix, &effect->direction, &g_MagicMuzzleWork->direction);
        g_MagicMuzzleWork->pos.vx = g_MagicMuzzleWork->right.vx;
        g_MagicMuzzleWork->pos.vy = g_MagicMuzzleWork->right.vy;
        g_MagicMuzzleWork->pos.vz = g_MagicMuzzleWork->right.vz;
        MagicAddFlames(&g_MagicMuzzleWork->pos, &g_MagicMuzzleWork->direction, effect->frame, FLAMES_PER_FRAME);
        g_MagicMuzzleWork->direction.vx = 0;
        g_MagicMuzzleWork->direction.vy = -effect->angle;
        g_MagicMuzzleWork->direction.vz = 0;
        RotMatrixYXZ(&g_MagicMuzzleWork->direction, &g_MagicMuzzleWork->matrix);
        ApplyMatrixSV(&g_MagicMuzzleWork->matrix, &effect->direction, &g_MagicMuzzleWork->direction);
        g_MagicMuzzleWork->pos.vx = g_MagicMuzzleWork->left.vx;
        g_MagicMuzzleWork->pos.vy = g_MagicMuzzleWork->left.vy;
        g_MagicMuzzleWork->pos.vz = g_MagicMuzzleWork->left.vz;
        MagicAddFlames(&g_MagicMuzzleWork->pos, &g_MagicMuzzleWork->direction, effect->frame, FLAMES_PER_FRAME);
        effect->angle += effect->turn;
    }
    if (effect->frame == HIT_FRAME) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_MagicTargets >> i) & 1) {
                BattleQueueTargetImpact(i);
            }
        }
    }
    if (effect->frame == HIT_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

// A stream from one hand of the caster to a target.
static inline void AttachStream(s32 target, s32 caster, s32 hand) {
    SVECTOR targetPos;
    SVECTOR pos; // unused: left over, START_SWEEP in flame_start.c gets the caster in it
    MagicStreamEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateStream)];

    effect->startFrame = target;
    BattleGetPartPosition(target, FIRST_BONE(target), &targetPos);
    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[hand], &effect->pos);
    effect->direction.vx = targetPos.vx - effect->pos.vx;
    effect->direction.vy = targetPos.vy - effect->pos.vy;
    effect->direction.vz = targetPos.vz - effect->pos.vz;
}

void MagicAttachRight(s32 target, s32 caster) { AttachStream(target, caster, RIGHT_HAND); }

void MagicAttachLeft(s32 target, s32 caster) { AttachStream(target, caster, LEFT_HAND); }
