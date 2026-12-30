//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"
#include "draw_model.h"
#include "attack_target.h"

// Moonlight around every target: a steep and a wide funnel stand on the ground, open at the top, and swirls spread
// outwards and rise from a circle at its feet.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of what stands still: .vx is the size
    s16 target;       // of a mote: its size
    s16 pad16[5];
} HOST_SLOT MagicMoonEffect;

#define SWIRL_COUNT 100
#define SWIRL_LAST_FRAME 15
#define FOUNTAIN_FRAMES 19  // so long new swirls come
#define SWIRLS_END_FRAME 35 // the last ones are gone
#define FUNNEL_FADE_FRAME 22
#define FUNNEL_LAST_FRAME 30
#define HIT_FRAME 35
#define END_FRAME 40

extern MagicMoonEffect g_BattleEffectSlots[];
extern s32 g_MagicInnerFunnel[];
extern s32 g_MagicOuterFunnel[];
extern SpriteRenderDesc g_MagicSwirlSprite;
extern SpriteRenderDesc g_MagicMote;
MagicSprayParticle g_MagicSwirls[NUM_BATTLE_ACTOR][SWIRL_COUNT];

void MagicUpdateSwirls(void) {
    MagicMoonEffect* effect = CURRENT_EFFECT;
    MagicSprayParticle* swirls = g_MagicSwirls[effect->target];
    s32 angle;
    s32 distance;
    s32 size;
    s32 i;
    s32 j;

    for (i = 0; i < SWIRL_COUNT; i++) {
        if (swirls[i].active) {
            g_MagicSwirlSprite.frameIndex = swirls[i].frame;
            BattleSetBillboardMatrix(&swirls[i].pos, swirls[i].size, -(swirls[i].size >> 3));
            g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSwirlSprite, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
            if (!g_BattlePaused) {
                swirls[i].pos.vx += swirls[i].velocity.vx;
                swirls[i].pos.vy += swirls[i].velocity.vy;
                swirls[i].pos.vz += swirls[i].velocity.vz;
                swirls[i].velocity.vx -= swirls[i].velocity.vx >> 3;
                swirls[i].velocity.vz -= swirls[i].velocity.vz >> 3;
                if (swirls[i].frame >= SWIRL_LAST_FRAME) {
                    swirls[i].active = 0;
                }
                swirls[i].frame++;
            }
        }
    }
    if (g_BattlePaused) {
        return;
    }
    if (effect->frame >= SWIRLS_END_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    if (effect->frame < FOUNTAIN_FRAMES) {
        size = 0xDC0;
        for (i = 0; i < 5; i++) {
            for (j = 0; j < SWIRL_COUNT; j++) {
                if (!swirls[j].active) {
                    break;
                }
            }
            if (j >= SWIRL_COUNT) {
                break;
            }
            swirls[j].active = 1;
            swirls[j].frame = 0;
            angle = rand() % 4096;
            distance = effect->velocity.vx / 3 * 2 + rand() % 100;
            swirls[j].pos.vx = effect->pos.vx + ((rcos(angle) * distance) >> 12);
            swirls[j].pos.vy = effect->pos.vy;
            swirls[j].pos.vz = effect->pos.vz + ((rsin(angle) * distance) >> 12);
            distance = rand() % 90 + 90;
            swirls[j].velocity.vx = (rcos(angle) * distance) >> 12;
            swirls[j].velocity.vy = -(rand() % 10 + 20);
            swirls[j].velocity.vz = (rsin(angle) * distance) >> 12;
            angle = rand() % 2816 + 0xE00;
            swirls[j].size = (size * angle) >> 12;
        }
    }
    effect->frame++;
}

// A single swirl with a slot of its own. Nothing in this effect registers it.
void MagicDrawMote(void) {
    MagicMoonEffect* effect = CURRENT_EFFECT;
    u8 grey;

    g_MagicMote.frameIndex = effect->frame;
    if (effect->frame >= 7) {
        grey = 0x60 - (effect->frame - 7) * 12;
    } else {
        grey = 0x60;
    }
    g_MagicMote.color.r = g_MagicMote.color.g = g_MagicMote.color.b = grey;
    BattleSetBillboardMatrix(&effect->pos, effect->target, -(effect->target >> 3));
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicMote, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= SWIRL_LAST_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vx -= effect->velocity.vx >> 3;
        effect->velocity.vz -= effect->velocity.vz >> 3;
        effect->frame++;
    }
}

void MagicDrawInnerFunnel(void) {
    MagicMoonEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    s16 picture;
    ModelRenderDesc* model;

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    PLACE_MODEL(rotation, matrix, scale, effect->pos, effect->velocity.vx);
    model = SCRATCH_MODEL;
    picture = effect->frame;
    model->model = g_MagicInnerFunnel;
    SCRATCH_MODEL->flags = MODEL_NO_CULL | MODEL_SEMI_TRANS;
    SCRATCH_MODEL->color = 0x80;
    SCRATCH_MODEL->clut = 0;
    picture &= 3;
    SCRATCH_MODEL->uvOffset = (picture & 1) << 7;
    SCRATCH_MODEL->tpage = (picture >> 1) | BLEND_ADD;
    if (effect->frame < 8) {
        SCRATCH_MODEL->color = effect->frame * 16;
    } else if (effect->frame >= FUNNEL_FADE_FRAME) {
        SCRATCH_MODEL->color = 0x80 - (effect->frame - FUNNEL_FADE_FRAME) * 16;
    }
    g_MagicPrimBuffer = BattleModelAddPrims(model, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= FUNNEL_LAST_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicDrawOuterFunnel(void) {
    MagicMoonEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    s32 picture;
    ModelRenderDesc* model;

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    PLACE_MODEL(rotation, matrix, scale, effect->pos, effect->velocity.vx);
    model = SCRATCH_MODEL;
    picture = effect->frame;
    model->model = g_MagicOuterFunnel;
    SCRATCH_MODEL->flags = MODEL_NO_CULL | MODEL_SEMI_TRANS;
    SCRATCH_MODEL->color = 0x80;
    SCRATCH_MODEL->clut = 0;
    picture += 2;
    SCRATCH_MODEL->uvOffset = (picture & 1) << 7;
    SCRATCH_MODEL->tpage = ((picture & 2) >> 1) | BLEND_ADD;
    if (effect->frame < 8) {
        SCRATCH_MODEL->color = effect->frame * 16;
    } else if (effect->frame >= FUNNEL_FADE_FRAME) {
        SCRATCH_MODEL->color = 0x80 - (effect->frame - FUNNEL_FADE_FRAME) * 16;
    }
    g_MagicPrimBuffer = BattleModelAddPrims(model, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= FUNNEL_LAST_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicUpdateMoonlight(void) {
    MagicMoonEffect* effect;
    MagicMoonEffect* child;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->frame == 1) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawInnerFunnel)];
        child->pos = effect->pos;
        child->velocity.vx = (effect->velocity.vx << 13) / 750;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawOuterFunnel)];
        child->pos = effect->pos;
        child->velocity.vx = (effect->velocity.vx << 13) / 350;
    }
    if (effect->frame == 1) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSwirls)];
        child->pos = effect->pos;
        child->velocity.vx = effect->velocity.vx;
        child->target = effect->target;
        for (i = 0; i < SWIRL_COUNT; i++) {
            g_MagicSwirls[effect->target][i].active = 0;
        }
    }
    if (effect->frame >= END_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicBeginAnimation(void) {
    MagicMoonEffect* effect;
    MagicMoonEffect* child;
    s32 fade;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->frame == 0) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((1 << i) & g_MagicTargetMask) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateMoonlight)];
                BattleGetPartPosition(i, FIRST_BONE(i), &child->pos);
                child->pos.vy = 0;
                child->velocity.vx = g_BattleModels[i].collisionRadius + 300;
                child->target = i;
            }
        }
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(g_MagicTargetMask), 0x182);
    }
    if (effect->frame < 8) {
        g_BattleStageTint.color.r = 0x48;
        g_BattleStageTint.color.g = 0x40;
        g_BattleStageTint.color.b = 0;
        fade = effect->frame << 8;
    } else if (effect->frame < 32) {
        fade = 0x800;
    } else {
        fade = 0x800 - ((effect->frame - 32) << 8);
    }
    if (effect->frame == HIT_FRAME) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((1 << i) & g_MagicTargetMask) {
                BattleQueueTargetImpact(i);
            }
        }
    }
    if (effect->frame >= END_FRAME) {
        fade = 0;
        g_BattleStageTint.color.r = g_BattleStageTint.color.g = 0;
        effect->startFrame = EFFECT_DONE;
        BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(g_MagicTargetMask), SFX_NULL);
    }
    g_BattleStageTint.level = fade;
    effect->frame++;
}
