//! PSYQ=3.3 CC1=2.6.3
#include "night.h"
#include "draw_model.h"

// Of the attack
#define FLASH_FRAME 13
#define FLASH_FADE_FRAME 15
#define PILLAR_FRAME 21
#define SWIRL_FRAME 36
#define RING_FRAME 50
#define SWIRL_END_FRAME 57
#define SOUL_FRAME 60
#define HIT_FRAME 65 // no new rings start
#define LIGHTEN_FRAME 77
#define ATTACK_FRAMES 85

#define SOUL_FADE_FRAME 20
#define SOUL_FRAMES 28
#define PILLAR_RISE_FRAMES 22
#define PILLAR_FADE_FRAME 24
#define PILLAR_FRAMES 36

// The color of a ring runs from the first of these to the second in a part of its life.
#define SET_RING_COLORS(r0, g0, b0, r1, g1, b1)                                                                        \
    work->color.r = r0;                                                                                                \
    work->color.g = g0;                                                                                                \
    work->color.b = b0;                                                                                                \
    work->farColor.r = r1;                                                                                             \
    work->farColor.g = g1;                                                                                             \
    work->farColor.b = b1

// A soul that circles up around the place of the target and leaves pictures behind.
void MagicDrawSoul(void) {
    MagicNightEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    SVECTOR offset;
    MATRIX matrix;
    MATRIX turn;
    VECTOR scale;
    VECTOR flat;
    VECTOR axis;
    MagicTrail* trail = &g_MagicTrails[effect->duration];
    SVECTOR* points = g_MagicTrailPoints[effect->duration];
    ModelRenderDesc* desc;
    s32 size; // or the index of the point before the newest
    u8 level;
    s32 n;
    s32 i;

    if (effect->wait < effect->pos.pad) {
        if (!g_BattlePaused) {
            effect->wait++;
        }
        return;
    }
    rotation.vx = 0;
    rotation.vy = effect->angle;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    offset.vx = 0;
    offset.vy = 0;
    offset.vz = -effect->width;
    ApplyMatrixSV(&matrix, &offset, &offset);
    offset.vx += effect->pos.vx;
    offset.vy += effect->pos.vy;
    offset.vz += effect->pos.vz;
    if (!g_BattlePaused) {
        points[trail->write] = offset;
        MagicTrailPush(trail, &points[trail->write]);
    }
    if (effect->frame == 0) {
        if (!g_BattlePaused) {
            effect->frame++;
            effect->angle += effect->spin;
        }
        return;
    }
    n = trail->last;
    size = trail->previous;
    flat.vx = points[n].vx - points[size].vx;
    flat.vy = 0;
    flat.vz = points[n].vz - points[size].vz;
    VectorNormal(&flat, &flat);
    MagicRotateAboutAxis(MagicGetRotationAxis(&g_MagicForward, &flat, &axis), &matrix, &axis);
    axis.vx = points[n].vx - points[size].vx;
    axis.vy = points[n].vy - points[size].vy;
    axis.vz = points[n].vz - points[size].vz;
    VectorNormal(&axis, &axis);
    MagicRotateAboutAxis(MagicGetRotationAxis(&flat, &axis, &axis), &turn, &axis);
    MulMatrix2(&turn, &matrix);
    matrix.t[0] = points[n].vx;
    matrix.t[1] = points[n].vy;
    matrix.t[2] = points[n].vz;
    scale.vx = scale.vy = scale.vz = effect->size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = SCRATCH_MODEL;
    SET_MODEL_DESC(desc, g_MagicSoulModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, 0);
    if (effect->frame < 4) {
        desc->color = 0x1000 - (effect->frame * 0x200);
        level = effect->frame * 14;
    } else if (effect->frame >= SOUL_FADE_FRAME) {
        n = effect->frame - SOUL_FADE_FRAME;
        desc->color = n * 0x200;
        level = 112 - n * 14;
    } else {
        desc->color = 0;
        level = 112;
    }
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(desc, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    size = 0x1C20;
    g_MagicSoul.color.r = g_MagicSoul.color.g = g_MagicSoul.color.b = level;
    n = trail->read;
    for (i = 0; i < trail->count; i++) {
        if (n >= SOUL_TRAIL_LENGTH) {
            n = 0;
        }
        g_MagicSoul.frameIndex = i * 2;
        BattleSetBillboardMatrix(trail->points[n], (s16)size, -(size >> 4)); // the compiler needs the cast
        n++;
        g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSoul, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    }
    if (effect->frame >= SOUL_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->angle += effect->spin;
        effect->spin += effect->spin >> 6;
        effect->pos.vy += effect->growth;
        if (effect->frame < 12) {
            effect->growth += effect->growth >> 4;
        } else {
            effect->growth += effect->growth / 12;
        }
        effect->frame++;
    }
}

void MagicDrawRing(void) {
    MagicNightEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    MATRIX tilt;
    VECTOR scale;
    GlowWork* work;
    s32 third;
    s32 fade;

    rotation.vx = 0;
    rotation.vy = effect->angle;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    rotation.vx = effect->width;
    rotation.vy = 0;
    rotation.vz = effect->height;
    RotMatrix(&rotation, &tilt);
    MulMatrix2(&tilt, &matrix);
    scale.vx = scale.vy = scale.vz = effect->size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    work = NIGHT_GLOW;
    work->model = g_MagicRingModel;
    work->ot = (OT_TYPE*)g_CurrentDb->ot;
    work->shift = 12;
    work->prim = g_MagicPrimBuffer;
    third = effect->duration / 3;
    if (effect->frame < third) {
        SET_RING_COLORS(128, 8, 16, 96, 8, 128);
        fade = (0x1000 / third) * effect->frame;
    } else if (effect->frame < third * 2) {
        SET_RING_COLORS(96, 8, 128, 16, 8, 128);
        fade = (0x1000 / third) * (effect->frame - third);
    } else if (effect->frame < 9) { // never: two thirds are at least 10 frames
        SET_RING_COLORS(16, 8, 128, 16, 8, 128);
        fade = 0;
    } else {
        SET_RING_COLORS(16, 8, 128, 0, 0, 0);
        fade = (effect->frame - 9) << 9;
    }
    g_MagicPrimBuffer = MagicAddGlowModel(work, fade);
    if (effect->frame >= effect->duration) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->angle += effect->spin;
        effect->size += effect->growth;
        effect->growth += effect->growth >> 4;
        effect->frame++;
    }
}

// A spiral of light that draws itself together, in one of three colours.
void MagicDrawSwirl(void) {
    MagicNightEffect* effect = CURRENT_EFFECT;

    g_MagicSwirl.frameIndex = effect->frame | SPRITE_CLUT_BIAS;
    g_MagicSwirl.clutBias = effect->growth;
    BattleSetBillboardMatrix(&effect->pos, effect->size, -(effect->size >> 4));
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSwirl, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 8) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicDrawPillar(void) {
    MagicNightEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;

    rotation.vx = 0;
    rotation.vy = effect->angle;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    scale.vx = scale.vz = effect->width;
    scale.vy = effect->height;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicPillarModel, MODEL_NO_CULL | MODEL_SEMI_TRANS, 128, BLEND_ADD, 0);
    if (effect->frame >= PILLAR_FADE_FRAME) {
        SCRATCH_MODEL->color -= (effect->frame - PILLAR_FADE_FRAME) * 10;
    }
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= PILLAR_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->angle += effect->spin;
        effect->spin -= effect->spin >> 6;
        effect->width += effect->widthGrowth;
        if (effect->frame < PILLAR_RISE_FRAMES) {
            effect->height += effect->heightGrowth;
        }
        if (effect->frame == 0) {
            BattleAkaoCommand(AKAO_PLAY_SLOT1, BattlePositionToStereoPan(&effect->pos), 0x21B);
        }
        effect->frame++;
    }
}

void MagicUpdateAttack(void) {
    MagicNightEffect* effect;
    MagicNightEffect* child;
    MagicTrail* trail;
    s32 spread;
    s32 size;
    s32 i;
    s16 level;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->frame >= FLASH_FRAME && effect->frame < PILLAR_FRAME) {
        if (effect->frame == FLASH_FRAME) {
            BattleScreenFlashIn(1);
        }
        if (effect->frame == FLASH_FADE_FRAME) {
            BattleScreenFlashOut(2);
        }
    }
    if (effect->frame == PILLAR_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPillar)];
        child->pos = effect->pos;
        child->pos.vy = 0;
        child->angle = 0;
        child->spin = 0x120;
        child->width = (effect->size << 12) / 655;
        child->widthGrowth = (child->width >> 1) / PILLAR_RISE_FRAMES;
        child->height = 0;
        child->heightGrowth = child->width / 3;
        child->heightGrowth /= 11;
    }
    if (effect->frame >= SWIRL_FRAME && effect->frame < SWIRL_END_FRAME) {
        spread = effect->size / 3 * 2;
        size = spread;
        if (size > MAX_UNIT_RADIUS_SMALL) {
            size = MAX_UNIT_RADIUS_SMALL;
        }
        size <<= 4;
        for (i = 0; i < 2; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSwirl)];
            child->pos = effect->pos;
            child->pos.vx += rand() % (spread * 2) - spread;
            child->pos.vy += rand() % (spread * 2) - spread;
            child->pos.vz += rand() % (spread * 2) - spread;
            child->size = FIXED_MUL(size, rand() % 0x900 + 0x600);
            child->growth = (rand() % 3) << 6;
        }
    }
    if (effect->frame >= RING_FRAME && effect->frame < HIT_FRAME && (effect->frame & 1)) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRing)];
        child->pos = effect->pos;
        child->angle = rand() % 0x1000;
        child->spin = rand() % 170 + 0x80;
        if (child->angle & 1) {
            child->spin = -child->spin;
        }
        child->width = rand() % 0x400 - 0x200;
        child->height = ((effect->frame * 700) & 0xFFF) + rand() % 500;
        size = (effect->size << 12) / 1350;
        child->size = FIXED_MUL(size, rand() % 0x600 + 0xB00);
        child->growth = size >> 4;
        child->duration = rand() % 9 + 17;
    }
    if (effect->frame == SOUL_FRAME) {
        spread = effect->size + (effect->size >> 1);
        for (i = 0; i < SOUL_COUNT; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSoul)];
            child->pos = effect->pos;
            child->pos.vy = -0x6C;
            child->pos.pad = rand() % 8 + i;
            child->angle = rand() % 0x1000;
            child->spin = rand() % 120 + 70;
            if (child->angle & 1) {
                child->spin = -child->spin;
            }
            child->width = spread + rand() % 200;
            child->size = 0x1851;
            child->growth = -(rand() % 50 + 28);
            child->duration = i;
            child->wait = 0;
            trail = &g_MagicTrails[i];
            trail->count = 0;
            trail->read = 0;
            g_MagicTrails[i].length = SOUL_TRAIL_LENGTH;
            g_MagicTrails[i].write = 0;
            g_MagicTrails[i].last = -1;
        }
    }
    if (effect->frame == RING_FRAME) {
        BattleAkaoCommand(AKAO_PLAY_SLOT2, BattlePositionToStereoPan(&effect->pos), 0x16A);
    } else if (effect->frame == SOUL_FRAME) {
        BattleAkaoCommand(AKAO_PLAY_SLOT1, BattlePositionToStereoPan(&effect->pos), 0x17B);
    } else if (effect->frame == ATTACK_FRAMES) {
        BattleAkaoCommand(AKAO_PLAY_SLOT1, BattlePositionToStereoPan(&effect->pos), SFX_NULL);
    }
    if (effect->frame < 6) {
        g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
        level = effect->frame * 341;
    } else {
        level = 0x800;
        if (effect->frame >= LIGHTEN_FRAME) {
            level = 0x800 - ((effect->frame - LIGHTEN_FRAME) * 0x100);
        }
    }
    if (effect->frame == HIT_FRAME) {
        BattleQueueTargetImpact(g_MagicFirstTarget);
    }
    if (effect->frame >= ATTACK_FRAMES) {
        level = 0;
        effect->startFrame = EFFECT_DONE;
    }
    g_BattleStageTint.level = level;
    effect->frame++;
}

void MagicBeginAnimation(void) {
    MagicNightEffect* effect;
    MagicNightEffect* slots;
    s32 radius;

    g_BattleEffectSlots[g_BattleEffectCursor].startFrame = EFFECT_DONE;
    slots = g_BattleEffectSlots;
    effect = &slots[BattleEffectRegister(MagicUpdateAttack)];
    BattleGetPartPosition(g_MagicFirstTarget, FIRST_BONE(g_MagicFirstTarget), &effect->pos);
    radius = g_BattleModels[g_MagicFirstTarget].collisionRadius + 0x1B0;
    if (radius > MAX_UNIT_RADIUS) {
        radius = MAX_UNIT_RADIUS;
    }
    effect->size = radius;
    WRAP_WORK->model = g_MagicPillarModel;
    MagicWrapPillar(WRAP_WORK);
}
