//! PSYQ=3.3 CC1=2.6.3
#include "bioga1.h"

extern ModelRenderDesc g_MagicBlob;
extern MATRIX g_MagicBlobMatrix;
extern s32 g_Bioga1SphereModel[];
#undef g_MagicSphereVertices
#define g_MagicSphereVertices ((SVECTOR*)(g_Bioga1SphereModel + 1)) // those in the model of g_MagicSphere
extern SVECTOR* g_MagicSphereFrames[16];
extern ModelRenderDesc g_MagicSphere;
extern MATRIX g_MagicSphereMatrix;

// One of the four blobs. They swell and wobble out of step with each other.
void MagicDrawBlob(void) {
    MagicBioEffect* effect = CURRENT_EFFECT;
    s32* model;
    s32* source;
    SVECTOR* vertex;
    SVECTOR* shape;
    s32 frame;
    s32 count;
    s32 size;
    s32 i;

    g_MagicBlobMatrix.m[0][0] = ((rsin((effect->frame + effect->startFrame * 3) * 273) << 9) >> 12) + 0x1200;
    g_MagicBlobMatrix.m[1][1] = ((rsin((effect->frame + effect->startFrame * 3) * 409) << 9) >> 12) + 0x1200;
    frame = effect->frame;
    if (frame < 5) {
        g_MagicBlobMatrix.m[0][0] = g_MagicBlobMatrix.m[0][0] * effect->frame / 5;
        g_MagicBlobMatrix.m[1][1] = g_MagicBlobMatrix.m[1][1] * effect->frame / 5;
    } else if ((frame -= 5) < 20) {
        // wait
    } else if ((frame -= 20) < 10) {
        g_MagicBlobMatrix.m[0][0] = g_MagicBlobMatrix.m[0][0] * (10 - frame) / 10;
        g_MagicBlobMatrix.m[1][1] = g_MagicBlobMatrix.m[1][1] * (10 - frame) / 10;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    size = (g_MagicBlobMatrix.m[0][0] * effect->size) >> 12;
    g_MagicBlobMatrix.m[0][0] = size > 0x7FFF ? 0x7FFF : size;
    size = (g_MagicBlobMatrix.m[1][1] * effect->size) >> 12;
    g_MagicBlobMatrix.m[1][1] = size > 0x7FFF ? 0x7FFF : size;
    model = g_MagicBlobModels[effect->startFrame];
    source = g_MagicBlobShapes[effect->startFrame];
    vertex = MODEL_VERTICES(model);
    shape = MODEL_VERTICES(source);
    count = MODEL_VERTEX_COUNT(model);
    for (i = 0; i < count; i++) {
        vertex[i].vx = shape[i].vx + ((rsin(i * 500 + effect->frame * 300) * 50) >> 12);
        vertex[i].vy = shape[i].vy + ((rcos(0) * 0) >> 12);
    }
    BattleSetMatrixPosition(&effect->pos, 0, &g_MagicBlobMatrix);
    SetRotMatrix(&g_MagicBlobMatrix);
    SetTransMatrix(&g_MagicBlobMatrix);
    g_MagicBlob.model = g_MagicBlobModels[effect->startFrame];
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBlob, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// Steps through its shapes, one for each frame.
void MagicDrawSphere(void) {
    MagicBioEffect* effect = CURRENT_EFFECT;
    MATRIX* matrix = SCRATCH_MATRIX;
    VECTOR* scale = SCRATCH_SCALE;
    s32 frame;
    s32 size;
    s32 level;
    s32 shade;
    s32 i;

    size = ((rsin(effect->frame * 273) << 8) >> 13) + 0xE80;
    frame = effect->frame;
    if (frame < 10) {
        level = (frame << 12) / 10;
    } else if ((frame -= 10) < 20) {
        level = 0x1000;
    } else if ((frame -= 20) < 10) {
        level = -(frame << 12) / 10 + 0x1000;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    frame = (((size * level) >> 12) * effect->size) >> 12;
    if (frame > 0x7FFF) {
        frame = 0x7FFF;
    }
    scale->vx = scale->vy = scale->vz = frame;
    if (!g_BattlePaused) {
        SVECTOR* vertex = g_MagicSphereVertices;
        SVECTOR* source = g_MagicSphereFrames[effect->frame & 15];

        for (i = 0; i < SPHERE_VERTEX_COUNT; i++) {
            vertex[i] = source[i];
        }
    }
    g_MagicSphereMatrix.t[0] = effect->pos.vx;
    g_MagicSphereMatrix.t[1] = effect->pos.vy;
    g_MagicSphereMatrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &g_MagicSphereMatrix, matrix);
    ScaleMatrix(matrix, scale);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicSphere, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        // The shade of this frame, there and back; nothing uses it.
        shade = effect->frame * 4 % (SHADE_COUNT * 2);
        if (shade >= SHADE_COUNT) {
            shade = SHADE_COUNT * 2 - shade;
        }
        effect->frame++;
    }
}

#include "bio_slime.c"

void MagicSpawnSlime(void) {
    MagicBioEffect* effect = CURRENT_EFFECT;
    MagicBioEffect* slime;
    s32 size;

    if (g_BattlePaused) {
        return;
    }
    slime = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSlime)];
    slime->pos.vx = effect->pos.vx + (((rand() % 2000 - 1000) * effect->size) >> 12);
    slime->pos.vy = 0;
    slime->pos.vz = effect->pos.vz + (((rand() % 2000 - 1000) * effect->size) >> 12);
    size = ((rand() % 2560 + 0x1000) * effect->size) >> 12;
    if (size > 0x7FFF) {
        size = 0x7FFF;
    }
    slime->size = size;
    slime->speed = rand() % 140 + 10;
    if (++effect->frame >= 30) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicUpdatePoison(void) {
    MagicBioEffect* effect = CURRENT_EFFECT;
    MagicBioEffect* child;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSphere)];
        child->pos = effect->pos;
        child->size = effect->size;
    }
    if (effect->frame >= 0 && effect->frame < BLOB_COUNT * 2 && effect->frame % 2 == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBlob)];
        child->startFrame = effect->frame / 2;
        child->pos.vx = effect->pos.vx + rand() % 2048 - 0x400;
        child->pos.vy = effect->pos.vy + rand() % 2048 - 0x400;
        child->pos.vz = effect->pos.vz + rand() % 2048 - 0x400;
        child->size = effect->size;
    }
    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicSpawnSlime)];
        child->pos = effect->pos;
        child->size = effect->size;
    }
    if (effect->frame == 30) {
        BattleQueueTargetImpact(effect->target);
    }
    if (effect->frame == 30) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicSpawnPoison(s32 target, s32 caster) {
    MagicBioEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdatePoison)];

    effect->target = target;
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->pos);
    effect->size = BattleGetTargetRadius(target);
}
