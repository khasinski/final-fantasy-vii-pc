//! PSYQ=3.3 CC1=2.6.3
#include "spark.h"

extern VECTOR g_MagicBeamFront;
extern VECTOR g_MagicBeamFace;
SpriteRenderDesc g_MagicBeamStart;
SpriteRenderDesc g_MagicBeamEnd;
extern SpriteRenderDesc g_MagicArcSprite;
extern SpriteRenderDesc g_MagicBurstSprite;
SVECTOR g_MagicSavedTrans[NUM_BATTLE_ACTOR];
MagicShake g_MagicShakes[NUM_BATTLE_ACTOR];

// A flat beam from the caster through the place of the task. It turns about its own axis to face the camera.
void MagicDrawBeam(void) {
    MagicSparkEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    SVECTOR nearest;
    MATRIX matrix;
    MATRIX aim; // first the yaw, then the pitch too
    VECTOR scale;
    VECTOR heading;
    VECTOR direction;
    VECTOR view;
    VECTOR axis;
    s32 distance;
    s32 value;

    heading.vx = effect->pos.vx - g_MagicCasterPos.vx;
    heading.vy = 0;
    heading.vz = effect->pos.vz - g_MagicCasterPos.vz;
    distance = VectorNormal(&heading, &heading);
    MagicRotateAboutAxis(MagicGetRotationAxis(&g_MagicBeamFront, &heading, &direction), &aim, &direction);
    direction.vx = effect->pos.vx - g_MagicCasterPos.vx;
    direction.vy = effect->pos.vy - g_MagicCasterPos.vy;
    direction.vz = effect->pos.vz - g_MagicCasterPos.vz;
    VectorNormal(&direction, &direction);
    MagicRotateAboutAxis(MagicGetRotationAxis(&heading, &direction, &view), &matrix, &view);
    MulMatrix2(&matrix, &aim);
    axis.vx = effect->pos.vx - g_MagicCasterPos.vx;
    axis.vy = effect->pos.vy - g_MagicCasterPos.vy;
    axis.vz = effect->pos.vz - g_MagicCasterPos.vz;
    view.vx = g_BattleCameraPos.vx - g_MagicCasterPos.vx;
    view.vy = g_BattleCameraPos.vy - g_MagicCasterPos.vy;
    view.vz = g_BattleCameraPos.vz - g_MagicCasterPos.vz;
    // The original divides by 4096, not by the length of `axis`: the point is only the nearest to the camera when the
    // beam is that long.
    value = (axis.vx * view.vx + axis.vy * view.vy + axis.vz * view.vz) >> 12;
    nearest = g_MagicCasterPos;
    nearest.vx += (value * direction.vx) >> 12;
    nearest.vy += (value * direction.vy) >> 12;
    nearest.vz += (value * direction.vz) >> 12;
    view.vx = g_BattleCameraPos.vx - nearest.vx;
    view.vy = g_BattleCameraPos.vy - nearest.vy;
    view.vz = g_BattleCameraPos.vz - nearest.vz;
    VectorNormal(&view, &view);
    value = MagicGetRotationAxis(&g_MagicBeamFace, &view, &axis);
    OuterProduct12(&direction, &view, &axis);
    if (axis.vy > 0) {
        value = -value;
    }
    rotation.vx = 0x400;
    rotation.vy = 0;
    rotation.vz = value;
    RotMatrixZYX(&rotation, &matrix);
    matrix.t[0] = g_MagicCasterPos.vx;
    matrix.t[1] = g_MagicCasterPos.vy;
    matrix.t[2] = g_MagicCasterPos.vz;
    MulMatrix2(&aim, &matrix);
    value = SquareRoot0(distance) * 2;
    scale.vy = value + value / 3; // a quarter longer than the way along the ground
    scale.vx = scale.vz = effect->size;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    if (effect->frame < 4) {
        g_MagicBeamStart.frameIndex = effect->frame;
        g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBeamStart, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    } else {
        // in frame 8 this is behind the four frames of the animation, where the data happens to hold no quads
        g_MagicBeamEnd.frameIndex = effect->frame - 4;
        g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBeamEnd, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    }
    if (effect->frame >= 8) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// Always faces the camera; half of them are mirrored by their yaw.
void MagicDrawArc(void) {
    MagicSparkEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;

    g_MagicArcSprite.frameIndex = effect->frame;
    g_MagicArcSprite.color.r = g_MagicArcSprite.color.g = g_MagicArcSprite.color.b = effect->growth;
    rotation.vx = 0;
    rotation.vy = effect->velocity.vx;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    scale.vx = scale.vy = scale.vz = effect->size;
    ScaleMatrix(&matrix, &scale);
    BattleSetMatrixPosition(&effect->pos, -(effect->size >> 1), &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicArcSprite, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 3) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicDrawBurst(void) {
    MagicSparkEffect* effect = CURRENT_EFFECT;

    g_MagicBurstSprite.frameIndex = effect->frame;
    g_MagicBurstSprite.color.r = g_MagicBurstSprite.color.g = g_MagicBurstSprite.color.b = effect->growth;
    BattleSetBillboardMatrix(&effect->pos, effect->size, -(effect->size >> 2));
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBurstSprite, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 7) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// Small arcs around the caster, and half as many bursts: none for a single arc.
// The original passes `effect`, but the function does not use it.
void MagicAddDischarge(MagicSparkEffect* effect, s32 count) {
    MagicSparkEffect* child;
    s32 radius;
    s32 size;
    s32 arcSize;
    s32 burstSize;
    s32 i;

    BattleGetPartPosition(g_MagicCaster, FIRST_BONE(g_MagicCaster), &g_MagicCasterPos);
    radius = g_MagicCasterPos.pad = g_BattleModels[g_MagicCaster].collisionRadius;
    arcSize = (radius << 12) / 430;
    burstSize = (radius << 12) / 350;
    size = radius * 2;
    for (i = 0; i < count; i++) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawArc)];
        child->pos = g_MagicCasterPos;
        child->pos.vx += rand() % size - radius;
        child->pos.vy += rand() % size - radius;
        child->pos.vz += rand() % size - radius;
        child->velocity.vx = rand() % 2 << 11;
        child->size = (arcSize * (rand() % 3584 + 0x500)) >> 12;
        child->growth = rand() % 64 + 80;
    }
    radius += 0x90;
    size = radius * 2;
    for (i = 0; i < count >> 1; i++) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBurst)];
        child->pos = g_MagicCasterPos;
        child->pos.vx += rand() % size - radius;
        child->pos.vy += rand() % size - radius;
        child->pos.vz += rand() % size - radius;
        child->size = (burstSize * (rand() % 3072 + 0x500)) >> 12;
        child->growth = rand() % 80 + 64;
    }
}

// Discharges around the caster during the whole attack, thickest in the middle. Then glows at the caster, beams and
// threads to the targets, which shake under flashes, and the hit when the scene lights up again.
void MagicUpdateAttack(void) {
    MagicSparkEffect* effect;
    MagicSparkEffect* child;
    VECTOR direction;
    VECTOR axis;
    MATRIX matrix;
    s32 value;
    s32 height;
    s32 scale;
    s32 size;
    s32 level;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->frame < 16) {
        if (effect->frame % 3 == 1) {
            MagicAddDischarge(effect, 1);
        }
    } else if (effect->frame < 25) {
        if (effect->frame & 1) {
            MagicAddDischarge(effect, 1);
        }
    } else if (effect->frame < 38) {
        MagicAddDischarge(effect, 1);
    } else if (effect->frame < 63) {
        MagicAddDischarge(effect, 2);
    } else if (effect->frame < 65) {
        MagicAddDischarge(effect, 1);
    } else if (effect->frame < 80) {
        if (effect->frame & 1) {
            MagicAddDischarge(effect, 1);
        }
    } else {
        if (effect->frame % 3 == 1) {
            MagicAddDischarge(effect, 1);
        }
    }
    if (effect->frame == 6) {
        BattleAkaoCommand(AKAO_PLAY_SLOT2, BattlePositionToStereoPan(&g_MagicCasterPos), 0x183);
    } else if (effect->frame == 38) {
        BattleAkaoCommand(AKAO_PLAY_SLOT1, AKAO_PAN_CENTER, 0x176);
    } else if (effect->frame == 65) {
        BattleAkaoCommand(AKAO_PLAY_SLOT2, BattlePositionToStereoPan(&g_MagicCasterPos), SFX_NULL);
    }
    if (effect->frame >= 37 && effect->frame < 57) {
        i = (effect->frame + 1) % 4;
        if (i == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawGlow)];
            child->pos = g_MagicCasterPos;
            child->size = 0;
            child->growth = (g_MagicCasterPos.pad << 12) / 900;
        }
    }
    if (effect->frame >= 40 && effect->frame < 56) {
        value = effect->size;
        height = effect->growth;
        size = value * 2;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBeam)];
        child->pos = effect->pos;
        child->pos.vx += rand() % size - value;
        child->pos.vy += rand() % (height * 2) - height;
        value = value / 3 * 2;
        size = value * 2;
        child->pos.vz += rand() % size - value;
        value = 0x1800;
        size = rand() % 4608 + 0xE00;
        child->size = (size * value) >> 12;
    }
    if (effect->frame >= 40 && effect->frame < 56) {
        value = effect->size;
        height = effect->growth;
        size = value * 2;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawThread)];
        child->pos = effect->pos;
        child->pos.vx += rand() % size - value;
        child->pos.vy += rand() % (height * 2) - height;
        value = value / 3 * 2;
        size = value * 2;
        child->pos.vz += rand() % size - value;
        child->pos.pad = rand() % 32 + 16;
        direction.vx = child->pos.vx - g_MagicCasterPos.vx;
        direction.vy = child->pos.vy - g_MagicCasterPos.vy;
        direction.vz = child->pos.vz - g_MagicCasterPos.vz;
        value = SquareRoot0(VectorNormal(&direction, &direction)) / 3;
        child->pos.vx += (value * direction.vx) >> 12;
        child->pos.vy += (value * direction.vy) >> 12;
        child->pos.vz += (value * direction.vz) >> 12;
        child->size = 8;
        child->growth = (rand() % 420 + 240) * 2;
        direction.vx = -child->pos.vy - child->pos.vz;
        direction.vy = child->pos.vx - child->pos.vz;
        direction.vz = child->pos.vx + child->pos.vy;
        VectorNormal(&direction, &direction);
        value = rand() % 0x1000;
        MagicRotateAboutAxis(value, &matrix, &axis); // the original never sets the axis
        ApplyMatrixLV(&matrix, &direction, &direction);
        child->velocity.vx = direction.vx;
        child->velocity.vy = direction.vy;
        child->velocity.vz = direction.vz;
        child->step = rand() % 8 + 10;
        child->growth /= child->step;
    }
    if (effect->frame >= 42 && effect->frame < 61) {
        value = effect->size;
        height = effect->growth;
        size = value * 2;
        scale = 0x1CCC;
        for (i = 0; i < 2; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlash)];
            child->pos = effect->pos;
            child->pos.vx += rand() % size - value;
            child->pos.vy += rand() % (height * 2) - height;
            child->pos.vz += rand() % size - value;
            child->size = (scale * (rand() % 0x1000 + 0x200)) >> 12;
            child->step = 0;
        }
        value = 32;
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((1 << i) & g_MagicTargets) {
                if (g_MagicShakes[i].count & 1) {
                    size = value;
                } else {
                    size = -value;
                }
                if (g_MagicShakes[i].phase & 1) {
                    size = -size;
                }
                g_BattleModels[i].rootTrans.vx = g_MagicSavedTrans[i].vx + size;
                g_MagicShakes[i].count++;
            }
        }
    }
    if (effect->frame < 8) {
        g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
        level = effect->frame * 320;
    } else if (effect->frame >= 72) {
        level = 0xA00 - (effect->frame - 72) * 320;
    } else {
        level = 0xA00;
    }
    if (effect->frame == 75) {
        HIT_TARGETS();
    }
    if (effect->frame >= 80) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((1 << i) & g_MagicTargets) {
                g_BattleModels[i].rootTrans = g_MagicSavedTrans[i];
            }
        }
        level = 0;
        effect->startFrame = EFFECT_DONE;
    }
    g_BattleStageTint.level = level;
    effect->frame++;
}

void MagicBeginAnimation(void) {
    MagicSparkEffect* effect;
    s32 i;

    effect = CURRENT_EFFECT;
    effect->startFrame = EFFECT_DONE;
    BattleGetPartPosition(g_MagicCaster, FIRST_BONE(g_MagicCaster), &g_MagicCasterPos);
    g_MagicCasterPos.pad = g_BattleModels[g_MagicCaster].collisionRadius;
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateAttack)];
    BattleEntityGetCenter(g_MagicTargets, &effect->pos);
    effect->pos.vy = -864;
    effect->size = 0xD80;
    effect->growth = 0x5A0;
    effect->step = 0;
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        if ((1 << i) & g_MagicTargets) {
            g_MagicSavedTrans[i] = g_BattleModels[i].rootTrans;
            g_MagicShakes[i].phase = rand();
            g_MagicShakes[i].count = 0;
        }
    }
}

void MagicStart(s32 targets, s32 caster) {
    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicBeginAnimation);
    g_MagicTargets = targets;
    g_MagicCaster = caster;
}
