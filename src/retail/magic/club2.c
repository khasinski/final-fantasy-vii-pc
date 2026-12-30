//! PSYQ=3.3 CC1=2.6.3
#include "club2.h"
#include "draw_model.h"

#define LIGHT_FRAMES 54 // of what shines over the caster
#define LIGHT_FADE_FRAMES 8
#define RAYS 5
#define HIT_FRAME 55
#define CLUB_FRAMES 60

// The stage is dark while the clubs fly. In frames of the card.
#define DARKEN_FRAME 78
#define LIGHTEN_FRAME 142

extern s32 g_MagicGlowModel[];
extern s32 g_MagicHaloModel[];
extern s32* g_MagicSwirlModels[10];
extern VECTOR g_MagicRayForward;
extern VECTOR g_MagicFaceForward;
extern SpriteRenderDesc g_MagicRay;
extern SpriteRenderDesc g_MagicThinRay;
extern SpriteRenderDesc g_MagicSpark;
MATRIX g_MagicFacing; // towards the camera

#define DRAW_RAY(function, ray, firstFrames)                                                                           \
    void function(void) {                                                                                              \
        MagicClubEffect* effect = &CLUB_EFFECTS[g_BattleEffectCursor];                                                 \
        SVECTOR rotation;                                                                                              \
        MATRIX matrix;                                                                                                 \
        MATRIX turn;                                                                                                   \
        VECTOR scale;                                                                                                  \
        VECTOR delta;                                                                                                  \
        VECTOR axis;                                                                                                   \
        s32 length;                                                                                                    \
        u8 level;                                                                                                      \
                                                                                                                       \
        rotation.vx = 0;                                                                                               \
        rotation.vy = 0;                                                                                               \
        rotation.vz = 0;                                                                                               \
        RotMatrix(&rotation, &matrix);                                                                                 \
        matrix.t[0] = effect->pos.vx;                                                                                  \
        matrix.t[1] = effect->pos.vy;                                                                                  \
        matrix.t[2] = effect->pos.vz;                                                                                  \
        MulMatrix2(&g_MagicFacing, &matrix);                                                                           \
        delta.vx = effect->velocity.vx - effect->pos.vx;                                                               \
        delta.vy = effect->velocity.vy - effect->pos.vy;                                                               \
        delta.vz = effect->velocity.vz - effect->pos.vz;                                                               \
        length = SquareRoot0(VectorNormal(&delta, &delta));                                                            \
        MagicRotateAboutAxis(MagicGetRotationAxis(&g_MagicRayForward, &delta, &axis), &turn, &axis);                   \
        MulMatrix2(&turn, &matrix);                                                                                    \
        scale.vx = scale.vz = 0x2000;                                                                                  \
        scale.vy = (length << 12) / 1920;                                                                              \
        if (scale.vy > 0x7FFF) {                                                                                       \
            scale.vy = 0x7FFF;                                                                                         \
        }                                                                                                              \
        ScaleMatrix(&matrix, &scale);                                                                                  \
        CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);                                                            \
        SetRotMatrix(&matrix);                                                                                         \
        SetTransMatrix(&matrix);                                                                                       \
        if (effect->frame < firstFrames) {                                                                             \
            ray.frameIndex = effect->frame;                                                                            \
        } else {                                                                                                       \
            ray.frameIndex = (effect->frame - firstFrames) % 4 + firstFrames;                                          \
        }                                                                                                              \
        if (effect->frame >= 36) {                                                                                     \
            level = 128 - (effect->frame - 36) * 10;                                                                   \
        } else {                                                                                                       \
            level = 128;                                                                                               \
        }                                                                                                              \
        ray.color.r = ray.color.g = ray.color.b = level;                                                               \
        g_MagicPrimBuffer = BattleSpriteAnimAdd(&ray, g_CurrentDb->ot, 12, g_MagicPrimBuffer);                               \
        if (effect->frame >= 48) {                                                                                     \
            effect->startFrame = EFFECT_DONE;                                                                          \
        }                                                                                                              \
        if (!g_BattlePaused) {                                                                                         \
            effect->frame++;                                                                                           \
        }                                                                                                              \
    }

DRAW_RAY(MagicDrawRay, g_MagicRay, 12)
DRAW_RAY(MagicDrawThinRay, g_MagicThinRay, 4)

void MagicDrawSpark(void) {
    MagicClubEffect* effect = &CLUB_EFFECTS[g_BattleEffectCursor];

    g_MagicSpark.frameIndex = effect->frame;
    BattleSetBillboardMatrix(&effect->pos, effect->size, -(effect->size >> 4));
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSpark, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 3) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicDrawGlow(void) {
    MagicClubEffect* effect = &CLUB_EFFECTS[g_BattleEffectCursor];
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    ModelRenderDesc* model;

    rotation.vx = effect->pitch;
    rotation.vy = effect->roll;
    rotation.vz = 0;
    PLACE_MODEL(rotation, matrix, scale, effect->pos, effect->size);
    model = SCRATCH_MODEL;
    model->model = g_MagicGlowModel;
    SCRATCH_MODEL->flags = MODEL_DEPTH_CUE | MODEL_NO_CULL | MODEL_SEMI_TRANS;
    SCRATCH_MODEL->uvOffset = 0;
    SCRATCH_MODEL->tpage = 0;
    SCRATCH_MODEL->clut = 0;
    if (effect->frame < LIGHT_FADE_FRAMES) {
        SCRATCH_MODEL->color = 0x1000 - effect->frame * 512;
    } else if (effect->frame >= LIGHT_FRAMES - LIGHT_FADE_FRAMES) {
        SCRATCH_MODEL->color = (effect->frame - (LIGHT_FRAMES - LIGHT_FADE_FRAMES)) * 512;
    } else {
        SCRATCH_MODEL->color = 0;
    }
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(model, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= LIGHT_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->pitch += effect->pitchSpin;
        effect->roll += effect->rollSpin;
        effect->frame++;
    }
}

void MagicDrawSwirl(void) {
    MagicClubEffect* effect = &CLUB_EFFECTS[g_BattleEffectCursor];
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    ModelRenderDesc* model;

    rotation.vx = effect->pitch;
    rotation.vy = 0;
    rotation.vz = effect->roll;
    PLACE_MODEL(rotation, matrix, scale, effect->pos, effect->size);
    model = SCRATCH_MODEL;
    model->model = g_MagicSwirlModels[effect->frame % 10];
    SCRATCH_MODEL->flags = MODEL_NO_CULL | MODEL_SEMI_TRANS;
    SCRATCH_MODEL->uvOffset = 0;
    SCRATCH_MODEL->tpage = BLEND_ADD;
    SCRATCH_MODEL->clut = 0;
    if (effect->frame < LIGHT_FADE_FRAMES) {
        SCRATCH_MODEL->color = effect->frame * 24;
    } else if (effect->frame >= LIGHT_FRAMES - LIGHT_FADE_FRAMES) {
        SCRATCH_MODEL->color = 192 - (effect->frame - (LIGHT_FRAMES - LIGHT_FADE_FRAMES)) * 24;
    } else {
        SCRATCH_MODEL->color = 192;
    }
    g_MagicPrimBuffer = BattleModelAddPrims(model, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= LIGHT_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->pitch += effect->pitchSpin;
        effect->roll += effect->rollSpin;
        effect->frame++;
    }
}

void MagicDrawHalo(void) {
    MagicClubEffect* effect = &CLUB_EFFECTS[g_BattleEffectCursor];
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    ModelRenderDesc* model;
    s32 frame;

    rotation.vx = effect->pitch;
    rotation.vy = 0;
    rotation.vz = effect->roll;
    PLACE_MODEL(rotation, matrix, scale, effect->pos, effect->size);
    model = SCRATCH_MODEL;
    SET_MODEL_DESC(model, g_MagicHaloModel, MODEL_NO_CULL | MODEL_SEMI_TRANS, 128, BLEND_ADD, 0);
    frame = effect->frame % 6;
    if (frame < 3) {
        SCRATCH_MODEL->color = frame * 42;
    } else {
        SCRATCH_MODEL->color = 128 - (frame - 3) * 42;
    }
    g_MagicPrimBuffer = BattleModelAddPrims(model, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= LIGHT_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->pitch += effect->pitchSpin;
        effect->roll += effect->rollSpin;
        effect->frame++;
    }
}

// Lights shine where the card came from and send rays to the target, and clubs to places around it.
void MagicUpdateClub(void) {
    MagicClubEffect* effect = &CLUB_EFFECTS[g_BattleEffectCursor];
    MagicClubEffect* child;
    VECTOR delta;
    VECTOR axis;
    s32 radius;
    s32 width;
    s32 size;
    s32 scale;
    s32 half;
    s32 i;

    delta.vx = g_BattleCameraPos.vx - ((g_MagicCardOrigin.vx + effect->pos.vx) >> 1);
    delta.vy = 0;
    delta.vz = g_BattleCameraPos.vz - ((g_MagicCardOrigin.vz + effect->pos.vz) >> 1);
    VectorNormal(&delta, &delta);
    MagicRotateAboutAxis(MagicGetRotationAxis(&g_MagicFaceForward, &delta, &axis), &g_MagicFacing, &axis);
    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        child = &CLUB_EFFECTS[BattleEffectRegister(MagicDrawHalo)];
        child->pos = g_MagicCardOrigin;
        child->pitch = 0;
        child->pitchSpin = rand() % 72 + 64;
        child->roll = 0;
        child->rollSpin = rand() % 58 + 44;
        child->size = 0x5B6;
    }
    if (effect->frame == 0) {
        child = &CLUB_EFFECTS[BattleEffectRegister(MagicDrawSwirl)];
        child->pos = g_MagicCardOrigin;
        child->pitch = 224;
        child->pitchSpin = -(rand() % 30 + 24);
        child->roll = -100;
        child->rollSpin = rand() % 20 + 12;
        child->size = 0x560;
    }
    if (effect->frame == 0) {
        child = &CLUB_EFFECTS[BattleEffectRegister(MagicDrawGlow)];
        child->pos = g_MagicCardOrigin;
        child->pitch = 18;
        child->pitchSpin = -(rand() % 40 + 36);
        child->roll = 36;
        child->rollSpin = rand() % 32 + 22;
        child->size = 0x53B;
    }
    if (effect->frame == 6) {
        radius = effect->size;
        width = radius * 2;
        for (i = 0; i < RAYS; i++) {
            child = &CLUB_EFFECTS[BattleEffectRegister(MagicDrawRay)];
            child->pos = g_MagicCardOrigin;
            child->velocity = effect->pos;
            child->velocity.vx += rand() % width - radius;
            child->velocity.vy = 0;
            child->velocity.vz += rand() % width - radius;
        }
        for (i = 0; i < RAYS; i++) {
            child = &CLUB_EFFECTS[BattleEffectRegister(MagicDrawThinRay)];
            child->pos = g_MagicCardOrigin;
            child->velocity = effect->pos;
            child->velocity.vx += rand() % width - radius;
            child->velocity.vy = 0;
            child->velocity.vz += rand() % width - radius;
        }
    }
    if (effect->frame >= 10 && effect->frame < 50) {
        scale = 0xC80;
        width = effect->size;
        half = width >> 1;
        for (i = 0; i < 1; i++) {
            child = &CLUB_EFFECTS[BattleEffectRegister(MagicDrawSpark)];
            child->pos = effect->pos;
            child->pos.vx += rand() % width - half;
            child->pos.vy += rand() % width - half;
            child->pos.vz += rand() % width - half;
            child->size = (scale * (rand() % 0xE00 + 0xA00)) >> 12;
        }
    }
    if (effect->frame >= 14 && effect->frame < 40 && (effect->frame & 1)) {
        i = rand() % 4 + 12; // how many frames it flies
        radius = effect->size / 3 * 2;
        width = radius * 2;
        child = &CLUB_EFFECTS[BattleEffectRegister(MagicDrawRock)];
        child->pos = g_MagicCardOrigin;
        child->pos.pad = i;
        child->velocity = effect->pos;
        child->velocity.vx += rand() % width - radius;
        child->velocity.vy = 0;
        child->velocity.vz += rand() % width - radius;
        child->velocity.vx = (child->velocity.vx - child->pos.vx) / i;
        child->velocity.vy = (child->velocity.vy - child->pos.vy) / i;
        child->velocity.vz = (child->velocity.vz - child->pos.vz) / i;
        child->velocity.pad = rand() % 6;
        child->roll = 0;
        child->pitch = 0;
        child->pitchSpin = rand() % 96 + 48;
        child->rollSpin = child->pitchSpin >> 1;
        scale = rand() % 0xE00 + 0xA00;
        size = (scale * 0x6E4) >> 13;
        child->size = size;
        child->growth = size / i;
    }
    if (effect->frame == HIT_FRAME) {
        BattleQueueTargetImpact(g_MagicFirstTarget);
    }
    if (effect->frame >= CLUB_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicStartClub(s32 target, s32 caster) {
    MagicClubEffect* effect = &CLUB_EFFECTS[BattleEffectRegister(MagicUpdateClub)];
    SVECTOR head; // unused: left over, MagicCardResolve in dia1.c gets the height of its effect from it
    s32 radius;

    BattleGetPartPosition(target, FIRST_BONE(target), &effect->pos);
    radius = g_BattleModels[target].collisionRadius + 0x2A0;
    if (radius > MAX_UNIT_RADIUS) {
        radius = MAX_UNIT_RADIUS;
    }
    effect->size = radius;
    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_HEAD], &g_MagicCardOrigin);
    g_MagicCardOrigin.vy -= 504;
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), 0x1D9);
}

void MagicCardTrigger(void) {
    MagicCardEffect* effect = CURRENT_EFFECT;
    s32 level;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == CARD_RESOLVE_FRAME) {
        MagicStartClub(g_MagicFirstTarget, g_MagicCaster);
    }
    if (effect->frame < DARKEN_FRAME) {
        level = 0;
    } else if (effect->frame < CARD_RESOLVE_FRAME) {
        g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
        level = (effect->frame - DARKEN_FRAME) * 341;
    } else if (effect->frame >= LIGHTEN_FRAME) {
        level = 0x1000 - (effect->frame - LIGHTEN_FRAME) * 512;
    } else {
        level = 0x1000;
    }
    if (effect->frame >= LIGHTEN_FRAME + 8) {
        level = 0;
        effect->startFrame = EFFECT_DONE;
    }
    g_BattleStageTint.level = level;
    effect->frame++;
}
