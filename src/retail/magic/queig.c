//! PSYQ=3.3 CC1=2.6.3
#include "dispatch.h"
#include "queig.h"
#include "draw_model.h"
#include "effect_data.h"

#define RAY_RADIUS 2500 // of the models, about: `radius` of a ray is their scale
#define RAY_GROW_FRAMES 7

// A flash on the ground, for a single frame.
void MagicDrawFlash(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale; // unused: left over, MagicDrawFlash in queir.c scales its flash by it
    SVECTOR corners[4];
    s32 p;
    s32 flag;
    MagicQuake3Effect* effect = CURRENT_EFFECT;
    POLY_FT4* poly;
    s32 otz;

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    corners[0].vx = -0xA00;
    corners[0].vy = 0;
    corners[0].vz = 0xA00;
    corners[1].vx = 0xA00;
    corners[1].vy = 0;
    corners[1].vz = 0xA00;
    corners[2].vx = -0xA00;
    corners[2].vy = 0;
    corners[2].vz = -0xA00;
    corners[3].vx = 0xA00;
    corners[3].vy = 0;
    corners[3].vz = -0xA00;
    poly = g_MagicPrimBuffer;
    otz = RotAverage4(&corners[0], &corners[1], &corners[2], &corners[3], (s32*)&poly->x0, (s32*)&poly->x1,
                      (s32*)&poly->x2, (s32*)&poly->x3, &p, &flag);
    setPolyFT4(poly);
    PRIM_WORD(poly->r0) = FT4_GREY_TRANS;
    poly->tpage = PAGE(1, 832, 0);
    poly->clut = PALETTE(10);
    PRIM_HALF(poly->u0) = UV(0, 128);
    PRIM_HALF(poly->u1) = UV(128, 128);
    PRIM_HALF(poly->u2) = UV(0, 255);
    PRIM_HALF(poly->u3) = UV(128, 255);
    addPrim(&g_CurrentDb->ot[otz >> 2], poly);
    g_MagicPrimBuffer = ++poly;
    effect->startFrame = EFFECT_DONE;
}

// A vertical ray that circles the target. It widens and narrows again.
void MagicDrawRay(void) {
    SVECTOR rotation;
    SVECTOR front; // unused: left over, MagicDrawDisc in mytyg.c moves its model forward by it
    MATRIX matrix;
    VECTOR scale;
    MagicQuake3Effect* effect = CURRENT_EFFECT;
    s32 width;

    rotation.vx = 0;
    rotation.vy = effect->angle + effect->turn;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    if (effect->frame < RAY_GROW_FRAMES) {
        width = effect->radius - effect->rise * (RAY_GROW_FRAMES - effect->frame);
    } else if (effect->frame < 9) {
        width = effect->radius;
    } else {
        width = effect->radius - effect->rise * (effect->frame - 9);
    }
    scale.vx = width;
    scale.vy = 0x1000;
    scale.vz = effect->radius;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicRayModels[effect->growth], MODEL_SEMI_TRANS, 0x80, BLEND_ADD, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 16) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->angle -= 0x40;
        effect->frame++;
    }
}

void MagicUpdateBreakAll(void) {
    MagicQuake3Effect* effect;
    MagicQuake3Effect* child;
    MagicQuake3Effect* wave;

    if (!g_BattlePaused) {
        effect = CURRENT_EFFECT;
        switch (effect->step) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
            if (effect->frame >= g_MagicRayFramesAll[effect->step]) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRay)];
                child->step = 0;
                child->pos = effect->pos;
                child->angle = 0;
                child->turn = g_MagicRayAnglesAll[effect->step];
                child->radius = (((effect->radius * g_MagicRaySizesAll[effect->step]) >> 12) << 12) / RAY_RADIUS;
                child->growth = effect->step & 3;
                child->rise = child->radius / RAY_GROW_FRAMES;
                effect->step++;
            }
            break;
        default:
            effect->startFrame = EFFECT_DONE;
            break;
        }
        switch (effect->flash) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            if (effect->frame >= g_MagicFlashFrames[effect->flash]) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlash)];
                child->pos.vx = effect->pos.vx + g_MagicFlashX[effect->flash];
                child->pos.vy = 0;
                child->pos.vz = effect->pos.vz + g_MagicFlashZ[effect->flash];
                effect->flash++;
            }
            break;
        }
        if (effect->frame == 12) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRockAll)];
            child->pos = effect->pos;
            child->radius = 0;
            child->growth = effect->radius / GROW_FRAMES;
            child->height = 0;
            child->rise = 0x400;
            MagicSetRockChange(g_MagicRockStart, g_MagicRockEnd, g_MagicRockChange);
            wave = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawWave)];
            wave->pos = effect->pos;
            wave->radius = child->growth;
            wave->growth = child->growth + (child->growth >> 1);
        }
        effect->frame++;
    }
}

void MagicUpdateBreak(void) {
    MagicQuake3Effect* effect;
    MagicQuake3Effect* child;

    if (!g_BattlePaused) {
        effect = CURRENT_EFFECT;
        switch (effect->step) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            if (effect->frame >= g_MagicRayFrames[effect->step]) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRay)];
                child->step = 0;
                child->pos = effect->pos;
                child->angle = 0;
                child->turn = g_MagicRayAngles[effect->step];
                child->radius = (((effect->radius * g_MagicRaySizes[effect->step]) >> 12) << 12) / RAY_RADIUS;
                child->growth = effect->step & 3;
                child->rise = child->radius / RAY_GROW_FRAMES;
                effect->step++;
            }
            break;
        default:
            effect->startFrame = EFFECT_DONE;
            break;
        }
        if (effect->frame == 8) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRock)];
            child->pos = effect->pos;
            child->radius = 0;
            child->growth = effect->radius / GROW_FRAMES;
            child->height = 0;
            child->rise = 0x400;
            MagicSetRockChange(g_MagicRockStart, g_MagicRockEnd, g_MagicRockChange);
        }
        effect->frame++;
    }
}

void MagicBeginAnimation(void) {
    MagicQuake3Effect* effect;
    RockWork* work;
    s32 count;
    s32 target;
    s32 i;

    COUNT_TARGETS(i, count, (1 << i) & g_MagicTargets, target);
    effect = CURRENT_EFFECT;
    effect->startFrame = EFFECT_DONE;
    work = ROCK_WORK;
    work->model = g_MagicRockModel;
    ROCK_WORK->ot = (OT_TYPE*)g_MagicRockEnd; // MagicBreakRock takes the vertices from there
    if (count == 1) {
        effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateBreak)];
        effect->step = 0;
        BattleGetPartPosition(target, FIRST_BONE(target), &effect->pos);
        effect->pos.vy = 0;
        effect->radius = g_BattleModels[target].collisionRadius + 0x200;
        if (effect->radius > MAX_UNIT_RADIUS) {
            effect->radius = MAX_UNIT_RADIUS;
        }
        ROCK_WORK->opz = 11;
        ROCK_WORK->speed = 8;
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(g_MagicTargets), SFX_QUAIGA);
    } else {
        effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateBreakAll)];
        effect->step = effect->flash = 0;
        BattleEntityGetCenter(g_MagicTargets, &effect->pos);
        effect->radius = 0x800;
        ROCK_WORK->opz = 11;
        ROCK_WORK->speed = 16;
        BattleAkaoCommand(AKAO_PLAY_TWO_SOUNDS, BattleEntityGetStereoPan(g_MagicTargets), SFX_QUAIGA, 0x59);
    }
    MagicBreakRock(work);
    MagicSetRockShape(g_MagicRockStart);
}

void MagicStart(s32 targetMask, s32 unusedCaster) {
    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicBeginAnimation);
    g_MagicTargets = targetMask;
}
