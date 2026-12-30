//! PSYQ=3.3 CC1=2.6.3
#include "lamu.h"
#include "summon_camera.h"

// What the functions keep in the scratchpad.
typedef union {
    MATRIX matrix;
    struct {
        SVECTOR pos;
        VECTOR placed; // the same point in the battle
    } point;
    struct {
        MATRIX matrix;
        SVECTOR rotation;
        VECTOR scale;
    } stone;
    struct {
        MATRIX matrix;
        SVECTOR pos;
        VECTOR placed;
    } ground;
    struct {
        SVECTOR pos;
        s32 middle; // on the screen
        s32 edge;
    } disc;
    struct {
        MATRIX matrix;
        VECTOR scale;
        SVECTOR pos;
    } bolt;
} LamuWork;

#define WORK ((LamuWork*)PSX_SCRATCHPAD(0x000))

// Phases of the attack, in frames. MagicUpdateAttack walks through them.
#define DARKEN_LENGTH 4
#define FIRST_ARC_LENGTH 15
#define PAUSE_LENGTH 5
#define ARCS_LENGTH 10
#define QUAKE_LENGTH 10 // the rock grows; the shaking gets weaker in two steps
#define WEAK_QUAKE_LENGTH 45
#define END_QUAKE_LENGTH 15
#define SUMMON_LENGTH 50
#define RAISE_STAFF_LENGTH 30
#define DISCHARGE_LENGTH 10
#define BOLTS_LENGTH 15
#define TARGETS_SHAKE_LENGTH 30
#define HIT_LENGTH 20

#define ARC_SPAWN_FRAMES 157
#define SPARK_FRAMES 5
#define DISCHARGE_GROW_FRAMES 10
#define DISCHARGE_FADE_FRAMES 5
#define BOLT_GROW_FRAMES 2
#define BOLT_STAY_FRAMES 38
#define BOLT_FADE_FRAMES 5
#define HIT_FADE_FRAMES 20

#define GROUND_VERTEX_COUNT 136
#define DISC_SEGMENTS 16
#define DISC_RADIUS 1600

extern s32 g_LamuGroundModel[];
#undef g_MagicGroundVertices
#define g_MagicGroundVertices ((SVECTOR*)(g_LamuGroundModel + 1)) // those in the model
SVECTOR g_MagicGroundSteps[GROUND_VERTEX_COUNT];

void MagicShakeCamera(void) {
    MagicLamuEffect* effect = CURRENT_EFFECT;

    if (effect->frame & 1) {
        g_BattleCameraPos.vx += effect->startFrame;
        g_BattleCameraTarget.vx += effect->startFrame;
    } else {
        g_BattleCameraPos.vx -= effect->startFrame;
        g_BattleCameraTarget.vx -= effect->startFrame;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// At the end g_MagicShake keeps the slot, unlike g_MagicTargetShake: a bug, but the camera shakes only once.
void MagicSetShake(s32 distance) {
    if (distance) {
        if (g_MagicShake == NULL) {
            g_MagicShake = &g_BattleEffectSlots[BattleEffectRegister(MagicShakeCamera)];
        }
        g_MagicShake->startFrame = distance;
    } else if (g_MagicShake != NULL) {
        g_MagicShake->startFrame = EFFECT_DONE;
    }
}

void MagicDrawGlint(void) {
    MagicLamuEffect* effect = CURRENT_EFFECT;

    effect->pos.vy = g_MagicSource->vy;
    g_MagicGlint.u = effect->frame * 32;
    BattleSetBillboardMatrix(&effect->pos, 0x4000, -128);
    g_BattlePrim = BattleEffectSpriteAdd(&g_MagicGlint, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        if (++effect->frame >= 8) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawArc(void) {
    MagicLamuEffect* effect = CURRENT_EFFECT;

    RotMatrixYXZ(&effect->velocity, &WORK->matrix);
    WORK->matrix.t[0] = g_MagicSource->vx;
    WORK->matrix.t[1] = g_MagicSource->vy;
    WORK->matrix.t[2] = g_MagicSource->vz;
    CompMatrix(&g_MagicScene, &WORK->matrix, &WORK->matrix);
    CompMatrix(&g_BattleWorldView.m, &WORK->matrix, &WORK->matrix);
    BattleMatrixBillboardY(&WORK->matrix);
    ScaleMatrix(&WORK->matrix, &g_MagicArcScale);
    SetRotMatrix(&WORK->matrix);
    SetTransMatrix(&WORK->matrix);
    g_MagicArc.frameIndex = 3 - (effect->frame & 3);
    g_BattlePrim = MagicAddArc(&g_MagicArc, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        if (--effect->frame == 0) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// A glint somewhere around the place where the lightning comes from. A macro: an inline function gives other code.
#define SPAWN_GLINT(glint, pos, placed, flag)                                                                          \
    glint = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawGlint)];                                                \
    pos->vx = g_MagicSource->vx + rand() % 100 - 50;                                                                   \
    pos->vy = g_MagicSource->vy;                                                                                       \
    pos->vz = g_MagicSource->vz + rand() % 100 - 50;                                                                   \
    SetRotMatrix(&g_MagicScene);                                                                                       \
    SetTransMatrix(&g_MagicScene);                                                                                     \
    RotTrans(pos, placed, &flag);                                                                                      \
    glint->pos.vx = placed->vx;                                                                                        \
    glint->pos.vy = placed->vy;                                                                                        \
    glint->pos.vz = placed->vz

// An arc in every frame, tilted at random by up to 45 degrees about two axes, and a glint near by every fourth frame.
void MagicSpawnArcs(void) {
    MagicLamuEffect* effect = CURRENT_EFFECT;
    MagicLamuEffect* child;
    SVECTOR* pos = &WORK->point.pos;
    VECTOR* placed = &WORK->point.placed;
    s32 flag;

    if (g_BattlePaused) {
        return;
    }
    child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawArc)];
    child->pos.vx = child->pos.vy = child->pos.vz = 0;
    child->velocity.vx = (rand() & 0x3FF) - 0x200;
    child->velocity.vy = 0;
    child->velocity.vz = (rand() & 0x3FF) - 0x200;
    child->frame = 3;
    if ((effect->frame & 3) == 0) {
        SPAWN_GLINT(child, pos, placed, flag);
    }
    if (++effect->frame >= ARC_SPAWN_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicDrawStone(void) {
    MagicLamuEffect* effect = CURRENT_EFFECT;
    MATRIX* matrix = &WORK->matrix;
    SVECTOR* rotation = &WORK->stone.rotation;
    VECTOR* scale = &WORK->stone.scale;
    s32 frame = effect->frame;

    if (frame < 8) {
        g_MagicStone.flags = MODEL_DEPTH_CUE;
        g_MagicStone.color = 0;
    } else if ((frame -= 8) < 4) {
        g_MagicStone.flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
        g_MagicStone.color = frame << 10;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    rotation->vx = effect->rotation.r * 16;
    rotation->vy = effect->rotation.g * 16;
    rotation->vz = effect->rotation.b * 16;
    RotMatrixYXZ(rotation, matrix);
    scale->vx = scale->vy = scale->vz = effect->size;
    ScaleMatrix(matrix, scale);
    matrix->t[0] = effect->pos.vx;
    matrix->t[1] = effect->pos.vy;
    matrix->t[2] = effect->pos.vz;
    CompMatrix(&g_MagicScene, matrix, matrix);
    CompMatrix(&g_BattleWorldView.m, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    g_BattlePrim = BattleModelAddPrims(&g_MagicStone, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->rotation.r += effect->spin.r;
        effect->rotation.g += effect->spin.g;
        effect->rotation.b += effect->spin.b;
    }
}

void MagicDrawDust(void) {
    MagicLamuEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, effect->size, -1000);
    g_MagicDust.frameIndex = effect->frame;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicDust, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame >= (u8)g_MagicDustFrames.frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicGetSteps(SVECTOR* from, SVECTOR* to, SVECTOR* steps, s32 frames) {
    s32 i;

    for (i = 0; i < GROUND_VERTEX_COUNT; from++, to++, i++, steps++) {
        steps->vx = (to->vx - from->vx) / frames;
        steps->vy = (to->vy - from->vy) / frames;
        steps->vz = (to->vz - from->vz) / frames;
    }
}

void MagicAddSteps(SVECTOR* vertices, SVECTOR* steps) {
    s32 i;

    for (i = 0; i < GROUND_VERTEX_COUNT; vertices++, steps++, i++) {
        vertices->vx += steps->vx;
        vertices->vy += steps->vy;
        vertices->vz += steps->vz;
    }
}

// The ground grows to a tall rock and throws up stones. startFrame counts the steps; those without a time are skipped,
// so the second shape is never used.
void MagicUpdateGround(void) {
    MagicLamuEffect* effect = CURRENT_EFFECT;
    MagicLamuEffect* child;
    SVECTOR* pos = &WORK->ground.pos;
    VECTOR* placed = &WORK->ground.placed;
    SVECTOR* vertex;
    s32 flag;
    s32 n; // speed of a stone, or the angle of a dust cloud
    s32 i;

    CompMatrix(&g_MagicScene, &g_MagicGroundMatrix, &WORK->matrix);
    CompMatrix(&g_BattleWorldView.m, &WORK->matrix, &WORK->matrix);
    SetRotMatrix(&WORK->matrix);
    SetTransMatrix(&WORK->matrix);
    g_BattlePrim = BattleModelAddPrims(&g_MagicGround, g_CurrentDb->ot, 12, g_BattlePrim);
    if (g_BattlePaused) {
        return;
    }
    while (effect->frame == 0) {
        if (effect->startFrame == GROUND_STEP_COUNT) {
            effect->startFrame = EFFECT_DONE;
            return;
        }
        effect->frame = g_MagicGroundTimes[effect->startFrame];
        if (effect->frame != 0 && !(effect->startFrame & 1)) {
            MagicGetSteps(g_MagicGroundVertices, g_MagicGroundShapes[effect->startFrame >> 1], g_MagicGroundSteps,
                          g_MagicGroundTimes[effect->startFrame]);
        }
        effect->startFrame++;
    }
    if (effect->startFrame & 1) {
        MagicAddSteps(g_MagicGroundVertices, g_MagicGroundSteps);
    }
    effect->frame--;
    if (effect->startFrame < GROUND_STEP_COUNT) {
        for (i = 0; i < 3; i++) {
            vertex = &g_MagicGroundVertices[rand() % GROUND_VERTEX_COUNT];
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawStone)];
            child->pos.vx = vertex->vx;
            child->pos.vy = vertex->vy;
            child->pos.vz = vertex->vz;
            n = rand() % 256;
            child->velocity.vx = (vertex->vx * n) >> 12;
            child->velocity.vy = -(rand() % 100 + 200);
            child->velocity.vz = (vertex->vz * n) >> 12;
            child->spin.r = (rand() & 15) - 8;
            child->spin.g = (rand() & 15) - 8;
            child->spin.b = (rand() & 15) - 8;
            child->size = rand() % 4096 + 4096;
        }
        SetRotMatrix(&g_MagicScene);
        SetTransMatrix(&g_MagicScene);
        for (i = 0; i < 3; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDust)];
            n = rand() & 0xFFF;
            pos->vx = (rsin(n) * 2500) >> 12;
            pos->vy = 0;
            pos->vz = (rcos(n) * 2500) >> 12;
            RotTrans(pos, placed, &flag);
            child->pos.vx = placed->vx;
            child->pos.vy = placed->vy;
            child->pos.vz = placed->vz;
            child->size = rand() % 0x3000 + 0x1000;
        }
    }
}

// A disc that fades from the colour in the middle to nothing.
void MagicAddDisc(s32 color) {
    SVECTOR* pos = &WORK->disc.pos;
    s32* middle = &WORK->disc.middle;
    s32* edge = &WORK->disc.edge;
    POLY_G3* poly;
    s32 p;
    s32 flag;
    s32 angle = 0;
    s32 i;

    pos->vx = 0;
    pos->vy = 0;
    pos->vz = 0;
    RotTransPers(pos, middle, &p, &flag);
    pos->vy = DISC_RADIUS;
    RotTransPers(pos, edge, &p, &flag);
    poly = g_BattlePrim;
    for (i = 0; i < DISC_SEGMENTS; i++, poly++) {
        angle += 0x1000 / DISC_SEGMENTS;
        setlen(poly, 6);
        PRIM_WORD(poly->r0) = color;
        PRIM_WORD(poly->r1) = PRIM_WORD(poly->r2) = 0;
        PRIM_WORD(poly->x0) = *middle;
        PRIM_WORD(poly->x1) = *edge;
        pos->vx = (rsin(angle) * DISC_RADIUS) >> 12;
        pos->vy = (rcos(angle) * DISC_RADIUS) >> 12;
        RotTransPers(pos, edge, &p, &flag);
        PRIM_WORD(poly->x2) = *edge;
        AddPrim(&g_CurrentDb->otFront[1], poly);
    }
    g_BattlePrim = poly;
}

// Sparks at the tip of the staff, only the first five pictures.
void MagicDrawSpark(void) {
    MagicLamuEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 size;

    if (frame < SPARK_FRAMES) {
        size = (frame << 11) / SPARK_FRAMES;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    BattleSetBillboardMatrix(&effect->pos, (s16)size, 0);
    g_MagicSpark.frameIndex = effect->frame % (u8)g_MagicSparkFrames.frameCount;
    // The original passes otFront, but the function puts the picture into the first list of ot.
    g_BattlePrim = MagicAddSpark(&g_MagicSpark, &g_CurrentDb->otFront[1], 0, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// The discharge of the staff fills the screen.
void MagicDrawDischarge(void) {
    MagicLamuEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 size;
    s32 color;
    s32 red;
    s32 green;

    if (frame < DISCHARGE_GROW_FRAMES) {
        color = G3_CODE_TRANS | 0xFFFF; // yellow
        size = (frame << 11) / 5;
    } else if ((frame -= DISCHARGE_GROW_FRAMES) < DISCHARGE_FADE_FRAMES) {
        size = 0x2000;
        color = frame * -255 / DISCHARGE_FADE_FRAMES + 255;
        green = color << 8;
        red = color | G3_CODE_TRANS;
        color = green | red;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    BattleSetBillboardMatrix(&effect->pos, (s16)size, 0);
    MagicAddDisc(color);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// A bolt from the tip of the staff that turns about the vertical axis, with a glint at its far end.
void MagicDrawBolt(void) {
    MagicLamuEffect* effect = CURRENT_EFFECT;
    MATRIX* matrix = &WORK->matrix;
    VECTOR* scale = &WORK->bolt.scale;
    SVECTOR* pos = &WORK->bolt.pos;
    s32 frame = effect->frame;
    s32 flag;

    if (frame < BOLT_GROW_FRAMES) {
        scale->vx = scale->vy = scale->vz = frame * 0x3800;
        g_MagicBolt.color.r = g_MagicBolt.color.g = g_MagicBolt.color.b = 128;
    } else if ((frame -= BOLT_GROW_FRAMES) < BOLT_STAY_FRAMES) {
        scale->vx = scale->vy = scale->vz = 0x7000;
        g_MagicBolt.color.r = g_MagicBolt.color.g = g_MagicBolt.color.b = 128;
    } else if ((frame -= BOLT_STAY_FRAMES) < BOLT_FADE_FRAMES) {
        scale->vx = scale->vy = scale->vz = 0x7000;
        g_MagicBolt.color.r = g_MagicBolt.color.g = g_MagicBolt.color.b = frame * -128 / BOLT_FADE_FRAMES + 128;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    RotMatrixYXZ(&effect->velocity, matrix);
    matrix->t[0] = g_MagicSource->vx;
    matrix->t[1] = g_MagicSource->vy;
    matrix->t[2] = g_MagicSource->vz;
    CompMatrix(&g_MagicScene, matrix, matrix);
    CompMatrix(&g_BattleWorldView.m, matrix, matrix);
    BattleMatrixBillboardY(matrix);
    ScaleMatrix(matrix, scale);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    if ((g_MagicBolt.frameIndex = effect->frame & 7) < 4) {
        g_MagicBolt.frames = &g_MagicBoltFramesA;
    } else {
        g_MagicBolt.frames = &g_MagicBoltFramesB;
        g_MagicBolt.frameIndex -= 4;
    }
    g_BattlePrim = MagicAddArc(&g_MagicBolt, g_CurrentDb->ot, 12, g_BattlePrim);
    pos->vx = 0;
    pos->vy = -0x7C0; // 248 texels of MagicAddArc: the end of the pictures
    pos->vz = 0;
    RotTrans(pos, (VECTOR*)g_MagicHaloMatrix.t, &flag);
    SetRotMatrix(&g_MagicHaloMatrix);
    SetTransMatrix(&g_MagicHaloMatrix);
    g_BattlePrim = BattleEffectSpriteAdd(&g_MagicHalo, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->velocity.vy += 80;
        effect->frame++;
    }
}

void MagicSpawnBolts(void) {
    MagicLamuEffect* effect = CURRENT_EFFECT;
    MagicLamuEffect* child;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    for (i = 0; i < 8; i++) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBolt)];
        child->pos.vx = child->pos.vy = child->pos.vz = 0;
        child->velocity.vx = rand() % 432 - 0x600;
        child->velocity.vy = i * 512 + rand() % 256;
        child->velocity.vz = 0;
    }
    effect->startFrame = EFFECT_DONE;
}

void MagicDrawHit(void) {
    MagicLamuEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;

    if (frame < 0) {
        // dead branch in the original: frame starts at 0 and only increments
        g_MagicHit.color.r = g_MagicHit.color.g = g_MagicHit.color.b = 128;
    } else if (frame < HIT_FADE_FRAMES) {
        g_MagicHit.color.r = g_MagicHit.color.g = g_MagicHit.color.b = frame * -128 / HIT_FADE_FRAMES + 128;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    BattleSetBillboardMatrix(&effect->pos, 0x4000, -500);
    g_MagicHit.frameIndex = effect->frame % (u8)g_MagicSparkFrames.frameCount;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicHit, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicDrawFlash(void) {
    MagicLamuEffect* effect = CURRENT_EFFECT;

    g_MagicFlashMatrix.m[0][0] = g_MagicFlashMatrix.m[1][1] = effect->size;
    g_MagicFlashMatrix.t[0] = effect->pos.vx;
    g_MagicFlashMatrix.t[1] = effect->pos.vy;
    g_MagicFlashMatrix.t[2] = effect->pos.vz;
    SetRotMatrix(&g_MagicFlashMatrix);
    SetTransMatrix(&g_MagicFlashMatrix);
    g_MagicFlash.frameIndex = effect->frame;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicFlash, &g_CurrentDb->otFront[1], 0, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame >= (u8)g_MagicFlashFrames.frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Flashes right in front of the camera.
void MagicSpawnFlashes(void) {
    MagicLamuEffect* effect = CURRENT_EFFECT;
    MagicLamuEffect* child;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    for (i = 0; i < 2; i++) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlash)];
        child->pos.vx = rand() % 2560 - 1280;
        child->pos.vy = rand() % 1920 - 960;
        child->pos.vz = 0x1000;
        child->size = rand() % 3072 + 1024;
    }
    if (++effect->frame >= 45) {
        effect->startFrame = EFFECT_DONE;
    }
}

// Finds the tip of the summon's staff in the scene.
void MagicFollowStaff(void) {
    VECTOR pos;
    MATRIX matrix;
    s32 flag;

    BattleComputeRelativeMatrix(&g_BattleWorldView.m, &g_BattleModels[EFFECT_MODEL_SLOT].bones[STAFF_BONE].m, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTrans(&g_MagicStaffTip, &pos, &flag);
    pos.vx -= g_MagicScene.t[0];
    pos.vy -= g_MagicScene.t[1];
    pos.vz -= g_MagicScene.t[2];
    TransposeMatrix(&g_MagicScene, &matrix);
    ApplyMatrixLV(&matrix, &pos, &pos);
    g_MagicStaff.vx = pos.vx;
    g_MagicStaff.vy = pos.vy;
    g_MagicStaff.vz = pos.vz;
}

void MagicShakeTargets(void) {
    MagicLamuEffect* effect = CURRENT_EFFECT;
    s32 i;

    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        if ((g_MagicTargets >> i) & 1) {
            if (effect->frame & 1) {
                g_BattleModels[i].rootTrans.vx += effect->startFrame;
            } else {
                g_BattleModels[i].rootTrans.vx -= effect->startFrame;
            }
        }
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicSetTargetShake(s32 distance) {
    if (distance) {
        if (g_MagicTargetShake == NULL) {
            g_MagicTargetShake = &g_BattleEffectSlots[BattleEffectRegister(MagicShakeTargets)];
        }
        g_MagicTargetShake->startFrame = distance;
    } else if (g_MagicTargetShake != NULL) {
        g_MagicTargetShake->startFrame = EFFECT_DONE;
        g_MagicTargetShake = NULL;
    }
}

void MagicUpdateAttack(void) {
    MagicLamuEffect* effect = CURRENT_EFFECT;
    MagicLamuEffect* child;
    BattleEvent* event;
    SVECTOR* pos;
    VECTOR* placed;
    s32 flag;
    s32 frame;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    pos = &WORK->point.pos;
    placed = &WORK->point.placed;
    frame = effect->frame;
    if (frame < DARKEN_LENGTH) {
        if (frame == 0) {
            BattleStartStageFade(0x800, DARKEN_LENGTH);
            g_BattleStageTint.color.r = 0;
            g_BattleStageTint.color.g = 0;
            g_BattleStageTint.color.b = 0;
        }
    } else if ((frame -= DARKEN_LENGTH) < FIRST_ARC_LENGTH) {
        if (frame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawArc)];
            child->frame = FIRST_ARC_LENGTH;
            child->pos.vx = child->pos.vy = child->pos.vz = 0;
            child->velocity.vx = child->velocity.vy = child->velocity.vz = 0;
            BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x13A, 0x13B, 0x13C);
        }
        if ((frame & 3) == 0) {
            SPAWN_GLINT(child, pos, placed, flag);
        }
    } else if ((frame -= FIRST_ARC_LENGTH) < PAUSE_LENGTH) {
        // wait
    } else if ((frame -= PAUSE_LENGTH) < ARCS_LENGTH) {
        if (frame == 0) {
            BattleEffectRegister(MagicSpawnArcs);
            BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x13D, 0x13E, 0x13F);
        }
    } else if ((frame -= ARCS_LENGTH) < QUAKE_LENGTH) {
        if (frame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateGround)];
            child->startFrame = 0;
            MagicSetShake(50);
        }
    } else if ((frame -= QUAKE_LENGTH) < WEAK_QUAKE_LENGTH) {
        if (frame == 0) {
            MagicSetShake(30);
        }
    } else if ((frame -= WEAK_QUAKE_LENGTH) < END_QUAKE_LENGTH) {
        if (frame == 0) {
            MagicSetShake(10);
        }
        if (frame == END_QUAKE_LENGTH - 1) {
            BattleScreenFlashIn(1);
        }
    } else if ((frame -= END_QUAKE_LENGTH) < SUMMON_LENGTH) {
        if (frame == 0) {
            MagicSetShake(0);
            BattleScreenFlashOut(10);
            event = BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_START);
            event->pos.vx = g_MagicScene.t[0];
            event->pos.vy = g_MagicSource->vy;
            event->pos.vz = g_MagicScene.t[2];
            event->u.rotY = g_MagicSceneRotation.vy ^ 0x800;
            BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x140, 0x141, 0x142);
        }
        if (frame == 10) {
            BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x143, 0x144, 0x145);
        }
    } else if ((frame -= SUMMON_LENGTH) < RAISE_STAFF_LENGTH) {
        if (frame == 0) {
            g_MagicSource = &g_MagicStaff;
        }
        MagicFollowStaff();
    } else if ((frame -= RAISE_STAFF_LENGTH) < DISCHARGE_LENGTH) {
        MagicFollowStaff();
        if (frame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSpark)];
            pos->vx = g_MagicStaff.vx;
            pos->vy = g_MagicStaff.vy;
            pos->vz = g_MagicStaff.vz;
            SetRotMatrix(&g_MagicScene);
            SetTransMatrix(&g_MagicScene);
            RotTrans(pos, placed, &flag);
            child->pos.vx = placed->vx;
            child->pos.vy = placed->vy;
            child->pos.vz = placed->vz;
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDischarge)];
            child->pos.vx = placed->vx;
            child->pos.vy = placed->vy;
            child->pos.vz = placed->vz;
            BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x146, 0x147, 0x148);
        }
    } else if ((frame -= DISCHARGE_LENGTH) < BOLTS_LENGTH) {
        if (frame == 0) {
            BattleEffectRegister(MagicSpawnBolts);
            BattleEffectRegister(MagicSpawnFlashes);
        }
    } else if ((frame -= BOLTS_LENGTH) < TARGETS_SHAKE_LENGTH) {
        if (frame == 0) {
            BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_END);
            MagicSetTargetShake(50);
        }
    } else if ((frame -= TARGETS_SHAKE_LENGTH) < HIT_LENGTH) {
        if (frame == 0) {
            MagicSetTargetShake(0);
            for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                if ((g_MagicTargets >> i) & 1) {
                    child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawHit)];
                    BattleGetPartPosition(i, FIRST_BONE(i), &child->pos);
                    BattleQueueTargetImpact(i);
                    g_BattleModels[i].rootTrans = g_MagicTargetPos[i];
                }
            }
        }
    } else {
        BattleStartStageFade(0, DARKEN_LENGTH);
        g_BattleStageHideFlags = 0;
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicStart(s32 targets, s32 caster) {
    SVECTOR* center = &WORK->point.pos;
    s32 i;

    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    g_MagicScene.t[0] = g_MagicScene.t[1] = 0;
    g_MagicTargets = targets;
    BattleEntityGetCenter(targets, center);
    if (center->vz < g_BattleModels[caster].rootTrans.vz) {
        g_MagicScene.t[2] = center->vz + 5000;
        g_MagicSceneRotation.vy = 0x800;
    } else {
        g_MagicScene.t[2] = center->vz - 5000;
        g_MagicSceneRotation.vy = 0;
    }
    RotMatrixYXZ(&g_MagicSceneRotation, &g_MagicScene);
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        if ((g_MagicTargets >> i) & 1) {
            g_MagicTargetPos[i] = g_BattleModels[i].rootTrans;
        }
    }
    BattleEffectRegister(MagicUpdateAttack);
    if (rand() & 0x100) {
        MagicSpawnCamera(g_MagicCameraScript1, &g_MagicScene, caster);
    } else {
        MagicSpawnCamera(g_MagicCameraScript2, &g_MagicScene, caster);
    }
    g_BattleStageHideFlags |= STAGE_HIDE_RAIN;
}
