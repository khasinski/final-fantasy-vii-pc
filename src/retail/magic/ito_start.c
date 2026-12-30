//! PSYQ=3.3 CC1=2.6.3
#include "ito.h"

#define THREAD_LOOSEN 21 // the frame from which a thread goes away from the target again
#define WEBS_START 17
#define WEBS_END 31
#define HIT_FRAME 36
#define ATTACK_FRAMES 50

extern u32 g_MagicTexture2[];

void MagicGetThreadEnd(MagicThreadEffect* thread, SVECTOR* pos) {
    pos->vx = thread->pos.vx + ((rcos(thread->angle) * thread->radius) >> 12);
    pos->vy = thread->pos.vy;
    pos->vz = thread->pos.vz + ((rsin(thread->angle) * thread->radius) >> 12);
}

// Leaves a line behind in every frame.
void MagicUpdateThread(void) {
    MagicThreadEffect* effect = CURRENT_EFFECT;
    MagicTrailPiece* line;
    SVECTOR unused[2]; // the original reserves this space

    if (g_BattlePaused) {
        return;
    }
    line = MagicAddLine();
    if (line != NULL) {
        MagicGetThreadEnd(effect, &line->from);
    }
    if (effect->frame < THREAD_FLIGHT) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->radius = (rsin(effect->frame * 200) * effect->swing) >> 12;
    } else {
        effect->angle += effect->kind;
        effect->pos.vy -= 5;
    }
    if (effect->frame >= THREAD_LOOSEN) {
        effect->radius += effect->radius / 64;
    }
    if (line != NULL) {
        MagicGetThreadEnd(effect, &line->to);
    }
    if (++effect->frame == THREAD_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicUpdateSpit(void) {
    MagicThreadEffect* effect = CURRENT_EFFECT;
    MagicThreadEffect* child;
    SVECTOR rotation; // unused: left over, MagicUpdatePath in seed.c turns its matrix by it
    SVECTOR offset;
    SVECTOR head;
    MATRIX matrix;
    s16 height;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSpit)];
        child->velocity.vx = child->velocity.vy = 0; // the second was meant to be vz
        child->velocity.vy = ratan2(effect->velocity.vx - effect->pos.vx, effect->velocity.vz - effect->pos.vz);
        offset.vx = offset.vy = 0;
        offset.vz = 400;
        RotMatrixYXZ(&child->velocity, &matrix);
        ApplyMatrixSV(&matrix, &offset, &offset);
        child->pos.vx = effect->pos.vx += offset.vx;
        child->pos.vy = effect->pos.vy += offset.vy;
        child->pos.vz = effect->pos.vz += offset.vz;
        // Original bug, also below: g_BattleHitActor instead of the target, wrong if several units are hit
        BattleGetPartPosition(effect->target, g_BattleModels[g_BattleHitActor].boneIndices[PART_HEAD], &head);
        height = head.vy - 200;
        for (i = 0; i < THREAD_COUNT; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateThread)];
            child->pos.vx = effect->pos.vx;
            child->pos.vy = effect->pos.vy;
            child->pos.vz = effect->pos.vz;
            child->velocity.vx = (effect->velocity.vx - child->pos.vx) / THREAD_FLIGHT;
            child->velocity.vy = (height / THREAD_COUNT * i - child->pos.vy) / THREAD_FLIGHT;
            child->velocity.vz = (effect->velocity.vz - child->pos.vz) / THREAD_FLIGHT;
            if (!(i & 1)) {
                child->angle = rand() % 512 - 0x100;
                child->kind = g_MagicTurn * 0x180;
            } else {
                child->angle = rand() % 512 + 0x700;
                child->kind = -(g_MagicTurn * 0x180);
            }
            child->radius = 0;
            child->swing = ((rsin(i * 0x66) * 600) >> 12) + 600 + ((rsin(i * 800) * 200) >> 12);
        }
    }
    if (effect->frame == HIT_FRAME) {
        BattleSpawnKeyframeEffectOnUnit(effect->target, 0x33);
        BattleQueueTargetImpact(effect->target);
    }
    if (effect->frame >= WEBS_START && effect->frame < WEBS_END) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawWeb)];
        BattleGetPartPosition(effect->target, FIRST_BONE(g_BattleHitActor), &child->pos);
        child->pos.vx += rand() % 1000 - 500;
        child->pos.vy += rand() % 1000 - 500;
        child->pos.vz += rand() % 1000 - 500;
        child->kind = rand() % 2;
    }
    if (++effect->frame == ATTACK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicSpawnSpit(s32 target, s32 caster) {
    MagicThreadEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSpit)];

    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_MOUTH], &effect->pos);
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->velocity);
    effect->target = target;
    if (effect->pos.vz > effect->velocity.vz) {
        g_MagicTurn = -1;
    }
    BattleEffectRegister(MagicUpdateLines);
}

void MagicStart(s32 targets, s32 caster) {
    s16 i;

    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture2, 0, 0, 0);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 4, MagicSpawnSpit);
    BattlePlaySoundAtActor(0x6A, caster, AKAO_PAN_CENTER);
    for (i = 0; i < LINE_COUNT; i++) {
        g_MagicLines[i].active = 0;
    }
}
