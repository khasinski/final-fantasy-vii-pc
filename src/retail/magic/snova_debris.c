//! PSYQ=3.6 CC1=2.6.3
#include "snova.h"
#include <libc.h>

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity;
    s16 duration;
    s16 variant;
    s16 scale;
    s16 gravity;
    s16 pad1C[2];
} HOST_SLOT SuperNovaDebris;

extern SuperNovaDebris g_BattleEffectSlots[];
extern ModelRenderDesc g_SuperNovaDebris;
extern s32** g_SuperNovaDebrisMeshes[];
extern s16 g_SuperNovaDrag;

void MagicDrawSuperNovaDebris(void) {
    SuperNovaDebris* effect = CURRENT_EFFECT;
    MATRIX view;
    SVECTOR rotation;
    VECTOR scale;
    s16 frame;
    s16 duration;
    s16 left;

    rotation.vx = effect->frame * -256;
    rotation.vy = effect->frame * 100;
    rotation.vz = effect->frame * 20;
    RotMatrixYXZ(&rotation, &view);
    scale.vx = scale.vy = scale.vz = effect->scale;
    ScaleMatrix(&view, &scale);
    view.t[0] = effect->pos.vx;
    view.t[1] = effect->pos.vy;
    view.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &view, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_SuperNovaDebris.model = *g_SuperNovaDebrisMeshes[effect->variant];
    frame = effect->frame;
    duration = effect->duration;
    if (frame < duration - 8) {
        g_SuperNovaDebris.flags = 0;
        g_SuperNovaDebris.color = 128;
    } else {
        g_SuperNovaDebris.flags = MODEL_SEMI_TRANS;
        left = duration - frame;
        g_SuperNovaDebris.color = (u32)rsin(left * 128) >> 5;
    }
    g_BattlePrim = BattleModelAddPrims(&g_SuperNovaDebris, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->velocity.vx = (effect->velocity.vx * g_SuperNovaDrag) >> 12;
        effect->velocity.vy = (effect->velocity.vy * g_SuperNovaDrag) >> 12;
        effect->velocity.vz = (effect->velocity.vz * g_SuperNovaDrag) >> 12;
        effect->velocity.vy += effect->gravity;
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        if (++effect->frame == effect->duration) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicSpawnSuperNovaDebris(void) {
    SuperNovaDebris* effect = CURRENT_EFFECT;
    SuperNovaDebris* piece;
    s16 z;

    if (!g_BattlePaused) {
        if (effect->frame < 140) {
            if (!(effect->frame % 2)) {
                piece = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSuperNovaDebris)];
                z = rand() % 4000;
                piece->pos.vx = rand() % 6000 - 3000;
                piece->pos.vy = 0;
                piece->pos.vz = z - 1000;
                piece->velocity.vx = 0;
                piece->velocity.vy = -500 - rand() % 1500;
                piece->velocity.vz = 0;
                piece->scale = rand() % 14336 + 2048;
                piece->gravity = 0;
                piece->variant = rand() % 3;
                piece->duration = 20;
            }
        } else {
            g_SuperNovaDrag = 0xF00;
            if (!(effect->frame % 2)) {
                piece = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSuperNovaDebris)];
                piece->pos.vx = rand() % 10000 - 5000;
                piece->pos.vy = rand() % 500 - 500;
                piece->pos.vz = rand() % 2000 - 2000;
                piece->velocity.vx = 0;
                piece->velocity.vy = -50 - rand() % 200;
                piece->velocity.vz = 780 - rand() % 400;
                piece->scale = rand() % 11264 + 1024;
                piece->gravity = 0;
                piece->variant = rand() % 3;
                piece->duration = 20;
            }
        }
        if (++effect->frame == 220) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
