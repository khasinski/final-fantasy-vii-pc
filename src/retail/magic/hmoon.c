//! PSYQ=3.3 CC1=2.6.3
#include "hmoon.h"
#include "attack_target.h"
#include "geometry.h"
#include "effect_data.h"

// Frames of the moon
#define SWIM_IN_FRAMES 13
#define SWIM_OUT 49
#define MOON_FADE 57
#define MOON_FRAMES 65
// Frames of the controller, which starts the moon in its frame 2
#define DUST_START 58
#define DUST_END 61
#define STAGE_FADE_OUT 62
#define HIT_FRAME 65
#define ATTACK_FRAMES 70
#define STAGE_LEVEL 0x800 // of the red light

SpriteRenderDesc g_MagicDust;
s32 g_MagicTargets;
VECTOR g_MagicToCamera;
MATRIX g_MagicFacing;

void MagicDrawDust(void) {
    MagicMoonEffect* effect = CURRENT_EFFECT;
    u8 grey;

    g_MagicDust.frameIndex = effect->frame;
    if (effect->frame >= 9) {
        grey = 0x60 - (effect->frame - 9) * 16;
    } else {
        grey = 0x60;
    }
    g_MagicDust.color.r = g_MagicDust.color.g = g_MagicDust.color.b = grey;
    BattleSetBillboardMatrix(&effect->pos, effect->size, -(effect->size >> 3));
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicDust, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 15) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vx -= effect->velocity.vx >> 3;
        effect->velocity.vz -= effect->velocity.vz >> 3;
        effect->frame++;
    }
}

// The texture word of a line: its row is the second byte. base is changed, as with a plain sum the compiler
// keeps two counters for the words.
static inline s32 MagicMoonTexture(s32 base, s32 row) {
    base += row << 8;
    return base;
}

// The picture goes on screen line by line, every line a little to the side of the last.
void MagicAddMoonLines(MagicMoonWork* work) {
    POLY_FT4* poly = g_MagicPrimBuffer;
    s32 angle = work->swayAngle;
    s32 grey = work->grey;
    s32 left;
    s32 right;
    s32 color;
    s32 sway;
    s32 clut;
    s32 tpage;
    s32 lowerRight;
    s32 clutBase;
    s32 tpageBase;
    s32 i;

    work->vertices[0].vx = -0x400;
    work->vertices[0].vy = -0x400;
    work->vertices[0].vz = 0;
    work->vertices[1].vx = 0x400;
    work->vertices[1].vy = -0x400;
    work->vertices[1].vz = 0;
    work->vertices[2].vx = -0x400;
    work->vertices[2].vy = -0x3F8;
    work->vertices[2].vz = 0;
    work->vertices[3].vx = 0x400;
    work->vertices[3].vy = -0x3F8;
    work->vertices[3].vz = 0;
    color = (grey << 16) | (grey << 8) | grey;
    left = work->vertices[0].vx;
    right = work->vertices[1].vx;
    sway = 0;
    if (work->swayWidth != 0) {
        sway = (rsin(angle) * work->swayWidth) >> 12;
        angle += work->swayStep;
    }
    work->vertices[0].vx += sway;
    work->vertices[1].vx += sway;
    clutBase = PALETTE(0) << 16;
    tpageBase = PAGE(1, 768, 0) << 16 | 0xFF;
    for (i = 0; i < MOON_LINES; i++, poly++) {
        sway = 0;
        if (work->swayWidth != 0) {
            sway = (rsin(angle) * work->swayWidth) >> 12;
            angle += work->swayStep;
        }
        work->vertices[2].vx = left + sway;
        work->vertices[3].vx = right + sway;
        work->otz =
            RotAverage4(&work->vertices[0], &work->vertices[1], &work->vertices[2], &work->vertices[3],
                        (s32*)&poly->x0, (s32*)&poly->x1, (s32*)&poly->x2, (s32*)&poly->x3, &work->p, &work->flag);
        work->vertices[0].vx = work->vertices[2].vx;
        work->vertices[1].vx = work->vertices[3].vx;
        work->vertices[0].vy = work->vertices[2].vy;
        work->vertices[1].vy = work->vertices[3].vy;
        work->vertices[2].vy += 8;
        work->vertices[3].vy += 8;
        clut = MagicMoonTexture(clutBase, i);
        tpage = MagicMoonTexture(tpageBase, i);
        // Runs once: the end of the block parts the last word from its store. Without the block the compiler gives
        // clut and tpage each other's registers, or adds the row to tpage one store too late.
        do {
            PRIM_WORD(poly->u0) = clut;
            PRIM_WORD(poly->u2) = clut + 0x100;
            PRIM_WORD(poly->u1) = tpage;
            lowerRight = tpage + 0x100;
        } while (0);
        PRIM_WORD(poly->u3) = lowerRight;
        PRIM_WORD(poly->r0) = color;
        setlen(poly, 9);
        if (work->semiTrans) {
            setcode(poly, PRIM_POLY_FT4 | PRIM_TRANS);
        } else {
            setcode(poly, PRIM_POLY_FT4);
        }
        addPrim(&g_CurrentDb->ot[work->otz >> 2], poly);
    }
    g_MagicPrimBuffer = poly;
}

void MagicDrawMoon(void) {
    MagicMoonEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    SVECTOR unused; // the original reserves this space
    MATRIX matrix;
    VECTOR scale;
    MagicMoonWork* work;

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    MulMatrix2(&g_MagicFacing, &matrix);
    matrix.t[0] = effect->pos.vx - ((effect->size * g_MagicToCamera.vx) >> 12);
    matrix.t[1] = effect->pos.vy - ((effect->size * g_MagicToCamera.vy) >> 12);
    matrix.t[2] = effect->pos.vz - ((effect->size * g_MagicToCamera.vz) >> 12);
    scale.vx = scale.vy = scale.vz = effect->scale;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    work = MOON_WORK;
    work->swayStep = 0x20;
    work->swayAngle = effect->frame << 7;
    if (effect->frame < SWIM_IN_FRAMES) {
        work->swayWidth = (rcos(effect->frame * 0x55) << 11) >> 12;
        work->semiTrans = 1;
    } else if (effect->frame >= SWIM_OUT) {
        work->swayWidth = (rsin((effect->frame - SWIM_OUT) << 6) << 11) >> 12;
        work->semiTrans = 1;
    } else {
        work->swayWidth = 0;
        work->semiTrans = 0;
    }
    if (effect->frame < 8) {
        work->grey = effect->frame * 12;
    } else if (effect->frame >= MOON_FADE) {
        work->grey = 0x60 - (effect->frame - MOON_FADE) * 12;
    } else {
        work->grey = 0x60;
    }
    MagicAddMoonLines(work);
    if (effect->frame >= MOON_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicUpdateMoon(void) {
    MagicMoonEffect* effect = CURRENT_EFFECT;
    MagicMoonEffect* child;
    VECTOR direction;
    VECTOR toCamera;
    VECTOR axis;
    MATRIX tilt;
    s32 speed;
    s32 angle;
    s32 fade;
    s32 size;
    s32 i;

    direction.vx = g_BattleCameraPos.vx - effect->pos.vx;
    direction.vy = 0;
    direction.vz = g_BattleCameraPos.vz - effect->pos.vz;
    VectorNormal(&direction, &g_MagicToCamera);
    MagicRotateAboutAxis(MagicGetRotationAxis(&g_MagicForward, &g_MagicToCamera, &axis), &g_MagicFacing, &axis);
    toCamera.vx = g_BattleCameraPos.vx - effect->pos.vx;
    toCamera.vy = g_BattleCameraPos.vy - effect->pos.vy;
    toCamera.vz = g_BattleCameraPos.vz - effect->pos.vz;
    VectorNormal(&toCamera, &toCamera);
    MagicRotateAboutAxis(MagicGetRotationAxis(&g_MagicToCamera, &toCamera, &axis), &tilt, &axis);
    MulMatrix2(&tilt, &g_MagicFacing);
    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 2) {
        effect->moonSpawned = 1;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawMoon)];
        child->pos = g_BattleModels[g_MagicCaster].rootTrans;
        child->pos.vy -= 2400;
        child->size = effect->size;
        child->scale = 0xC80;
    }
    if (effect->frame >= DUST_START && effect->frame < DUST_END) {
        size = 0xC80;
        for (i = 0; i < DUST_COUNT; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDust)];
            child->pos = g_BattleModels[g_MagicCaster].rootTrans;
            angle = rand() % 4096;
            speed = rand() % 80 + 200;
            child->pos.vx += (rsin(angle) * speed) >> 12;
            child->pos.vz += (rcos(angle) * speed) >> 12;
            speed = rand() % 50 + 80;
            child->velocity.vx = (rsin(angle) * speed) >> 12;
            child->velocity.vz = (rcos(angle) * speed) >> 12;
            speed = rand() % 1536 + 0xA00;
            child->size = (size * speed) >> 12;
        }
    }
    if (effect->frame < 8) {
        g_BattleStageTint.color.r = 0x40;
        g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
        fade = effect->frame << 8;
    } else if (effect->frame < STAGE_FADE_OUT) {
        fade = STAGE_LEVEL;
    } else {
        fade = STAGE_LEVEL - ((effect->frame - STAGE_FADE_OUT) << 8);
    }
    if (effect->frame == HIT_FRAME) {
        HIT_TARGETS();
    }
    if (effect->frame >= ATTACK_FRAMES) {
        fade = 0;
        g_BattleStageTint.color.r = 0;
        effect->startFrame = EFFECT_DONE;
        BattleAkaoCommand(AKAO_PLAY_SLOT2, BattlePositionToStereoPan(&effect->pos), SFX_NULL);
    }
    g_BattleStageTint.level = fade;
    effect->frame++;
}

void MagicBeginAnimation(void) {
    MagicMoonEffect* slots;
    MagicMoonEffect* effect;
    s32 radius;

    g_BattleEffectSlots[g_BattleEffectCursor].startFrame = EFFECT_DONE;
    slots = g_BattleEffectSlots;
    effect = &slots[BattleEffectRegister(MagicUpdateMoon)];
    BattleGetPartPosition(g_MagicCaster, FIRST_BONE(g_MagicCaster), &effect->pos);
    radius = g_BattleModels[g_MagicCaster].collisionRadius + 0x180;
    if (radius > MAX_UNIT_RADIUS) {
        radius = MAX_UNIT_RADIUS;
    }
    effect->size = radius;
    effect->moonSpawned = 0;
    BattleAkaoCommand(AKAO_PLAY_SLOT2, BattlePositionToStereoPan(&effect->pos), 0x128);
    BattleAkaoCommand(AKAO_PLAY_SLOT1, BattlePositionToStereoPan(&effect->pos), 0x1AA);
}

void MagicStart(s32 targets, s32 caster) {
    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicBeginAnimation);
    g_MagicTargets = targets;
    g_MagicCaster = caster;
}
