//! PSYQ=3.3 CC1=2.6.3
#include "hades.h"
#include "draw_model.h"

extern SpriteRenderDesc g_MagicSmokeDesc;
extern MATRIX g_MagicSmokeMat;
extern RECT g_MagicPaletteRect;
extern s32 g_MagicBurstModel[];

#define SMOKE_FRAMES 16
#define BURST_LAST_FRAME 14
#define BURST_FADE 8 // the last frame in which a burst has its full brightness
#define BURST_SPIN 0 // a burst does not turn

// The smoke that rises out of the cauldron until Hades leaves. The palette it loads in each frame is not its own: it
// is that of the brew in the cauldron, a part of the model of Hades.
void MagicUpdateSmoke(void) {
    MATRIX screen;
    HadesSmokeEffect* slot = &CURRENT_EFFECT->smoke;
    HadesSmokeParticle* particles = g_MagicParticles->smoke;
    HadesSmokeParticle* p;
    s32 i;
    s32 j;
    s32 count;
    s32 angle;
    s32 speed;

    for (i = 0; i < HADES_SMOKE_COUNT; i++) {
        p = &particles[i];
        if (p->active) {
            g_MagicSmokeDesc.frameIndex = p->frame;
            PRIM_WORD(g_MagicSmokeDesc.color) = g_MagicSmokeColors[p->color];
            g_MagicSmokeMat.m[0][0] = g_MagicSmokeMat.m[1][1] = g_MagicSmokeMat.m[2][2] = p->scale;
            g_MagicSmokeMat.t[0] = p->x;
            g_MagicSmokeMat.t[1] = p->y;
            g_MagicSmokeMat.t[2] = p->z;
            CompMatrix(&g_MagicCauldronWorldMat, &g_MagicSmokeMat, &screen);
            SetRotMatrix(&g_MagicSmokeMat);
            SetTransMatrix(&screen);
            g_BattlePrim = BattleSpriteAnimAdd(&g_MagicSmokeDesc, g_CurrentDb->ot, 12, g_BattlePrim);
            if (!g_BattlePaused) {
                p->x += p->vx;
                p->y += p->vy;
                p->z += p->vz;
                p->vx -= p->vx >> 4;
                p->vz -= p->vz >> 4;
                p->scale -= p->shrink;
                p->vy += p->gravity;
                if (p->frame < 5) {
                    p->gravity++;
                }
                if (p->frame >= SMOKE_FRAMES - 1 || p->scale < 0) {
                    p->active = 0;
                }
                p->frame++;
            }
        }
    }

    if (!g_BattlePaused) {
        s32 scale = 3640;

        BattleEnqueueLoadImage(&g_MagicPaletteRect, (u32*)g_MagicPalettes[slot->frame % HADES_BREW_PALETTES]);
        if (g_MagicFinished < 0) {
            slot->startFrame = EFFECT_DONE;
        }
        count = rand() % 6 + 6;
        for (i = 0; i < count; i++) {
            for (j = 0; j < HADES_SMOKE_COUNT; j++) {
                if (!particles[j].active) {
                    break;
                }
            }
            if (j >= HADES_SMOKE_COUNT) {
                break;
            }
            particles[j].active = 1;
            particles[j].frame = 0;
            angle = rand() % 4096;
            speed = rand() % 90 + 180;
            particles[j].x = (rcos(angle) * speed) >> 12;
            particles[j].y = -(rand() % 30 + 28);
            particles[j].z = -((rsin(angle) * speed) >> 12);
            particles[j].shrink = rand() % 16 + 8;
            speed = rand() % 26 + 55;
            particles[j].vx = (rcos(angle) * speed) >> 12;
            particles[j].vy = -(rand() % 12 + 24);
            particles[j].vz = -((rsin(angle) * speed) >> 12);
            particles[j].gravity = rand() % 6 + 4;
            particles[j].color = rand() % HADES_SMOKE_COLORS;
            angle = rand() % 1664 + 2112;
            particles[j].scale = (scale * angle) >> 12;
        }
        slot->frame++;
    }
}

void MagicStartSmoke(void) {
    s32 i;

    CURRENT_EFFECT->base.startFrame = EFFECT_DONE;
    BattleEffectRegister(MagicUpdateSmoke);
    for (i = HADES_SMOKE_COUNT - 1; i >= 0; i--) {
        g_MagicParticles->smoke[i].active = 0;
    }
}

// Puts the model of Hades on the stage, facing the targets.
void MagicSpawnModel(void) {
    EffectSlot* slot;
    BattleEvent* event;
    s32 z;

    if (!g_BattlePaused) {
        slot = &CURRENT_EFFECT->base;
        if (slot->frame == 26) {
            event = BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_START);
            event->pos.vx = 0;
            event->pos.vy = -440;
            z = g_MagicStageMat.t[2];
            event->pos.vz = g_MagicStageRot.vy != 0 ? z - 875 : z + 875;
            event->u.rotY = g_MagicStageRot.vy;
            g_BattleModels[EFFECT_MODEL_SLOT].scale = 0xE00;
            BattleEffectRegister(MagicStartSmoke);
            slot->startFrame = EFFECT_DONE;
        }
        slot->frame++;
    }
}

// A burst that shoots up out of the cauldron, slower and slower, and goes dark.
void MagicDrawBurst(void) {
    SVECTOR rot;
    MATRIX mat;
    VECTOR scale;
    HadesSmokeEffect* slot = &CURRENT_EFFECT->smoke;
    ModelRenderDesc* desc;

    if (g_MagicFinished < 0) {
        slot->startFrame = EFFECT_DONE;
        return;
    }
    rot.vx = 0;
    rot.vy = slot->angle;
    rot.vz = 0;
    RotMatrix(&rot, &mat);
    mat.t[0] = 0;
    mat.t[1] = 0;
    mat.t[2] = 0;
    scale.vx = scale.vz = 0x1000;
    scale.vy = slot->height;
    ScaleMatrix(&mat, &scale);
    CompMatrix(&g_MagicCauldronWorldMat, &mat, &mat);
    SetRotMatrix(&mat);
    SetTransMatrix(&mat);

    desc = SCRATCH_MODEL;
    SET_MODEL_DESC(desc, g_MagicBurstModel, MODEL_SEMI_TRANS, 0x80, BLEND_ADD, 0);
    if (slot->frame >= BURST_FADE) {
        desc->color -= (slot->frame - BURST_FADE) * 21;
    }
    g_BattlePrim = BattleModelAddPrims(desc, g_CurrentDb->ot, 12, g_BattlePrim);
    if (slot->frame >= BURST_LAST_FRAME) {
        slot->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        slot->angle += BURST_SPIN;
        slot->height += slot->heightStep;
        slot->heightStep -= slot->heightStep >> 3;
        slot->frame++;
    }
}

void MagicSpawnBursts(void) {
    HadesSmokeEffect* slot;
    HadesSmokeEffect* child;

    if (!g_BattlePaused) {
        slot = &CURRENT_EFFECT->smoke;
        if (slot->frame >= 2 && slot->frame % 6 == 2) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBurst)].smoke;
            child->angle = 0;
            child->height = child->heightStep = 0x400;
        }
        if (g_MagicFinished < 0) {
            slot->startFrame = EFFECT_DONE;
        }
        slot->frame++;
    }
}
