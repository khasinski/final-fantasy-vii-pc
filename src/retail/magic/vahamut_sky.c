//! PSYQ=3.3 CC1=2.6.3
#include "vahamut.h"
#include "effect_prims.h"

#define SHAPE_POINTS 289
#define SKY_HEIGHT -20000
#define SHAPE_FRAMES 40 // the shape stops after 30 of them

extern s32 g_VahamutSkyModel[];
#undef g_MagicShape
#define g_MagicShape ((SVECTOR*)(g_VahamutSkyModel + 1)) // the vertices in the model of the sky
extern SVECTOR g_MagicShapeTarget[SHAPE_POINTS];
SVECTOR g_MagicShapeStep[SHAPE_POINTS];

// A bright cloud in the sky lights up and fades.
void MagicDrawCloud(void) {
    VahamutEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;

    g_MagicCloud = SCRATCH(SpriteRenderDesc, 0);
    if (frame < 4) {
        g_MagicCloud->color.r = g_MagicCloud->color.g = g_MagicCloud->color.b = frame * 32;
    } else if ((frame -= 4) < 4) {
        g_MagicCloud->color.r = g_MagicCloud->color.g = g_MagicCloud->color.b = -(frame * 128) / 4 + 128;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    // Nobody sets startFrame: it holds the number of the slot that started the cloud, which is never 0.
    g_MagicCloud->frames = effect->startFrame == 0 ? &g_MagicFirstCloudFrames : &g_MagicCloudFrames;
    g_MagicCloud->color.cd = PRIM_POLY_FT4 | PRIM_TRANS;
    g_MagicCloud->frameIndex = 0;
    BattleSetBillboardMatrix(&effect->pos, effect->scale, 0);
    g_BattlePrim = BattleSpriteAnimAdd(g_MagicCloud, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// Two clouds a frame around the place where the sky opens
void MagicSpawnClouds(void) {
    VahamutEffect* effect = CURRENT_EFFECT;
    SVECTOR* pos;
    VECTOR* world;
    s32* flag;
    VahamutEffect* cloud;
    s32 i;

    if (!g_BattlePaused) {
        pos = SCRATCH(SVECTOR, 0);
        world = SCRATCH(VECTOR, 8);
        flag = SCRATCH(s32, 0x18);
        SetRotMatrix(&g_MagicPlace);
        SetTransMatrix(&g_MagicPlace);
        for (i = 0; i < 2; i++) {
            cloud = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawCloud)];
            pos->vx = rand() % 2000 - 1000;
            pos->vy = SKY_HEIGHT;
            pos->vz = rand() % 2000 - 1000;
            RotTrans(pos, world, flag);
            cloud->pos.vx = world->vx;
            cloud->pos.vy = world->vy;
            cloud->pos.vz = world->vz;
            cloud->scale = rand() % 0x1000 + 0x1000;
        }
        if (++effect->frame >= 41) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Works out how far each point of the sky moves in one frame.
void MagicPrepareShape(void) {
    SVECTOR* shape;
    s32 i;

    for (i = 0; i < SHAPE_POINTS; i++) {
        shape = &g_MagicShape[i];
        g_MagicShapeStep[i].vx = (g_MagicShapeTarget[i].vx - shape->vx) / SHAPE_FRAMES;
        g_MagicShapeStep[i].vy = (g_MagicShapeTarget[i].vy - shape->vy) / SHAPE_FRAMES;
        g_MagicShapeStep[i].vz = (g_MagicShapeTarget[i].vz - shape->vz) / SHAPE_FRAMES;
    }
}

// Two layers that turn against each other and change their shape on the way.
void MagicDrawSky(void) {
    MATRIX* model = SCRATCH(MATRIX, 0);
    MATRIX* view = SCRATCH(MATRIX, 0x20);
    VECTOR* scale = SCRATCH(VECTOR, 0x40);
    VahamutEffect* effect = CURRENT_EFFECT;
    s32 frame;
    s32 angle;
    SVECTOR* shape;
    s32 i;

    if (effect->frame == 0) {
        MagicPrepareShape();
    }
    frame = effect->frame;
    if (frame < 10) {
        g_MagicSky.color = 0x1000;
    } else if ((frame -= 10) < 25) {
        g_MagicSky.color = -(frame << 12) / 25 + 0x1000;
    } else if ((frame -= 25) < 50) {
        g_MagicSky.color = 0;
    } else if ((frame -= 50) < 60) {
        g_MagicSky.color = (frame << 12) / 60;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    model->t[0] = 0;
    model->t[1] = SKY_HEIGHT - 100;
    model->t[2] = 0;
    angle = effect->frame * 16;
    g_MagicSkyAngle.vy = angle;
    RotMatrixYXZ(&g_MagicSkyAngle, model);
    scale->vx = scale->vy = scale->vz = 0x2000;
    ScaleMatrix(model, scale);
    CompMatrix(&g_MagicPlace, model, view);
    CompMatrix(&g_BattleWorldView.m, view, view);
    SetRotMatrix(view);
    SetTransMatrix(view);
    g_MagicSky.flags = MODEL_DEPTH_CUE | MODEL_NO_CULL;
    g_BattlePrim = BattleModelAddPrims(&g_MagicSky, OT_BACK, 0, g_BattlePrim);
    model->t[1] = SKY_HEIGHT;
    angle = -(effect->frame * 16);
    g_MagicSkyAngle.vy = angle;
    RotMatrixYXZ(&g_MagicSkyAngle, model);
    scale->vx = scale->vy = scale->vz = 0x2000;
    ScaleMatrix(model, scale);
    CompMatrix(&g_MagicView, model, view);
    SetRotMatrix(view);
    SetTransMatrix(view);
    g_MagicSky.flags = MODEL_DEPTH_CUE | MODEL_NO_CULL | MODEL_SEMI_TRANS;
    g_BattlePrim = BattleModelAddPrims(&g_MagicSky, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        frame = effect->frame;
        if (frame >= 35 && (frame -= 35) < 30) {
            for (i = 0; i < SHAPE_POINTS; i++) {
                shape = &g_MagicShape[i];
                shape->vx += g_MagicShapeStep[i].vx;
                shape->vy += g_MagicShapeStep[i].vy;
                shape->vz += g_MagicShapeStep[i].vz;
            }
        }
        effect->frame++;
    }
}

// Flares up for 4 frames and fades in the next 4: in a burst and at the end of the beam.
void MagicDrawGlow(void) {
    VahamutEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 scale;

    if (frame < 4) {
        scale = frame * 0x580 + 0x200;
        g_MagicGlow.color = 0;
    } else if ((frame -= 4) < 4) {
        scale = 0x1800;
        g_MagicGlow.color = frame << 10;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    MagicSetSpriteMatrix(&effect->pos, scale * effect->scale >> 12, 0);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicGlow, &g_CurrentDb->otFront[1], 0, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicSetRotation(SVECTOR* rot, MATRIX* matrix) {
    SVECTOR angles;

    angles.vx = 0;
    angles.vy = rot->vy;
    angles.vz = 0;
    RotMatrixYXZ(&angles, matrix);
    RotMatrixX(rot->vx, matrix);
    RotMatrixZ(rot->vz, matrix);
}

// The ring around a burst: spreads more and more slowly and fades in the last 5 frames.
void MagicDrawRing(void) {
    MATRIX* matrix = SCRATCH_MATRIX;
    VECTOR* scale = SCRATCH_SCALE;
    VahamutEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;

    if (frame < 10) {
        g_MagicRing.color = 0;
    } else if ((frame -= 10) < 5) {
        g_MagicRing.color = (frame << 12) / 5;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    scale->vx = scale->vy = scale->vz = effect->scale;
    MagicSetRotation(&effect->rot, matrix);
    matrix->t[0] = effect->pos.vx;
    matrix->t[1] = effect->pos.vy;
    matrix->t[2] = effect->pos.vz;
    ScaleMatrix(matrix, scale);
    CompMatrix(&g_MagicPlace, matrix, matrix);
    CompMatrix(&g_BattleWorldView.m, matrix, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicRing, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->scale += effect->growth;
        effect->growth = effect->growth * 15 >> 4;
        effect->frame++;
    }
}

// The sphere of a burst: grows more and more slowly, turns from orange to its own colours and then fades.
void MagicDrawBurstSphere(void) {
    VahamutEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;

    if (frame < 15) {
        SetFarColor(255, 128, 0);
        g_MagicBurstSphere.color = -(frame << 12) / 15 + 0x1000;
    } else if ((frame -= 15) < 10) {
        SetFarColor(0, 0, 0);
        g_MagicBurstSphere.color = (frame << 12) / 10;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    MagicSetRotation(&effect->rot, &g_MagicBurstSphereWork->matrix);
    g_MagicBurstSphereWork->matrix.t[0] = effect->pos.vx;
    g_MagicBurstSphereWork->matrix.t[1] = effect->pos.vy;
    g_MagicBurstSphereWork->matrix.t[2] = effect->pos.vz;
    g_MagicBurstSphereWork->scale.vx = g_MagicBurstSphereWork->scale.vy = g_MagicBurstSphereWork->scale.vz =
        effect->scale;
    ScaleMatrix(&g_MagicBurstSphereWork->matrix, &g_MagicBurstSphereWork->scale);
    CompMatrix(&g_MagicView, &g_MagicBurstSphereWork->matrix, &g_MagicBurstSphereWork->matrix);
    SetRotMatrix(&g_MagicBurstSphereWork->matrix);
    SetTransMatrix(&g_MagicBurstSphereWork->matrix);
    g_BattlePrim = BattleModelAddPrims(&g_MagicBurstSphere, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->scale += effect->growth;
        effect->growth = effect->growth * 15 >> 4;
        effect->frame++;
        effect->rot.vy += 64;
    }
}

void MagicDrawBlast(void) {
    VahamutEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, effect->scale, -256);
    g_MagicBlast.frames = g_MagicBlastFrames[effect->frame];
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicBlast, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        if (++effect->frame >= 16) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Two blasts in each of 15 frames, somewhere where the beam hits the ground.
void MagicSpawnBlasts(void) {
    VahamutEffect* effect = CURRENT_EFFECT;
    VahamutEffect* blast;
    SVECTOR* pos;
    VECTOR* world;
    s32* flag;
    s32 rate; // in 1/256 blasts

    if (!g_BattlePaused) {
        pos = SCRATCH(SVECTOR, 0);
        world = SCRATCH(VECTOR, 8);
        flag = SCRATCH(s32, 0x18);
        SetRotMatrix(&g_MagicPlace);
        SetTransMatrix(&g_MagicPlace);
        rate = 2 * ONE_PIECE;
        ADD_FRACTION(rate, effect->frame);
        while (rate >= ONE_PIECE) {
            blast = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBlast)];
            pos->vx = rand() % 8000 - 4000;
            pos->vy = rand() % 4000 - 4000;
            pos->vz = rand() % 10000 + 5000;
            RotTrans(pos, world, flag);
            blast->pos.vx = world->vx;
            blast->pos.vy = world->vy;
            blast->pos.vz = world->vz;
            blast->scale = rand() % 0x3800 + 0x3000;
            rate -= ONE_PIECE;
        }
        if (++effect->frame >= 15) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
