//! PSYQ=3.3 CC1=2.6.3
#include "berserk.h"
#include "effect_data.h"

#define GROW_FRAMES 0 // the flame has its full size at once
#define FLAME_FRAMES 22
#define CRACKS_FRAMES 17
#define FADE_FRAME 12 // of the flame and the cracks
#define STEAM_FRAMES 14
#define STEAM_SPAWN_FRAMES 8

extern ModelRenderDesc g_MagicFlame;
SVECTOR g_MagicFlameRotation;
extern SpriteAnim g_MagicCracksAnim;
extern SpriteAnim g_MagicSteamAnim;

// A ring of flames that turns around the target.
void MagicDrawFlame(void) {
    MagicBerserkEffect* effect = CURRENT_EFFECT;
    MATRIX matrix;
    VECTOR scale;
    SVECTOR unused[5]; // the original reserves this space
    s32 picture;

    picture = effect->frame & 3;
    g_MagicFlame.uvOffset = (picture & 1) << 7;
    g_MagicFlame.tpage = (picture >> 1) | BLEND_ADD;
    g_MagicFlameRotation.vy = (effect->frame * 80) & 0xFFF;
    if (effect->frame < GROW_FRAMES) {
        // A phase of no frames: never reached, but the original has the division by zero.
        scale.vx = scale.vy = scale.vz = (effect->frame << 12) / GROW_FRAMES;
    } else {
        scale.vx = scale.vy = scale.vz = 0x1000;
    }
    if (effect->frame < FADE_FRAME) {
        g_MagicFlame.color = 0x80;
    } else {
        g_MagicFlame.color = 0x80 - ((effect->frame - FADE_FRAME) << 7) / (FLAME_FRAMES - FADE_FRAME);
    }
    SetFarColor(0, 0, 0);
    RotMatrixYXZ(&g_MagicFlameRotation, &matrix);
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicFlame, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame >= FLAME_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Jagged red lines from the middle of the target to the four corners, which change places in every frame.
void MagicDrawCracks(void) {
    SpriteRenderDesc sprite = {&g_MagicCracksAnim, {0x80, 0x80, 0x80, SPRITE_POLY_TRANS}, 0, 0};
    MagicBerserkEffect* effect = CURRENT_EFFECT;

    sprite.frameIndex = effect->frame & 3;
    if (effect->frame < FADE_FRAME) {
        sprite.color.r = sprite.color.g = sprite.color.b = 0x80;
    } else {
        sprite.color.r = sprite.color.g = sprite.color.b =
            0x80 - ((effect->frame - FADE_FRAME) << 7) / (CRACKS_FRAMES - FADE_FRAME);
    }
    BattleSetBillboardMatrix(&effect->pos, 0x2500, effect->depth);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&sprite, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame >= CRACKS_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Leaves the feet of the target in a random direction and rises faster and faster.
void MagicDrawSteam(void) {
    SpriteRenderDesc sprite = {&g_MagicSteamAnim, {0x80, 0x80, 0x80, SPRITE_POLY_TRANS}, 0, 0};
    MagicBerserkEffect* effect = CURRENT_EFFECT;

    sprite.frameIndex = effect->frame;
    BattleSetBillboardMatrix(&effect->pos, 0x1500, 0);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&sprite, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vy -= 8;
        if (++effect->frame >= STEAM_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicUpdateRage(void) {
    MagicBerserkEffect* effect = CURRENT_EFFECT;
    MagicBerserkEffect* child;
    s32 angle;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlame)];
        child->pos = effect->pos;
        child->pos.vy = 0;
    }
    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawCracks)];
        child->pos = effect->pos;
        child->depth = -g_BattleModels[effect->target].collisionRadius;
    }
    if (effect->frame >= 0 && effect->frame < STEAM_SPAWN_FRAMES) {
        for (i = 0; i < 3; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSteam)];
            child->pos = effect->pos;
            child->pos.vy = 0;
            angle = rand() & 0xFFF;
            child->pos.vx += (rsin(angle) * 250) >> 12;
            child->pos.vz += (rcos(angle) * 250) >> 12;
            child->velocity.vx = (rsin(angle) * 70) >> 12;
            child->velocity.vz = (rcos(angle) * 70) >> 12;
            child->velocity.vy = 0;
        }
    }
    if (effect->frame == STEAM_SPAWN_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicSpawnRage(s32 target, s32 caster) {
    MagicBerserkEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateRage)];

    effect->target = target;
    effect->caster = caster;
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->pos);
    BattleQueueTargetImpact(target);
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(MODEL_POS(target)), SFX_BERSERK);
}
