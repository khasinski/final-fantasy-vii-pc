//! PSYQ=3.3 CC1=2.7.2
// Emerald Beam of Emerald WEAPON: balls of light, spheres and rays around the place that shoots, then orbs that fly to
// the targets with a trail and explode. A ring goes out with every other orb.
#include "wep3.h"
#include "draw_model.h"
#include "geometry.h"

#define WAVE_FADE_FRAME 4
#define SPHERE_FADE_FRAME 36

extern SpriteRenderDesc g_MagicBlast;
extern SpriteRenderDesc g_MagicOrb;
extern SpriteRenderDesc g_MagicRay;
extern s32 g_MagicGlowModel[];
extern s32 g_MagicWaveModel[];
extern s32 g_MagicSphereModel[];
extern VECTOR g_MagicDown; // the way the picture of a ray lies before it is turned

// The glow that grows and fades where the orbs come from, just before the first of them
void MagicDrawGlow(void) {
    MagicWeaponEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation; // unused, like the two below: left over, MagicDrawBurst in mortar.c has them for its model
    MATRIX world;
    MATRIX view;

    BattleSetBillboardMatrix(&effect->pos, effect->size, -(effect->size >> 4));
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicGlowModel, MODEL_DEPTH_CUE | MODEL_SEMI_TRANS, 0, 0, 0);
    if (effect->frame > 0) {
        SCRATCH_MODEL->color = (effect->frame - 1) * (0x1000 / 5);
    }
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 6) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->size += effect->growth;
        if (effect->size > 0x7000) {
            effect->size = 0x7000;
        }
        effect->growth += effect->growth >> 3;
        effect->frame++;
    }
}

// An explosion at the target, some frames after its orb has arrived
void MagicDrawBlast(void) {
    MagicWeaponEffect* effect = CURRENT_EFFECT;

    if (effect->delay > 0) {
        if (!g_BattlePaused) {
            effect->delay--;
        }
        return;
    }
    g_MagicBlast.frameIndex = effect->frame;
    BattleSetBillboardMatrix(&effect->pos, effect->size, -(effect->size >> 3));
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBlast, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 15) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// The orb and its trail: the same picture at each point, larger from the oldest to the newest.
void MagicDrawOrb(void) {
    s32 size = ORB_SIZE;
    s32 i = 0;
    MagicWeaponEffect* effect = CURRENT_EFFECT;
    MagicTrail* trail = &g_MagicTrails[effect->trail];
    SVECTOR* points = g_MagicTrailPoints[effect->trail];
    s32 index = trail->read;
    SVECTOR unused[2]; // the original reserves this space

    for (; i < trail->count; i++) {
        if (index >= trail->length) {
            index = 0;
        }
        // The cast is needed by the compiler: without it, or with an s16, the code differs.
        BattleSetBillboardMatrix(trail->points[index], (s16)size, -(size >> 4));
        g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicOrb, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
        index++;
        size += size / 3;
    }
    if (effect->frame >= 11) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        points[trail->write] = effect->pos;
        MagicTrailPush(trail, &points[trail->write]);
        if (effect->frame < ORB_FLIGHT_FRAMES) {
            effect->pos.vx += effect->velocity.vx;
            effect->pos.vy += effect->velocity.vy;
            effect->pos.vz += effect->velocity.vz;
        }
        effect->frame++;
    }
}

// A flat ring that stays where the orbs come from, faces the targets, grows and fades
void MagicDrawWave(void) {
    MagicWeaponEffect* effect = CURRENT_EFFECT;
    SVECTOR unused; // the original reserves this space
    MATRIX matrix;
    VECTOR scale;
    VECTOR axis;

    MagicRotateAboutAxis(MagicGetRotationAxis(&g_MagicForward, &g_MagicDirection, &axis), &matrix, &axis);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    scale.vx = scale.vy = scale.vz = effect->size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicWaveModel, MODEL_DEPTH_CUE | MODEL_NO_CULL | MODEL_SEMI_TRANS, 0, 0, 0);
    if (effect->frame >= WAVE_FADE_FRAME) {
        SCRATCH_MODEL->color = (effect->frame - WAVE_FADE_FRAME) * (0x1000 / 6);
    }
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 10) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->size += effect->growth;
        effect->growth += effect->growth >> 4;
        effect->frame++;
    }
}

// A ray from where the orbs come from later: gets longer, first wider and then thin again.
void MagicDrawRay(void) {
    MagicRayEffect* effect = (MagicRayEffect*)CURRENT_EFFECT;
    MATRIX matrix;
    VECTOR scale;
    VECTOR direction;
    VECTOR axis;

    direction = effect->direction;
    MagicRotateAboutAxis(MagicGetRotationAxis(&g_MagicDown, &direction, &axis), &matrix, &axis);
    matrix.t[0] = g_MagicCasterPos.vx;
    matrix.t[1] = g_MagicCasterPos.vy;
    matrix.t[2] = g_MagicCasterPos.vz;
    scale.vx = scale.vz = effect->width;
    scale.vy = effect->length;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicRay, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 10) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->frame < RAY_WIDEN_FRAMES) {
            effect->width += effect->widthSpeed;
        } else {
            effect->width -= effect->widthSpeed;
            effect->widthSpeed += effect->widthSpeed >> 5;
            if (effect->width < 0) {
                effect->width = 0;
            }
        }
        effect->length += effect->lengthSpeed;
        effect->lengthSpeed += effect->lengthSpeed >> 5;
        if (effect->length > 0x7000) {
            effect->length = 0x7000;
        }
        effect->frame++;
    }
}

// A sphere that turns, slower and slower, about two axes, grows and fades.
void MagicDrawSphere(void) {
    MagicWeaponEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;

    if (effect->delay > 0) {
        if (!g_BattlePaused) {
            effect->delay--;
        }
        return;
    }
    rotation.vx = effect->velocity.vx;
    rotation.vy = 0;
    rotation.vz = effect->velocity.vz;
    PLACE_MODEL(rotation, matrix, scale, effect->pos, effect->size);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicSphereModel, MODEL_SEMI_TRANS, 0x80, BLEND_ADD, 0);
    if (effect->frame >= SPHERE_FADE_FRAME) {
        SCRATCH_MODEL->color = 0x80 - (effect->frame - SPHERE_FADE_FRAME) * 16;
    }
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 44) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->velocity.vx += effect->velocity.vy;
        effect->velocity.vz += effect->velocity.pad;
        effect->velocity.vy--;
        if (effect->velocity.vy <= 0) {
            effect->velocity.vy = 1;
        }
        effect->velocity.pad--;
        if (effect->velocity.pad <= 0) {
            effect->velocity.pad = 1;
        }
        if (effect->frame < effect->growFrames) {
            effect->size += effect->growth;
        }
        effect->frame++;
    }
}
