//! PSYQ=3.3 CC1=2.6.3
#include "alex.h"

#define DISC_GROW_FRAMES 5
#define DISC_FADE_FRAMES 0 // no fading: the disc is gone before it has its full size
#define SPIKE_GROW_FRAMES 5
#define SPIKE_FADE_FRAMES 5
#define SPIKES_PER_FRAME 3
#define SPIKE_SPAWN_FRAMES 3
#define PILLAR_FRAMES 25
#define PILLAR_FADE_FRAMES 10

typedef struct {
    MATRIX matrix;
    s32 pad20[3];
    VECTOR scale;
} AlexSpikeWork;

extern ModelRenderDesc g_MagicBlastDiscModel;
extern ModelRenderDesc g_MagicSpikeModel;
extern AlexSpikeWork* g_MagicSpikeWork;
extern ModelRenderDesc g_MagicPillarModel;
extern MATRIX g_MagicPillarMatrix;
extern MATRIX* g_MagicPillarWork;
extern SpriteRenderDesc g_MagicWhiteout;
extern MATRIX g_MagicWhiteoutMatrix;

// The flash that starts the explosion: a flat disc of light that faces the camera and grows.
void MagicDrawBlastDisc(void) {
    AlexEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 t;

    if (frame < DISC_GROW_FRAMES) {
        g_MagicBlastDiscModel.color = 0;
    } else {
        frame -= DISC_GROW_FRAMES;
        if (frame < DISC_FADE_FRAMES) {
            t = (frame << 12) / DISC_FADE_FRAMES; // never reached, but the original has the division by zero
            g_MagicBlastDiscModel.color = t;
        } else {
            effect->state = EFFECT_DONE;
            return;
        }
    }
    t = (effect->frame << 12) / DISC_GROW_FRAMES;
    MagicSetSpriteMatrix(&effect->pos, ((t * 0x5B00) >> 12) + 0x500, 0);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicBlastDiscModel, &g_CurrentDb->otFront[1], 0, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// A spike of light that widens to its full width and fades.
void MagicDrawSpike(void) {
    AlexEffect* effect = CURRENT_EFFECT;
    s32 frame;

    g_MagicSpikeWork->scale.vy = g_MagicSpikeWork->scale.vz = 0x1000;
    frame = effect->frame;
    if (frame < SPIKE_GROW_FRAMES) {
        g_MagicSpikeWork->scale.vx = (effect->scale * ((frame << 12) / SPIKE_GROW_FRAMES)) >> 12;
        g_MagicSpikeModel.color = 0;
    } else {
        frame -= SPIKE_GROW_FRAMES;
        if (frame < SPIKE_FADE_FRAMES) {
            g_MagicSpikeWork->scale.vx = effect->scale;
            g_MagicSpikeModel.color = (frame << 12) / SPIKE_FADE_FRAMES;
        } else {
            effect->state = EFFECT_DONE;
            return;
        }
    }
    RotMatrixYXZ(&effect->vel, &g_MagicSpikeWork->matrix);
    g_MagicSpikeWork->matrix.t[0] = effect->pos.vx;
    g_MagicSpikeWork->matrix.t[1] = effect->pos.vy;
    g_MagicSpikeWork->matrix.t[2] = effect->pos.vz;
    ScaleMatrix(&g_MagicSpikeWork->matrix, &g_MagicSpikeWork->scale);
    CompMatrix(&g_MagicView, &g_MagicSpikeWork->matrix, &g_MagicSpikeWork->matrix);
    SetRotMatrix(&g_MagicSpikeWork->matrix);
    SetTransMatrix(&g_MagicSpikeWork->matrix);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicSpikeModel, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// Puts spikes around the targets. Their vel holds the angles.
void MagicSpawnSpikes(void) {
    AlexEffect* effect = CURRENT_EFFECT;
    AlexEffect* spike;
    s32 angle;
    s32 i;

    if (!g_BattlePaused) {
        for (i = 0; i < SPIKES_PER_FRAME; i++) {
            spike = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSpike)];
            angle = (i * 0xE00) / SPIKES_PER_FRAME - 0x100 + rand() % 1194;
            spike->pos.vx = (rsin(angle) * 1000) >> 12;
            spike->pos.vy = 0;
            spike->pos.vz = ((rcos(angle) * 1000) >> 12) + ALEX_TARGET_Z;
            spike->vel.vx = -(rand() % 0x100 + 0x200);
            spike->vel.vy = angle;
            spike->vel.vz = 0;
            spike->scale = rand() % 0x1000 + 0x1000;
        }
        effect->frame++;
        if (effect->frame >= SPIKE_SPAWN_FRAMES) {
            effect->state = EFFECT_DONE;
        }
    }
}

// The pillar of fire over the targets: it grows all the time and fades in the end.
void MagicDrawPillar(void) {
    AlexEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 t;
    s32 rise;
    s32 i;

    if (frame < PILLAR_FRAMES - PILLAR_FADE_FRAMES) {
        g_MagicPillarModel.color = 0;
    } else {
        frame -= PILLAR_FRAMES - PILLAR_FADE_FRAMES;
        if (frame < PILLAR_FADE_FRAMES) {
            g_MagicPillarModel.color = (frame << 12) / PILLAR_FADE_FRAMES;
        } else {
            effect->state = EFFECT_DONE;
            return;
        }
    }
    t = (effect->frame << 12) / PILLAR_FRAMES;
    rise = t;
    for (i = 0; i < 4; i++) {
        rise = rsin(rise / 4);
    }
    t = ((rise * 0x600) >> 12) + ((t * 0xA00) >> 12);
    g_MagicPillarMatrix.m[0][0] = g_MagicPillarMatrix.m[2][2] = 0x2500;
    g_MagicPillarMatrix.m[1][1] = (t * 0x3500) >> 12;
    CompMatrix(&g_MagicView, &g_MagicPillarMatrix, g_MagicPillarWork);
    SetRotMatrix(g_MagicPillarWork);
    SetTransMatrix(g_MagicPillarWork);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicPillarModel, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// The animated sprite that covers the screen in the end.
void MagicDrawWhiteout(void) {
    AlexEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;

    if (frame >= WHITEOUT_FRAMES) {
        effect->state = EFFECT_DONE;
        return;
    }
    SetRotMatrix(&g_MagicWhiteoutMatrix);
    SetTransMatrix(&g_MagicWhiteoutMatrix);
    g_MagicWhiteout.frames = g_MagicWhiteoutFrames[frame];
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicWhiteout, &g_CurrentDb->otFront[1], 0, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}
