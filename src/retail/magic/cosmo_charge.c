//! PSYQ=3.3 CC1=2.6.3
#include "cosmo.h"

#define CHARGE_FRAMES 150
#define SHRINK_FRAME 120 // of the orb
#define SPARKS_FRAMES 120
#define RINGS_FRAMES 120
#define STREAK_START 20
#define STREAK_END 110
#define STREAK_DISTANCE 4000
#define SPARK_CIRCLES 3
#define SPARKS 16 // in a circle
#define RINGS 3

// The orb that grows while streaks fly into it from all sides, and shrinks again at the end.
void MagicDrawCharge(void) {
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    SVECTOR from;
    SVECTOR rotation;
    s32 flag;
    MagicCosmoEffect* effect = CURRENT_EFFECT;
    MagicCosmoEffect* child;

    scale.vx = scale.vy = scale.vz = g_MagicOrbScale;
    RotMatrixYXZ(&g_MagicOrbRotation, &matrix);
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicOrb.model = g_MagicOrbModel;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicOrb, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicOrb.model = g_MagicOrbGlowModel;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicOrb, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    BattleSetBillboardMatrix(&effect->pos, g_MagicOrbScale, 0);
    g_MagicOrbHalo.frameIndex = effect->frame % 2;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicOrbHalo, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame >= STREAK_START && effect->frame < STREAK_END) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawStreak)];
            from.vx = 0;
            from.vy = 0;
            from.vz = STREAK_DISTANCE;
            rotation.vx = rand() % 4096;
            rotation.vy = rand() % 4096;
            rotation.vz = 0;
            RotMatrixYXZ(&rotation, &matrix);
            matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&from, &from, &flag);
            child->pos.vx = effect->pos.vx + from.vx;
            child->pos.vy = effect->pos.vy + from.vy;
            child->pos.vz = effect->pos.vz + from.vz;
            child->velocity.vx = -from.vx / STREAK_STEPS;
            child->velocity.vy = -from.vy / STREAK_STEPS;
            child->velocity.vz = -from.vz / STREAK_STEPS;
        }
        if (effect->frame < SHRINK_FRAME) {
            g_MagicOrbScale += 64;
        } else {
            g_MagicOrbScale -= 256;
        }
        if (++effect->frame == CHARGE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Three circles of sparks around the orb, a third of a turn apart, that widen first and then close in on it.
void MagicDrawSparks(void) {
    MATRIX matrix;
    MATRIX view; // unused: left over, MagicDrawRock in cosmo_rock.c keeps the matrix with the camera in it
    VECTOR scale;
    SVECTOR pos;
    SVECTOR rotation;
    s32 flag;
    MagicCosmoEffect* effect = CURRENT_EFFECT;
    s16 i;
    s16 j;
    s16 turn;

    scale.vx = scale.vy = scale.vz = g_MagicSparkScale;
    turn = effect->frame * 128;
    for (i = 0; i < SPARK_CIRCLES; i++) {
        for (j = 0; j < SPARKS; j++) {
            pos.vx = (rcos(j * (4096 / SPARKS) + turn) * 600) >> 12;
            pos.vy = (rsin(j * (4096 / SPARKS) + turn) * 600) >> 12;
            pos.vz = 0;
            rotation.vx = effect->frame * 64;
            rotation.vy = i * (4096 / SPARK_CIRCLES);
            rotation.vz = 0;
            RotMatrix(&rotation, &matrix);
            ScaleMatrix(&matrix, &scale);
            matrix.t[0] = effect->pos.vx;
            matrix.t[1] = effect->pos.vy;
            matrix.t[2] = effect->pos.vz;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&pos, &pos, &flag);
            BattleSetBillboardMatrix(&pos, 0x1000, 0);
            g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSpark, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
        }
    }
    if (!g_BattlePaused) {
        if (effect->frame < 40) {
            g_MagicSparkScale += 128;
        } else {
            g_MagicSparkScale -= 72;
        }
        if (++effect->frame == SPARKS_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Three rings that spin on one axis and close in on the orb.
void MagicDrawRings(void) {
    MATRIX spin;
    MATRIX matrix;
    MATRIX view;
    VECTOR scale;
    SVECTOR pos;
    SVECTOR unused; // the original reserves this space
    SVECTOR rotation;
    s32 flag;
    MagicCosmoEffect* effect = CURRENT_EFFECT;
    s16 i;

    SetFarColor(0, 0, 0);
    g_MagicRing.color = 0x1000 - g_MagicRingLevel * 256;
    for (i = 0; i < RINGS; i++) {
        scale.vx = scale.vy = scale.vz = 0x1000 - effect->frame * 40;
        pos.vx = 0;
        pos.vy = 0;
        pos.vz = (i - 1) * 800;
        rotation.vz = 0;
        rotation.vy = effect->frame * 16 + 1024;
        rotation.vx = effect->frame * 16;
        RotMatrixYXZ(&rotation, &matrix);
        ScaleMatrix(&matrix, &scale);
        matrix.t[0] = effect->pos.vx;
        matrix.t[1] = effect->pos.vy;
        matrix.t[2] = effect->pos.vz;
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        RotTransSV(&pos, &pos, &flag);
        g_MagicRingSpin.vy = effect->frame * (i * 16 + 48);
        RotMatrix(&g_MagicRingSpin, &spin);
        rotation.vz = 0;
        rotation.vy = effect->frame * 16 + 1024;
        rotation.vx = effect->frame * 16;
        RotMatrixYXZ(&rotation, &matrix);
        MulMatrix0(&matrix, &spin, &matrix);
        scale.vx = scale.vy = scale.vz = 0x7F00 - effect->frame * 270;
        ScaleMatrix(&matrix, &scale);
        if (i != 1) {
            ScaleMatrix(&matrix, &g_MagicRingOuterScale);
        }
        matrix.t[0] = pos.vx;
        matrix.t[1] = pos.vy;
        matrix.t[2] = pos.vz;
        CompMatrix(&g_BattleWorldView.m, &matrix, &view);
        SetRotMatrix(&view);
        SetTransMatrix(&view);
        g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicRing, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    }
    if (!g_BattlePaused) {
        if (effect->frame < 16) {
            g_MagicRingLevel++;
        }
        if (++effect->frame == RINGS_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
