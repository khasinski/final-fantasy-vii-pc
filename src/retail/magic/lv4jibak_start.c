//! PSYQ=3.3 CC1=2.6.3
#include "lv4jibak.h"
#include "geometry.h"

#define FUSE_MAX_PIECES 32

SVECTOR g_MagicCasterPos; // pad: set once it is known
s32 g_MagicFuseCount;

// The fuse swings around the straight way to the target as a sine wave, first to a random side.
void MagicStartFuse(s32 target, s32 caster) {
    FuseWork* work = FUSE_WORK;
    MagicFuseEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateFuse)];
    MagicFuse* fuse;
    s32 radius;
    s32 random;
    s32 count;
    s32 value;
    s32 i;

    BattleGetPartPosition(target, FIRST_BONE(target), &effect->pos);
    radius = g_BattleModels[target].collisionRadius + 0xE0;
    if (radius > MAX_UNIT_RADIUS_SMALL) {
        radius = MAX_UNIT_RADIUS_SMALL;
    }
    effect->radius = radius;
    effect->size = (radius << 12) / 300;
    effect->fuse = g_MagicFuseCount;
    effect->timer = 0;
    effect->state = FUSE_FADE_IN;
    effect->target = target;
    fuse = &g_MagicFuses[g_MagicFuseCount++];
    if (!g_MagicCasterPos.pad) {
        BattleGetPartPosition(caster, FIRST_BONE(caster), &g_MagicCasterPos);
        g_MagicCasterPos.vy = 0;
        g_MagicCasterPos.pad = true;
    }
    random = rand();
    fuse->direction.vx = effect->pos.vx - g_MagicCasterPos.vx;
    fuse->direction.vy = 0;
    fuse->direction.vz = effect->pos.vz - g_MagicCasterPos.vz;
    if (random & 1) {
        fuse->side.vx = -fuse->direction.vz;
        fuse->side.vz = fuse->direction.vx;
    } else {
        fuse->side.vx = fuse->direction.vz;
        fuse->side.vz = -fuse->direction.vx;
    }
    fuse->side.vy = 0;
    value = VectorNormal(&fuse->direction, &fuse->direction);
    VectorNormal(&fuse->side, &fuse->side);
    i = SquareRoot0(value);
    work->lastOtz = random % 140 + 200;
    radius /= 3;
    work->amplitude = radius + random % radius;
    work->phase = work->phaseStep = 0x1000 / (random % 12 + 16);
    work->points[0] = g_MagicCasterPos;
    work->points[1] = effect->pos;
    work->vectors[1].vx = FIXED_MUL(fuse->direction.vx, work->lastOtz);
    work->vectors[1].vy = 0;
    work->vectors[1].vz = FIXED_MUL(fuse->direction.vz, work->lastOtz);
    work->vectors[2] = fuse->side;
    count = i / work->lastOtz + 1;
    if (count > FUSE_MAX_PIECES) {
        count = FUSE_MAX_PIECES;
    }
    fuse->count = count;
    count++;
    fuse->nodes[0].pos = work->points[0];
    for (i = 1; i < count; i++) {
        work->points[0].vx += work->vectors[1].vx;
        work->points[0].vz += work->vectors[1].vz;
        value = FIXED_MUL(rsin(work->phase), work->amplitude);
        work->points[2].vx = work->points[0].vx + FIXED_MUL(value, work->vectors[2].vx);
        work->points[2].vy = 0;
        work->points[2].vz = work->points[0].vz + FIXED_MUL(value, work->vectors[2].vz);
        fuse->nodes[i].pos = work->points[2];
        work->vectors[0].vx = work->points[2].vx - fuse->nodes[i - 1].pos.vx;
        work->vectors[0].vy = 0;
        work->vectors[0].vz = work->points[2].vz - fuse->nodes[i - 1].pos.vz;
        VectorNormal(&work->vectors[0], &work->vectors[0]);
        fuse->nodes[i].angle = MagicGetRotationAxis(&g_MagicForward, &work->vectors[0], &work->vectors[3]);
        fuse->nodes[i].axis = work->vectors[3];
        work->phase += work->phaseStep;
    }
    fuse->nodes[0].axis = fuse->nodes[1].axis;
    fuse->nodes[0].angle = fuse->nodes[1].angle;
}

void MagicStart(s32 targets, s32 caster) {
    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 1, MagicStartFuse);
    g_MagicCasterPos.pad = false;
    g_MagicFuseCount = 0;
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targets), 0x116);
}
