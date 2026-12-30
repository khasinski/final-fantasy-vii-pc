//! PSYQ=3.3 CC1=2.6.3
#include "fubuki.h"
#include "hit_draw.h"

// A blizzard: snow streams over the screen, a white cone blows at the target and clouds of snow roll over it from
// behind, towards the caster.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of the blizzard: where the target is
    s16 pad14[2];
    s16 length;
    s16 pad1A;
    s16 target;
    s16 pad1E;
} HOST_SLOT MagicSnowEffect;

typedef struct {
    s16 x;
    s16 y;
    s16 pad4[2];
} MagicFlake;

#define FLAKE_COUNT 400
#define SCREEN_HEIGHT 160
#define FADE_FRAMES 8 // of the fog and the snow, to come. They go in one less, so their levels end at 1
#define FOG_FRAME 8
#define FOG_FRAMES 45
#define SNOW_FRAMES 50
#define CONE_FRAMES 30
#define CLOUDS_START 15
#define CLOUDS_END 30
#define CLOUD_FRAMES 20
#define HITS_START 42
#define HIT_FRAME 45
#define HITS_END 49
#define BLIZZARD_FRAMES 65

extern MagicSnowEffect g_BattleEffectSlots[];
extern MagicSnowEffect g_BattleDetachedSlots[];
MagicFlake g_MagicFlakes[FLAKE_COUNT];

void MagicDrawFog(void) {
    MagicSnowEffect* effect = CURRENT_EFFECT;
    VECTOR scale;
    MATRIX matrix = g_MagicUnitMatrix;

    scale.vx = scale.vy = scale.vz = 0xC00;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    g_MagicFog.color.r = g_MagicFog.color.g = g_MagicFog.color.b = g_MagicFogLevel * 16;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicFog, g_CurrentDb->otStage, 1, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->pos.vx += 4;
        effect->pos.vy += 4;
        if (effect->frame < FADE_FRAMES) {
            g_MagicFogLevel++;
        }
        if (effect->frame >= FOG_FRAMES - FADE_FRAMES + 1) {
            g_MagicFogLevel--;
        }
        if (++effect->frame == FOG_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicAddFlakes(s16 level) {
    TILE_1* tile;
    s32 depth = 16;
    s32 grey = level;
    s16 i;

    for (i = 0; i < FLAKE_COUNT; i++) {
        tile = g_BattlePrim;
        tile->code = PRIM_TILE_1 | PRIM_TRANS;
        setlen(tile, 2);
        tile->x0 = g_MagicFlakes[i].x;
        tile->y0 = g_MagicFlakes[i].y;
        tile->r0 = grey * 16;
        tile->g0 = grey * 16;
        tile->b0 = grey * 16;
        addPrim(&g_CurrentDb->ot[depth], tile);
        g_BattlePrim = tile + 1;
    }
}

void MagicDrawSnow(void) {
    MagicSnowEffect* effect = CURRENT_EFFECT;
    s16 speed;
    s16 i;

    MagicAddFlakes(g_MagicSnowLevel);
    if (!g_BattlePaused) {
        for (i = 0; i < FLAKE_COUNT; i++) {
            speed = i % 2 * 2 + 2;
            g_MagicFlakes[i].x = (g_MagicFlakes[i].x + speed) % VIEW_WIDTH;
            g_MagicFlakes[i].y = (g_MagicFlakes[i].y + speed) % SCREEN_HEIGHT;
        }
        if (effect->frame < FADE_FRAMES) {
            g_MagicSnowLevel++;
        }
        if (effect->frame >= SNOW_FRAMES - FADE_FRAMES + 1) {
            g_MagicSnowLevel--;
        }
        if (++effect->frame == SNOW_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawCone(void) {
    MagicSnowEffect* effect = CURRENT_EFFECT;
    MATRIX matrix;
    MATRIX view;

    g_MagicConeAngles.vy = effect->frame * 128;
    RotMatrix(&g_MagicConeAngles, &matrix);
    MulMatrix0(&g_MagicWindMatrix, &matrix, &matrix);
    g_MagicConeScale.vy = effect->length;
    g_MagicConeScale.vx = g_MagicConeScale.vz = 24000 - effect->frame * 800;
    ScaleMatrix(&matrix, &g_MagicConeScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicCone.color = effect->frame * 6;
    g_BattlePrim = BattleModelAddPrims(&g_MagicCone, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        if (++effect->frame == CONE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawCrystal(void) {
    MagicSnowEffect* effect = CURRENT_EFFECT;
    MATRIX view;
    VECTOR scale;
    MATRIX matrix = g_MagicUnitMatrix;
    s16 level;

    if (effect->frame >= 12) {
        level = CLOUD_FRAMES - effect->frame;
    } else {
        level = 8;
    }
    scale.vx = scale.vy = scale.vz = effect->frame * 480;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SetFarColor(0, 0, 0);
    g_MagicCrystal.color = 0x1000 - level * 0x200;
    g_BattlePrim = BattleModelAddPrims(&g_MagicCrystal, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->pos.vy += 40;
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vz += effect->velocity.vz;
        if (++effect->frame == CLOUD_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicUpdateBlizzard(void) {
    MagicSnowEffect* effect = CURRENT_EFFECT;
    MagicSnowEffect* child;
    SVECTOR direction;
    s16 length;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        BattleEffectRegister(MagicDrawSnow);
        g_MagicWindAngle = ratan2(effect->velocity.vx - effect->pos.vx, effect->velocity.vz - effect->pos.vz);
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawCone)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        direction.vx = effect->velocity.vx - effect->pos.vx;
        direction.vy = effect->velocity.vy - effect->pos.vy;
        direction.vz = effect->velocity.vz - effect->pos.vz;
        BattleMatrixFromDirection(&direction, &g_MagicWindMatrix);
        length = SquareRoot0(direction.vx * direction.vx + direction.vy * direction.vy + direction.vz * direction.vz);
        child->length = length * 0x1500 / 2800;
    }
    if (effect->frame == FOG_FRAME) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFog)];
        child->pos.vx = -100;
        child->pos.vy = -100;
        child->pos.vz = 2000;
        BattlePlaySoundAtActor(0xB0, -1, AKAO_PAN_CENTER);
        g_BattleStageHideFlags |= STAGE_HIDE_SCENE;
    }
    if (effect->frame >= CLOUDS_START && effect->frame < CLOUDS_END && effect->frame % 5 == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawCrystal)];
        child->velocity.vx = (rsin(g_MagicWindAngle + 0x800) * 60) >> 12;
        child->velocity.vz = (rcos(g_MagicWindAngle + 0x800) * 60) >> 12;
        child->pos.vx = effect->velocity.vx - child->velocity.vx * 10;
        child->pos.vy = effect->velocity.vy + 400;
        child->pos.vz = effect->velocity.vz - child->velocity.vz * 10;
    }
    if (effect->frame == HIT_FRAME) {
        BattleQueueTargetImpact(effect->target);
        BattlePlaySoundAtActor(0x95, effect->target, AKAO_PAN_CENTER);
    }
    if (effect->frame >= HITS_START && effect->frame < HITS_END) {
        for (i = 0; i < 2; i++) {
            child = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawBattleImpact)];
            BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->pos);
            child->pos.vx += rand() % 1000 - 500;
            child->pos.vy += rand() % 1000 - 500;
            child->pos.vz += rand() % 1000 - 500;
        }
    }
    if (++effect->frame == BLIZZARD_FRAMES) {
        g_BattleStageHideFlags &= ~STAGE_HIDE_SCENE;
        BattleStartStageFade(0, 10);
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicSpawnBlizzard(s32 target, s32 caster) {
    MagicSnowEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateBlizzard)];
    s16 i;

    BattleGetPartPosition(caster, g_BattleModels[caster].boneIndices[PART_MOUTH], &effect->pos);
    BattleGetPartPosition(target, FIRST_BONE(target), &effect->velocity);
    effect->target = target;
    for (i = 0; i < FLAKE_COUNT; i++) {
        g_MagicFlakes[i].x = rand() % VIEW_WIDTH;
        g_MagicFlakes[i].y = rand() % SCREEN_HEIGHT;
    }
}

void MagicStart(s32 targets, s32 caster) {
    BattleEffectRegister(MagicFlipPage);
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    MagicAnimationRegister(targets, caster, 4, MagicSpawnBlizzard);
    g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
    BattleStartStageFade(0x1000, 5);
}
