//! PSYQ=3.3 CC1=2.6.3
#include "dispatch.h"
#include "queir.h"
#include "draw_model.h"
#include "effect_data.h"
#include "effect_prims.h"

// Quake2: rays rise from the ground, which sinks in under the targets. With several targets it then breaks up.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 step;   // what the task that starts the others does next; of the rays: when they start to fade
    s16 angle;  // of the rays: how far they have turned
    s16 turn;   // of the rays: where they start
    s16 radius; // of a puff of dust: where its picture is
    s16 growth; // of the ground: of its radius; of the rays: which model, always the first; of a puff: its size
    s16 height; // of the rays: their scale; of a puff: its speed, negative is upwards
    s16 rise;   // change of `height` in a frame
    s16 kind;   // of the rays: set, but nothing reads it
    s32 pad1C;
} HOST_SLOT MagicQuakeEffect;

#define BREAK_FRAME 32
#define CLAMP_SCALE(value) ((value) >= 0 ? (value) > 0x1000 ? 0x1000 : (value) : 0)

extern MagicQuakeEffect g_BattleEffectSlots[];
extern s32 g_MagicRayModel1[];
extern s32 g_MagicRayModel2[];
extern s32 g_MagicGroundModel[];
s32 g_MagicTargets;

// The hollow under several targets; it widens, and from BREAK_FRAME on its pieces fly up, the middle ones first.
void MagicDrawBreakingGround(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    MagicQuakeEffect* effect = CURRENT_EFFECT;
    MagicQuakeEffect* child;
    s32 picture;
    s32 i; // also the size
    s32 j;

    if (effect->frame < BREAK_FRAME) {
        rotation.vx = rotation.vy = rotation.vz = 0;
        RotMatrix(&rotation, &matrix);
        matrix.t[0] = effect->pos.vx;
        matrix.t[1] = effect->pos.vy;
        matrix.t[2] = effect->pos.vz;
        i = (effect->radius << 12) / GROUND_RADIUS;
        i = CLAMP_SCALE(i);
        if (effect->frame < 24 && !g_BattlePaused) {
            effect->radius += effect->growth;
        }
        scale.vx = scale.vy = scale.vz = i;
        ScaleMatrix(&matrix, &scale);
        CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        SET_MODEL_DESC(SCRATCH_MODEL, g_MagicGroundModel, 0, 0x80, 0, 0);
        g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    } else {
        GROUND_WORK->model = g_MagicGroundModel;
        GROUND_WORK->otLen = 12;
        GROUND_WORK->ot = g_CurrentDb->ot;
        GROUND_WORK->prim = g_MagicPrimBuffer;
        GROUND_WORK->view = g_BattleWorldView.m;
        GROUND_WORK->pos = effect->pos;
        g_MagicPrimBuffer = MagicAddShards(GROUND_WORK, effect->frame - 28);
    }
    if (effect->frame >= 74) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->frame == BREAK_FRAME) {
            HIT_TARGETS();
        }
        if (++effect->frame < 24) {
            picture = rand() % 4;
            for (j = 0; j < 4; j++) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDust)];
                i = effect->radius;
                child->pos.vx = effect->pos.vx + rand() % (i * 2) - i;
                child->pos.vy = effect->pos.vy - rand() % (effect->radius >> 3);
                child->pos.vz = effect->pos.vz + rand() % (i * 2) - i;
                child->radius = ((picture + j) & 3) << 5;
                child->growth = (rand() % 4) * 0x555 + 0x800;
                child->height = child->radius - 0x180 + (effect->frame << 1);
                child->rise = rand() % 12 + 12 + effect->frame;
                child->radius += 0x80;
            }
        }
    }
}

// The hollow under a single target; it closes again, and the target is hit when that starts.
void MagicDrawGround(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    MagicQuakeEffect* effect = CURRENT_EFFECT;
    s32 i; // first the size

    rotation.vx = rotation.vy = rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    i = (effect->radius << 12) / GROUND_RADIUS;
    i = CLAMP_SCALE(i);
    scale.vx = scale.vy = scale.vz = i;
    ScaleMatrix(&matrix, &scale);
    if (!g_BattlePaused) {
        if (effect->frame < 6) {
            effect->radius += effect->growth;
        } else if (effect->frame >= 18) {
            effect->radius -= effect->growth;
        }
    }
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicGroundModel, 0, 0x80, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 24) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->frame == 18) {
            HIT_TARGETS();
        }
        effect->frame++;
    }
}

// A flash on the ground that shrinks to nothing.
void MagicDrawFlash(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    SVECTOR corners[4];
    s32 p;
    s32 flag;
    MagicQuakeEffect* effect = CURRENT_EFFECT;
    POLY_FT4* poly;
    s32 size;
    s32 otz;

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    size = effect->frame > 0 ? 0x1000 - ((effect->frame - 1) << 11) : 0x1000;
    scale.vx = size;
    scale.vy = size;
    scale.vz = size;
    ScaleMatrix(&matrix, &scale);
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
    poly->clut = PALETTE(2);
    PRIM_HALF(poly->u0) = UV(0, 128);
    PRIM_HALF(poly->u1) = UV(128, 128);
    PRIM_HALF(poly->u2) = UV(0, 255);
    PRIM_HALF(poly->u3) = UV(128, 255);
    addPrim(&g_CurrentDb->ot[otz >> 2], poly);
    g_MagicPrimBuffer = poly + 1;
    if (effect->frame >= 3) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// A ring of rays that shoots up from the ground and turns.
void MagicDrawRays(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    MagicQuakeEffect* effect = CURRENT_EFFECT;
    s32 level; // first the size
    s32 bright;
    s32* model;
    ModelRenderDesc* desc;

    rotation.vx = 0;
    rotation.vy = effect->angle + effect->turn;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    level = (effect->radius << 12) / 2500;
    scale.vx = level;
    scale.vy = effect->height;
    scale.vz = level;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    desc = SCRATCH_MODEL;
    model = g_MagicRayModel1;
    if (effect->growth != 0) {
        model = g_MagicRayModel2;
    }
    SET_MODEL_DESC(desc, model, MODEL_SEMI_TRANS, 0x80, BLEND_ADD, 0);
    bright = 0x80;
    if (effect->frame > effect->step) {
        level = (effect->frame - effect->step) * 16;
        if (level > 0x80) {
            level = 0x80;
        }
        desc->color = bright - level;
    }
    g_MagicPrimBuffer = BattleModelAddPrims(desc, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= effect->step + 8) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->angle -= 0x20;
        if ((effect->height += effect->rise) > 0x1000) {
            effect->height = 0x1000;
        }
        effect->frame++;
    }
}

#define START_RAYS(fadeFrame, side, speed, ray, size)                                                                  \
    effect->step++;                                                                                                    \
    child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRays)];                                                 \
    child->step = fadeFrame;                                                                                           \
    child->pos = effect->pos;                                                                                          \
    child->angle = 0;                                                                                                  \
    child->turn = side;                                                                                                \
    child->radius = size;                                                                                              \
    child->growth = 0;                                                                                                 \
    child->height = 0;                                                                                                 \
    child->rise = speed;                                                                                               \
    child->kind = ray

void MagicUpdateQuakeAll(void) {
    MagicQuakeEffect* effect;
    MagicQuakeEffect* child;

    if (!g_BattlePaused) {
        effect = CURRENT_EFFECT;
        switch (effect->step) {
        case 0:
            if (effect->frame > 0) {
                START_RAYS(23, 0x100, 186, 1, effect->radius * 2);
            }
            break;
        case 1:
            if (effect->frame >= 5) {
                START_RAYS(25, 0x900, 195, 1, effect->radius * 2);
            }
            break;
        case 2:
            if (effect->frame >= 10) {
                START_RAYS(26, 0x100, 273, 1, effect->radius);
            }
            break;
        case 3:
            if (effect->frame >= 14) {
                START_RAYS(27, 0x900, 315, 1, effect->radius);
            }
            break;
        case 4:
            if (effect->frame >= 20) {
                effect->step++;
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlash)];
                child->pos.vx = effect->pos.vx + effect->radius;
                child->pos.vy = 0;
                child->pos.vz = effect->pos.vz + effect->radius - (effect->radius >> 2);
            }
            break;
        case 5:
            if (effect->frame >= 26) {
                effect->step++;
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlash)];
                child->pos.vx = effect->pos.vx - effect->radius - (effect->radius >> 2);
                child->pos.vy = 0;
                child->pos.vz = effect->pos.vz + effect->radius - (effect->radius >> 3);
            }
            break;
        case 6:
            if (effect->frame >= 30) {
                effect->step++;
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlash)];
                child->pos.vx = effect->pos.vx + (effect->radius >> 1);
                child->pos.vy = 0;
                child->pos.vz = effect->pos.vz - effect->radius - (effect->radius >> 3);
            }
            break;
        case 7:
            effect->step++;
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBreakingGround)];
            child->pos = effect->pos;
            child->radius = 0;
            child->growth = (effect->radius + 0x380) / 24;
            // fall through
        default:
            effect->startFrame = EFFECT_DONE;
            break;
        }
        effect->frame++;
    }
}

void MagicUpdateQuake(void) {
    MagicQuakeEffect* effect;
    MagicQuakeEffect* child;

    if (!g_BattlePaused) {
        effect = CURRENT_EFFECT;
        switch (effect->step) {
        case 0:
            if (effect->frame > 0) {
                START_RAYS(23, 0x100, 186, 0, effect->radius);
            }
            break;
        case 1:
            if (effect->frame >= 5) {
                START_RAYS(26, 0x900, 195, 0, effect->radius);
            }
            break;
        case 2:
            if (effect->frame >= 18) {
                effect->step++;
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawGround)];
                child->pos = effect->pos;
                child->radius = 0;
                child->growth = effect->radius / 6;
            }
            break;
        default:
            effect->startFrame = EFFECT_DONE;
            break;
        }
        effect->frame++;
    }
}

void MagicBeginAnimation(void) {
    MagicQuakeEffect* effect;
    s32 count;
    s32 target;
    s32 i;

    COUNT_TARGETS(i, count, (1 << i) & g_MagicTargets, target);
    effect = CURRENT_EFFECT;
    effect->startFrame = EFFECT_DONE;
    if (count == 1) {
        effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateQuake)];
        effect->step = 0;
        BattleGetPartPosition(target, FIRST_BONE(target), &effect->pos);
        effect->pos.vy = 0;
        effect->radius = g_BattleModels[target].collisionRadius + 0xE0;
        if (effect->radius > MAX_UNIT_RADIUS) {
            effect->radius = MAX_UNIT_RADIUS;
        }
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(g_MagicTargets), SFX_QUAIRA);
    } else {
        effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateQuakeAll)];
        effect->step = 0;
        BattleEntityGetCenter(g_MagicTargets, &effect->pos);
        effect->radius = 0x460;
        GROUND_WORK->model = g_MagicGroundModel;
        MagicBreakGround(GROUND_WORK);
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(g_MagicTargets), 0xD4);
    }
}

void MagicStart(s32 targetMask, s32 unusedCaster) {
    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicBeginAnimation);
    g_MagicTargets = targetMask;
}
