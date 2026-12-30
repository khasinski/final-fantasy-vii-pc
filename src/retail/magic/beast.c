//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"
#include "draw_model.h"
#include "effect_prims.h"
#include "model_prims.h"
#include "spad_stack.h"
#include <inline_c.h>
#include "attack_target.h"
#include "geometry.h"

// Four spheres of gas leave the caster, hang swaying around the targets, then grow and fade away.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos; // pad: where a sphere is in its sway
    s16 velocityX;
    s16 velocityY;
    s16 velocityZ;
    s16 delay;
    s16 angle;
    s16 spin;
    s16 size;   // of the attack: the least distance of the spheres from the middle
    s16 growth; // of the attack: their spread in height
    s16 waited;
    s16 index;
} HOST_SLOT MagicBeastEffect;

// The renderer's variables, in the scratchpad.
typedef struct {
    s32* model;
    OT_TYPE* ot;
    s32 otLen;
    POLY_FT3* prim;
    u32 tpage; // in the upper half
    s32 opz;
    s32 pad18;
    s32 otz;
    s32 flag;
    u8 pad24[0x40];
    SVECTOR vertices[3];
    u8 pad7C[0x50];
    s32 tint; // how far the colour has moved to the far colour
    s32 dark; // and from there to black
    CVECTOR tinted;
    u8 padD8[4];
    CVECTOR color;
    CVECTOR farColor;
} SphereWork;

#define SPHERE_WORK ((SphereWork*)PSX_SCRATCHPAD(0x000))

// Of a sphere: it flies to its place, sways there, then turns red, grows and gets dark.
#define SPHERE_FLIGHT_FRAMES 6
#define SPHERE_GROW_FRAME 20
#define SPHERE_DARK_FRAME 26
#define SPHERE_LAST_FRAME 42

// Of the attack
#define STAGE_DARKEN_FRAME 8
#define SPHERES_FRAME 25
#define SPHERES 4
#define HIT_FRAME 62
#define STAGE_BRIGHTEN_FRAME 66
#define STAGE_FADE_FRAMES 8
#define STAGE_LEVEL_STEP 0x180

extern MagicBeastEffect g_BattleEffectSlots[];
extern s32 g_MagicSparkModel[];
extern s32 g_MagicSparkSizes[];
extern s32 g_MagicSphereModel[];
s32 g_MagicTargets;
SVECTOR g_MagicCasterPos;
s32 g_MagicSphereCount;
SVECTOR g_MagicSphereTilts[16];
s32 g_MagicSoundPlayed;

static ModelFaceFT3* AddSphereFaces(SphereWork* work, u8* pool, u16* list) {
    ModelFaceFT3* face = (ModelFaceFT3*)(list + 2);
    POLY_FT3* prim = work->prim;
    s32 count = *list;
    s32 shift = 14 - work->otLen;
    s32 i;

    for (i = 0; i < count; i++, face++) {
        // The offsets are unsigned here, else it does not match.
        work->vertices[0] = *MODEL_VERTEX(pool, (u16)face->v0);
        work->vertices[1] = *MODEL_VERTEX(pool, (u16)face->v1);
        work->vertices[2] = *MODEL_VERTEX(pool, (u16)face->v2);
        gte_ldv3(&work->vertices[0], &work->vertices[1], &work->vertices[2]);
        gte_rtpt();
        setlen(prim, 7);
        PRIM_WORD(prim->u1) = face->uv1 | work->tpage;
        PRIM_WORD(prim->u0) = face->uv0;
        gte_stflg(&work->flag);
        if (!(work->flag & GTE_CLIP_FLAGS)) {
            gte_nclip();
            PRIM_HALF(prim->u2) = face->uv2;
            gte_stopz(&work->opz);
            if (work->opz > 0) {
                gte_stsxy3(&prim->x0, &prim->x1, &prim->x2);
                gte_avsz3();
                gte_stotz(&work->otz);
                SetFarColor(work->farColor.r, work->farColor.g, work->farColor.b);
                gte_ldrgb(&work->color);
                gte_lddp(work->tint);
                gte_dpcs();
                gte_strgb(&work->tinted);
                if (work->dark != 0) {
                    SetFarColor(0, 0, 0);
                    gte_ldrgb(&work->tinted);
                    gte_lddp(work->dark);
                    gte_dpcs();
                    gte_strgb(&prim->r0);
                    setcode(prim, PRIM_POLY_FT3 | PRIM_TRANS);
                } else {
                    PRIM_WORD(prim->r0) = PRIM_WORD(work->tinted);
                    setcode(prim, PRIM_POLY_FT3 | PRIM_TRANS);
                }
                addPrim(&work->ot[work->otz >> shift], prim);
                prim++;
            }
        }
    }
    work->prim = prim;
    return face;
}

static void* AddSphereModel(SphereWork* work) {
    u8* pool = MODEL_POOL(work->model);
    u16* list = (u16*)(pool + *work->model);

    work->tpage = *(u32*)list & 0xFFFF0000; // the word holds the number of faces and the page
    SetSpadStack(SPAD_STACK);
    AddSphereFaces(work, pool, list);
    ResetSpadStack();
    return work->prim;
}

void MagicDrawSpark(void) {
    MagicBeastEffect* effect = CURRENT_EFFECT;
    s32 size;

    if (effect->waited < effect->delay) {
        if (!g_BattlePaused) {
            effect->waited++;
        }
        return;
    }
    size = effect->size * g_MagicSparkSizes[effect->frame];
    BattleSetBillboardMatrix(&effect->pos, (s16)(size >> 12), -(size >> 14));
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicSparkModel, MODEL_DEPTH_CUE | MODEL_SEMI_TRANS, 0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 4) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// Each sphere is drawn twice, the second time smaller and turning the other way at half the speed.
void MagicDrawSphere(void) {
    MagicBeastEffect* effect = CURRENT_EFFECT;
    SphereWork* work;
    s32 sway;
    SVECTOR rotation;
    MATRIX outer;
    MATRIX tilt;
    MATRIX inner;
    VECTOR scale;

    if (effect->waited < effect->delay) {
        if (!g_BattlePaused) {
            effect->waited++;
        }
        return;
    }
    rotation.vx = 0;
    rotation.vy = effect->angle;
    rotation.vz = 0;
    RotMatrix(&rotation, &outer);
    outer.t[0] = effect->pos.vx;
    outer.t[1] = effect->pos.vy;
    outer.t[2] = effect->pos.vz;
    rotation.vx = 0;
    rotation.vy = -(effect->angle >> 1) - 0x400;
    rotation.vz = 0;
    RotMatrix(&rotation, &inner);
    inner.t[0] = effect->pos.vx;
    inner.t[1] = effect->pos.vy;
    inner.t[2] = effect->pos.vz;
    rotation.vx = g_MagicSphereTilts[effect->index].vx;
    rotation.vy = 0;
    rotation.vz = g_MagicSphereTilts[effect->index].vz;
    RotMatrix(&rotation, &tilt);
    MulMatrix2(&tilt, &outer);
    MulMatrix2(&tilt, &inner);
    scale.vx = scale.vy = scale.vz = effect->size;
    ScaleMatrix(&outer, &scale);
    scale.vx = scale.vy = scale.vz = effect->size / 3 * 2;
    ScaleMatrix(&inner, &scale);
    CompMatrix(&g_BattleWorldView.m, &outer, &outer);
    SetRotMatrix(&outer);
    SetTransMatrix(&outer);
    work = SPHERE_WORK;
    work->model = g_MagicSphereModel;
    SPHERE_WORK->otLen = 12;
    SPHERE_WORK->ot = g_CurrentDb->ot;
    SPHERE_WORK->prim = g_MagicPrimBuffer;
    if (effect->frame >= SPHERE_GROW_FRAME) {
        SPHERE_WORK->color.r = SPHERE_WORK->color.g = SPHERE_WORK->color.b = 0x80;
        SPHERE_WORK->farColor.r = 0xC0;
        SPHERE_WORK->farColor.g = SPHERE_WORK->farColor.b = 0x40;
        SPHERE_WORK->tint = (effect->frame - SPHERE_GROW_FRAME) * 186;
        if (effect->frame >= SPHERE_DARK_FRAME) {
            SPHERE_WORK->dark = (effect->frame - SPHERE_DARK_FRAME) << 8;
        } else {
            SPHERE_WORK->dark = 0;
        }
    } else {
        SPHERE_WORK->color.r = SPHERE_WORK->color.g = SPHERE_WORK->color.b = 0x80;
        SPHERE_WORK->tint = SPHERE_WORK->dark = 0;
    }
    g_MagicPrimBuffer = AddSphereModel(work);
    CompMatrix(&g_BattleWorldView.m, &inner, &inner);
    SetRotMatrix(&inner);
    SetTransMatrix(&inner);
    if (effect->frame >= SPHERE_GROW_FRAME) {
        work->color.r = work->color.g = work->color.b = 0x60;
        work->farColor.r = 0x50;
        work->farColor.g = work->farColor.b = 0x28;
    }
    g_MagicPrimBuffer = AddSphereModel(work);
    if (effect->frame >= SPHERE_LAST_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->angle += effect->spin;
        if (effect->frame < SPHERE_FLIGHT_FRAMES) {
            effect->pos.vx += effect->velocityX;
            effect->pos.vy += effect->velocityY;
            effect->pos.vz += effect->velocityZ;
            effect->velocityX -= effect->velocityX >> 2;
            effect->velocityZ -= effect->velocityZ >> 2;
        } else if (effect->frame < SPHERE_GROW_FRAME) {
            sway = rsin(effect->pos.pad);
            effect->pos.pad += rand() % 44 + 150;
            effect->pos.vy += (sway * 80) >> 12;
        } else {
            effect->spin -= effect->spin >> 3;
            effect->size += effect->growth;
            effect->growth -= effect->growth / 5;
            if (effect->growth < 0) {
                effect->growth = 0;
            }
        }
        if (effect->frame == SPHERE_GROW_FRAME && !g_MagicSoundPlayed) {
            BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(g_MagicTargets), 0x175);
            g_MagicSoundPlayed = true;
        }
        effect->frame++;
    }
}

// Sparks around a place. Nothing starts this.
void MagicUpdateSparks(void) {
    MagicBeastEffect* effect;
    MagicBeastEffect* child;
    s32 count;
    s32 radius;
    s32 spread;
    s32 size;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->frame == 0) {
        count = rand() % 2 + 5;
        radius = effect->size + 0xE0;
        if (radius > MAX_UNIT_RADIUS_SMALL) {
            radius = MAX_UNIT_RADIUS_SMALL;
        }
        spread = radius * 2;
        size = (effect->size << 12) / 1300;
        for (i = 0; i < count; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSpark)];
            child->pos = effect->pos;
            child->pos.vx += rand() % spread - radius;
            child->pos.vy += rand() % spread - radius;
            child->pos.vz += rand() % spread - radius;
            child->delay = rand() % 4 + i * 2;
            child->size = (size * (rand() % 3072 + 0xE00)) >> 12;
            child->waited = 0;
        }
    }
    if (effect->frame >= 16) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicUpdateAttack(void) {
    MagicBeastEffect* effect;
    MagicBeastEffect* child;
    SVECTOR rotation;
    SVECTOR goal;
    MATRIX matrix;
    VECTOR direction;
    s32 scale; // also the distance of a goal from the middle
    s32 level;
    s32 angle;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->frame == SPHERES_FRAME) {
        BattleGetPartPosition(g_MagicCaster, g_BattleModels[g_MagicCaster].boneIndices[PART_HEAD], &g_MagicCasterPos);
        angle = rand() % 0x1000;
        rotation.vx = rotation.vz = 0;
        for (i = 0; i < SPHERES; i++) {
            angle += rand() % 0x200 + 0x200;
            rotation.vy = angle;
            RotMatrix(&rotation, &matrix);
            ApplyMatrixLV(&matrix, &g_MagicForward, &direction);
            scale = effect->size + rand() % (effect->size >> 1);
            goal.vx = effect->pos.vx + ((scale * direction.vx) >> 12);
            goal.vy = effect->pos.vy + rand() % effect->growth - (effect->growth >> 1);
            goal.vz = effect->pos.vz + ((scale * direction.vz) >> 12);
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSphere)];
            child->pos = g_MagicCasterPos;
            child->pos.pad = (rand() % 2) << 11;
            child->velocityX = (goal.vx - g_MagicCasterPos.vx) / SPHERE_FLIGHT_FRAMES * 2;
            child->velocityY = (goal.vy - g_MagicCasterPos.vy) / SPHERE_FLIGHT_FRAMES;
            child->velocityZ = (goal.vz - g_MagicCasterPos.vz) / SPHERE_FLIGHT_FRAMES * 2;
            child->delay = rand() % 7 + i;
            child->angle = rand() % 0x1000;
            child->spin = rand() % 320 + 0x100;
            child->size = 0x1A00;
            scale = rand() % 1280 + 0xD00;
            child->size = ((child->size * scale) >> 12) / 20;
            child->growth = child->size * 6;
            child->waited = 0;
            child->index = g_MagicSphereCount;
            g_MagicSphereTilts[g_MagicSphereCount].vx = rand() % 0x1000;
            g_MagicSphereTilts[g_MagicSphereCount].vz = rand() % 0x1000;
            g_MagicSphereCount++;
        }
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&g_MagicCasterPos), 0x14D);
    }
    level = 0;
    if (effect->frame < STAGE_DARKEN_FRAME) {
        g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
    } else if (effect->frame < STAGE_DARKEN_FRAME + STAGE_FADE_FRAMES) {
        level = (effect->frame - STAGE_DARKEN_FRAME) * STAGE_LEVEL_STEP;
    } else if (effect->frame < STAGE_BRIGHTEN_FRAME) {
        level = STAGE_LEVEL_STEP * STAGE_FADE_FRAMES;
    } else {
        level = STAGE_LEVEL_STEP * STAGE_FADE_FRAMES - (effect->frame - STAGE_BRIGHTEN_FRAME) * STAGE_LEVEL_STEP;
    }
    if (effect->frame == HIT_FRAME) {
        HIT_TARGETS();
    }
    if (effect->frame >= STAGE_BRIGHTEN_FRAME + STAGE_FADE_FRAMES) {
        level = 0;
        effect->startFrame = EFFECT_DONE;
    }
    g_BattleStageTint.level = level;
    effect->frame++;
}

void MagicBeginAnimation(void) {
    MagicBeastEffect* effect;

    effect = CURRENT_EFFECT;
    effect->startFrame = EFFECT_DONE;
    BattleGetPartPosition(g_MagicCaster, FIRST_BONE(g_MagicCaster), &g_MagicCasterPos);
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateAttack)];
    BattleEntityGetCenter(g_MagicTargets, &effect->pos);
    effect->pos.vy = -0x380;
    effect->size = 0x700;
    effect->growth = 0x1C0;
}

void MagicStart(s32 targets, s32 caster) {
    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicBeginAnimation);
    g_MagicTargets = targets;
    g_MagicCaster = caster;
    g_MagicSphereCount = 0;
    g_MagicSoundPlayed = false;
}
