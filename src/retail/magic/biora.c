//! PSYQ=3.3 CC1=2.6.3
#include "biora.h"

#define SLIME_LEVEL (-0x80)

extern ModelRenderDesc g_MagicBlob;
extern MATRIX g_MagicBlobMatrix;

// A blob that swells, wobbles and shrinks. Its vertices sway sideways around their resting places.
void MagicDrawBlob(void) {
    MagicBioEffect* effect = CURRENT_EFFECT;
    SVECTOR* vertices;
    SVECTOR* shape;
    s32 frame;
    s32 count;
    s32 i;

    g_MagicBlobMatrix.m[0][0] = ((rsin((effect->frame + effect->startFrame * 3) * 273) * 80) >> 12) + 0x1000;
    g_MagicBlobMatrix.m[1][1] = ((rsin((effect->frame + effect->startFrame * 3) * 409) * 80) >> 12) + 0x1000;
    frame = effect->frame;
    if (frame < 5) {
        g_MagicBlobMatrix.m[0][0] = g_MagicBlobMatrix.m[0][0] * frame / 5;
        g_MagicBlobMatrix.m[1][1] = g_MagicBlobMatrix.m[1][1] * effect->frame / 5;
    } else if ((frame -= 5) < 20) {
        // wait
    } else if ((frame -= 20) < 5) {
        g_MagicBlobMatrix.m[0][0] = g_MagicBlobMatrix.m[0][0] * (5 - frame) / 5;
        g_MagicBlobMatrix.m[1][1] = g_MagicBlobMatrix.m[1][1] * (5 - frame) / 5;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    vertices = MODEL_VERTICES(g_MagicBlobModels[effect->startFrame]);
    shape = MODEL_VERTICES(g_MagicBlobShapes[effect->startFrame]);
    count = MODEL_VERTEX_COUNT(g_MagicBlobModels[effect->startFrame]);
    for (i = 0; i < count; i++) {
        vertices[i].vx = shape[i].vx + ((rsin(i * 500 + effect->frame * 300) * 50) >> 12);
        vertices[i].vy = shape[i].vy + ((rcos(0) * 0) >> 12);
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

#include "bio_bubbles.c"

#include "bio_slime.c"

void MagicUpdateSlime(void) {
    MagicBioEffect* effect = CURRENT_EFFECT;
    MagicBioEffect* slime;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame % 4 == 0) {
        slime = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSlime)];
        slime->pos.vx = effect->pos.vx + rand() % 2000 - 1000;
        slime->pos.vy = 0;
        slime->pos.vz = effect->pos.vz + rand() % 2000 - 1000;
        slime->size = rand() % 1280 + 0x1000;
        slime->speed = rand() % 50 + 50;
    }
    if (++effect->frame >= 20) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicUpdateBiora(void) {
    MagicBioEffect* effect = CURRENT_EFFECT;
    MagicBioEffect* child;
    s32 unused[2]; // the original reserves this space

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame >= 0 && effect->frame < BLOB_COUNT * 2 && effect->frame % 2 == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBlob)];
        child->startFrame = effect->frame / 2;
        child->pos.vx = effect->pos.vx + rand() % 1600 - 800;
        child->pos.vy = effect->pos.vy + rand() % 1600 - 800;
        child->pos.vz = effect->pos.vz + rand() % 1600 - 800;
    }
    if (effect->frame >= 0 && effect->frame < 20 && effect->frame % 2 == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBubbles)];
        child->pos.vx = effect->pos.vx + rand() % 1200 - 600;
        child->pos.vy = effect->pos.vy + rand() % 1200 - 600;
        child->pos.vz = effect->pos.vz + rand() % 1200 - 600;
        child->size = rand() % 4096 + 0x1000;
    }
    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSlime)];
        child->pos = effect->pos;
    }
    if (effect->frame == 20) {
        BattleQueueTargetImpact(effect->target);
    }
    if (effect->frame == 20) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicSpawnBiora(s32 target, s32 caster) {
    MagicBioEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateBiora)];

    effect->target = target;
    effect->caster = caster;
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->pos);
    BattleAkaoCommand(AKAO_PLAY_SOUND, AKAO_PAN_CENTER, SFX_BIOGA);
}
