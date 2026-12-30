//! PSYQ=3.3 CC1=2.6.3
#include "vahamut2.h"

extern ModelRenderDesc g_MagicImpactDesc;
extern SVECTOR g_MagicImpactPos;
extern ModelRenderDesc g_MagicFallingRockDesc;
extern ModelWork* g_MagicFallingRockWork;
extern SVECTOR* g_MagicFallWork;
extern ScreenRayWork* g_MagicFallRayWork;

// The flash where the targets come from
void MagicDrawImpact(void) {
    Vahamut2Effect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s16 scale;

    if (frame < 15) {
        g_MagicImpactDesc.color = 0;
    } else {
        frame -= 15;
        if (frame < 15) {
            g_MagicImpactDesc.color = (frame << 12) / 15;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }
    scale = ((MagicEaseCamera((effect->frame << 12) / 30, -0x210) * 0x4B00) >> 12) + 0x500;
    MagicSetSpriteMatrix(&g_MagicImpactPos, scale, 0);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicImpactDesc, &g_CurrentDb->ot[0xFFC], 0, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// Everything falls along the same slope: x at the height y.
s32 MagicFallOffsetX(s32 y) { return (y * -FALL_WAY) / -FALL_HEIGHT; }

// A rock that falls back to the ground together with the targets
void MagicDrawFallingRock(void) {
    Vahamut2Effect* effect = CURRENT_EFFECT;

    g_MagicFallingRockWork->rotation.vx = effect->spin.x << 4;
    g_MagicFallingRockWork->rotation.vy = effect->spin.y << 4;
    g_MagicFallingRockWork->rotation.vz = effect->spin.z << 4;
    RotMatrixYXZ(&g_MagicFallingRockWork->rotation, &g_MagicFallingRockWork->matrix);
    PLACE_SCENE_MODEL(g_MagicFallingRockWork, effect->pos.vx + MagicFallOffsetX(effect->pos.vy), effect->pos.vy,
                      effect->pos.vz, effect->scale);
    g_MagicFallingRockDesc.model = g_MagicRockModels[effect->startFrame];
    g_BattlePrim = BattleModelAddPrims(&g_MagicFallingRockDesc, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->pos.vy += effect->velocity.vy;
        if (effect->pos.vy >= 0) {
            effect->startFrame = EFFECT_DONE;
            return;
        }
        effect->velocity.vy = ((effect->velocity.vy * 63) >> 6) + 60;
        effect->frame++;
        effect->spin.x += 1;
        effect->spin.y += 8;
        effect->spin.z += 16;
    }
}

// Six rocks a frame, high above the battlefield
void MagicSpawnFallingRocks(void) {
    Vahamut2Effect* effect = CURRENT_EFFECT;
    Vahamut2Effect* child;
    s32 i;

    if (!g_BattlePaused) {
        for (i = 0; i < 6; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFallingRock)];
            child->startFrame = rand() % 3;
            child->pos.vx = rand() % 4000 - 2000;
            child->pos.vy = -FALL_HEIGHT;
            child->pos.vz = rand() % 4000 - 2000;
            child->velocity.vy = rand() % 100;
            child->scale = rand() % 496 + 80;
            *(u32*)&child->spin = rand() & 0xFFFFFF; // rand has 15 bits: z starts at 0
        }
        if (++effect->frame >= 10) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Carries a fighter up with the ground and lets it fall back at the end.
void MagicMoveFighter(void) {
    Vahamut2Effect* effect = CURRENT_EFFECT;
    BattleModel* model = &g_BattleModels[effect->startFrame];
    s32 frame;
    s32 t;

    if (!g_BattlePaused) {
        if (effect->frame == 0) {
            effect->pos.vx = model->rootTrans.vx;
            effect->pos.vy = model->rootTrans.vy;
            effect->pos.vz = model->rootTrans.vz;
        }
        frame = effect->frame;
        if (frame < RISE_FRAMES) {
            t = (frame << 12) / RISE_FRAMES;
            model->rootTrans.vy = -(t * 5000) >> 12;
        } else if ((frame -= RISE_FRAMES) < CLIMB_FRAMES) {
            t = (frame << 12) / CLIMB_FRAMES;
            model->rootTrans.vy = -(t * 20000) >> 12;
        } else if ((frame -= CLIMB_FRAMES) < SKY_FRAMES) {
            if (frame == 0) {
                model->rootTrans.vy = 0;
            }
        } else if ((frame -= SKY_FRAMES) < BREAK_FRAMES) {
            // stays in its place while the ground breaks
        } else if ((frame -= BREAK_FRAMES) < FALL_FRAMES) {
            if (frame == 0) {
                effect->velocity.vy = 0;
                model->rootTrans.vy -= FALL_HEIGHT;
            }
            if (model->rootTrans.vy < 0) {
                model->rootTrans.vy += effect->velocity.vy;
                effect->velocity.vy = ((effect->velocity.vy * 63) >> 6) + 60;
                g_MagicFallWork->vx = MagicFallOffsetX(model->rootTrans.vy);
                g_MagicFallWork->vy = 0;
                g_MagicFallWork->vz = 0;
                ApplyMatrixSV(&g_MagicPlace, g_MagicFallWork, g_MagicFallWork);
                model->rootTrans.vx = effect->pos.vx + g_MagicFallWork->vx;
                model->rootTrans.vz = effect->pos.vz + g_MagicFallWork->vz;
            } else {
                model->rootTrans.vy = 0;
            }
        } else {
            model->rootTrans = effect->pos;
            effect->startFrame = EFFECT_DONE;
            return;
        }
        effect->frame++;
    }
}

void MagicStartFighter(s32 actor, s32 callbackArg) {
    g_BattleEffectSlots[BattleEffectRegister(MagicMoveFighter)].startFrame = actor;
}

// A ray of the flash above the falling rocks
void MagicDrawFallRay(void) {
    Vahamut2Ray* ray = (Vahamut2Ray*)CURRENT_EFFECT;
    s32 frame = ray->frame;
    s32 t;
    POLY_G3* prim;

    if (frame < 5) {
        t = (frame << 12) / 5;
        g_MagicFallRayWork->scale.vx = (ray->width * t) >> 12;
    } else {
        frame -= 5;
        if (frame < 0) { // never: the part of full length has no frames
            g_MagicFallRayWork->scale.vx = ray->width;
        } else if (frame < 5) {
            t = (frame << 12) / 5;
            g_MagicFallRayWork->scale.vx = (ray->width * (FP12_ONE - t)) >> 12;
        } else {
            ray->startFrame = EFFECT_DONE;
            return;
        }
    }
    PROJECT_RAY(g_MagicFallRayWork, ray, prim, G3_CODE_TRANS | 0x808080, G3_CODE_TRANS | 0x208080);
    AddPrim(&g_CurrentDb->ot[0xFFD], prim);
    if (!g_BattlePaused) {
        ray->frame++;
        if (ray->frame + ray->startFrame >= 40) {
            ray->startFrame = EFFECT_DONE;
        }
    }
}

// One ray a frame where the fall begins
void MagicSpawnFallRays(void) {
    Vahamut2Effect* effect = CURRENT_EFFECT;
    Vahamut2Ray* ray;
    s32 rate;

    if (!g_BattlePaused) {
        rate = ONE_PIECE;
        ADD_FRACTION(rate, effect->frame);
        while (rate >= ONE_PIECE) {
            ray = (Vahamut2Ray*)&g_BattleEffectSlots[BattleEffectRegister(MagicDrawFallRay)];
            ray->startFrame = effect->frame;
            ray->pos.vx = -FALL_WAY;
            ray->pos.vy = -FALL_HEIGHT;
            ray->pos.vz = 0;
            ray->rotation.vx = ray->rotation.vy = 0;
            ray->rotation.vz = rand() % 0x800 - 0x200;
            ray->width = rand() % 0x1000 + 0x800;
            rate -= ONE_PIECE;
        }
        if (++effect->frame >= 40) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
