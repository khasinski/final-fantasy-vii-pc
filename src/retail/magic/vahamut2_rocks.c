//! PSYQ=3.3 CC1=2.6.3
#include "vahamut2.h"

extern ModelRenderDesc g_MagicRockDesc;
extern ModelWork* g_MagicRockWork;
extern SVECTOR* g_MagicRockSpot;

// A rock that falls until it is level with the battlefield, and darkens in its last frames
void MagicDrawRock(void) {
    Vahamut2Effect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 t;

    if (frame < 20) {
        g_MagicRockDesc.flags = MODEL_DEPTH_CUE;
        g_MagicRockDesc.color = 0;
    } else {
        frame -= 20;
        if (frame < 5) {
            g_MagicRockDesc.flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
            t = (frame << 12) / 5;
            g_MagicRockDesc.color = t;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }
    if (effect->fade) {
        t = 0x1000 - g_MagicRockDesc.color;
        g_MagicRockDesc.color = FP12_ONE - ((t * (FP12_ONE - effect->fade)) >> 12);
    }
    // Not shifted as for the rocks that fall back later: the turn jumps back after 1/16 of a circle.
    g_MagicRockWork->rotation.vx = effect->spin.x;
    g_MagicRockWork->rotation.vy = effect->spin.y;
    g_MagicRockWork->rotation.vz = effect->spin.z;
    RotMatrixYXZ(&g_MagicRockWork->rotation, &g_MagicRockWork->matrix);
    PLACE_SCENE_MODEL(g_MagicRockWork, effect->pos.vx, effect->pos.vy, effect->pos.vz, effect->scale);
    SetFarColor(0, 0, 0);
    g_MagicRockDesc.model = g_MagicRockModels[effect->startFrame];
    g_BattlePrim = BattleModelAddPrims(&g_MagicRockDesc, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        if (effect->pos.vy > 0) {
            effect->startFrame = EFFECT_DONE;
            return;
        }
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vy += 50;
        effect->spin.x += 8;
        effect->spin.y += 32;
        effect->spin.z += 48;
    }
}

// Rocks fall from the rising ground.
void MagicSpawnRocks(void) {
    Vahamut2Effect* effect = CURRENT_EFFECT;
    Vahamut2Effect* child;
    s32 frame;
    s32 height;
    s32 count;
    s32 fade;
    s32 angle;
    s32 speed;
    s32 i;

    if (!g_BattlePaused) {
        frame = effect->frame;
        if (frame < 25) {
            height = frame * -111;
            count = 5;
            fade = 0;
        } else {
            frame -= 25;
            if (frame < 20) {
                effect->frame++;
                return;
            }
            frame -= 20;
            if (frame < 75) {
                height = -(frame * 200);
                count = 1;
                fade = 0x200;
            } else {
                effect->startFrame = EFFECT_DONE;
                return;
            }
        }
        for (i = 0; i < count; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRock)];
            child->startFrame = rand() % 3;
            angle = rand() & 0xFFF;
            g_MagicRockSpot->vx = (rsin(angle) * 4000) >> 12;
            g_MagicRockSpot->vz = (rcos(angle) * 4000) >> 12;
            // From here on it is the distance from the middle, and the direction of the flight.
            angle = rand() & 0xFFF;
            child->pos.vx = (g_MagicRockSpot->vx * angle) >> 12;
            child->pos.vy = height + (((FP12_ONE - angle) * 4000) >> 12);
            child->pos.vz = (g_MagicRockSpot->vz * angle) >> 12;
            speed = rand() % 100;
            child->velocity.vx = (speed * rsin(angle)) >> 12;
            child->velocity.vy = 0;
            child->velocity.vz = (speed * rcos(angle)) >> 12;
            child->scale = rand() % 256 + 0x100;
            *(u32*)&child->spin = rand() & 0xFFFFFF; // rand has 15 bits: z starts at 0
            child->fade = fade;
        }
        effect->frame++;
    }
}
