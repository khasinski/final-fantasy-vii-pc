//! PSYQ=3.3 CC1=2.6.3
#include "bioga2.h"

#define SMOKE_VERTICES 746
#define SLIME_FADE_FRAMES 15
#define SLIME_LEVEL (-0x80)

extern s32 g_Bioga2SmokeModel[];
#undef g_MagicSmokeVertices
#define g_MagicSmokeVertices ((SVECTOR*)(g_Bioga2SmokeModel + 1)) // those in the model of g_MagicSmoke
ModelRenderDesc g_MagicSmoke;
extern MATRIX g_MagicSmokeMatrix;

// A dome of smoke on the ground that spreads over all targets, stepping through its shapes, and fades at the end.
void MagicDrawSmoke(void) {
    MagicBioEffect* effect = CURRENT_EFFECT;
    MATRIX* matrix;
    SVECTOR* vertex;
    SVECTOR* shape;
    s32 frame;
    s32 i;

    g_MagicSmoke.color = (((rsin((effect->frame % 5 << 12) / 5) + 0x1000) * 159) >> 13) + 0x60;
    g_MagicSmokeMatrix.m[0][0] = effect->frame * 0x2500 / 30 + 0xB00;
    g_MagicSmokeMatrix.m[1][1] = effect->frame * 0x1A00 / 30 + 0xB00;
    g_MagicSmokeMatrix.m[2][2] = effect->frame * 0x2500 / 30 + 0xB00;
    matrix = SCRATCH_MATRIX;
    frame = effect->frame;
    if (frame >= 20) {
        frame -= 20;
        if (frame >= 10) {
            effect->startFrame = EFFECT_DONE;
            return;
        }
        g_MagicSmoke.color = g_MagicSmoke.color * (10 - frame) / 10;
    }
    vertex = g_MagicSmokeVertices;
    shape = g_MagicSmokeShapes[effect->frame % SMOKE_SHAPES];
    for (i = 0; i < SMOKE_VERTICES; i++) {
        *vertex++ = *shape++;
    }
    g_MagicSmokeMatrix.t[0] = effect->pos.vx;
    g_MagicSmokeMatrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &g_MagicSmokeMatrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicSmoke, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

#include "bio_slime.c"

#include "bio_bubbles.c"

void MagicUpdateBubbles(void) {
    MagicBioEffect* effect = CURRENT_EFFECT;
    MagicBioEffect* bubbles;
    s32 frame;

    if (g_BattlePaused) {
        return;
    }
    frame = effect->frame;
    if (frame < 25) {
        if (!(frame & 1)) {
            bubbles = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBubbles)];
            BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &bubbles->pos);
            bubbles->pos.vx += rand() % 1000 - 500;
            bubbles->pos.vy += rand() % 1000 - 500;
            bubbles->pos.vz += rand() % 1000 - 500;
            bubbles->size = rand() % 4096 + 0x1000;
        }
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    effect->frame++;
}

void MagicUpdateBioga(void) {
    MagicBioEffect* effect = CURRENT_EFFECT;
    MagicBioEffect* child;
    s32 frame;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        BattleStartStageFade(0x800, 5);
        g_BattleStageTint.color.r = 0;
        g_BattleStageTint.color.g = 0x50;
        g_BattleStageTint.color.b = 0;
    }
    if ((frame = effect->frame - 5) == 0) {
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(g_MagicTargets), 0x52);
    }
    if (frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSmoke)];
        child->pos = g_MagicCenter;
    }
    if (frame >= 0 && frame < 15 && !(frame & 1)) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSlime)];
        child->pos.vx = g_MagicCenter.vx + (rand() % 4000 - 2000);
        child->pos.vy = 0;
        child->pos.vz = g_MagicCenter.vz + (rand() % 4000 - 2000);
        child->size = rand() % 6912 + 0x1500;
        child->speed = rand() % 50 + 50;
    }
    if (frame == 0) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_MagicTargets >> i) & 1) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateBubbles)];
                child->target = i;
            }
        }
    }
    if (frame == 20) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_MagicTargets >> i) & 1) {
                BattleQueueTargetImpact(i);
            }
        }
    }
    if (frame == 30) {
        BattleStartStageFade(0, 5);
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}
