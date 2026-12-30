//! PSYQ=3.3 CC1=2.6.3
#include "daisenp.h"

// A whirlwind stands over the target, or wanders over the targets, whirling up dust from the ground on its way.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 angle;  // of a puff: its place on the circle; of the wind: the phase of its swaying
    s16 spin;   // what the angle changes by in a frame
    s16 size;   // of the wind: half the range the dust comes from
    s16 radius; // of a puff: from the wind; of the wind: the range the dust comes from
    s16 rise;   // of a puff: its speed up; of the wind: the size of the dust and the puffs
    s16 growth; // of the radius
    s16 first;  // of the dust: the first one it draws; of the wind: an eighth of how far it sways
    s16 pad1A[3];
} HOST_SLOT MagicWindEffect;

#define DUST_COUNT 311
#define DUST_PER_FRAME 4
#define PUFF_LAST_FRAME 11 // of a puff and of the dust
#define WIND_FRAMES 60     // the impact comes a little earlier
#define IMPACT_FRAME 55
#define DARK_LEVEL 0x800
#define DARK_FRAMES 8 // until the stage is dark
#define BRIGHTEN_FRAME 48
#define PATH_RANGE 4032 // a third of the side of the square the path begins in

extern MagicWindEffect g_BattleEffectSlots[];
SVECTOR g_MagicDust[DUST_COUNT]; // pad: size

void MagicStart(s32 targets);

void MagicStartWhirlwind(s32 targets) {
    g_MagicWandering = 0;
    MagicStart(targets);
}

void MagicStartWanderingWhirlwind(s32 targets) {
    g_MagicWandering = 1;
    MagicStart(targets);
}

// A puff circles the wind, further and further out, while it rises.
void MagicDrawPuff(void) {
    MagicWindEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    SVECTOR pos;
    MATRIX matrix;

    g_MagicPuff.frameIndex = effect->frame;
    rotation.vx = 0;
    rotation.vy = effect->angle;
    rotation.vz = 0;
    RotMatrix(&rotation, &matrix);
    pos.vx = effect->radius;
    pos.vy = 0;
    pos.vz = 0;
    ApplyMatrixSV(&matrix, &pos, &pos);
    pos.vx += effect->pos.vx;
    pos.vy += effect->pos.vy;
    pos.vz += effect->pos.vz;
    BattleSetBillboardMatrix(&pos, effect->size, -(effect->size >> 2));
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicPuff, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= PUFF_LAST_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->pos.vy += effect->rise;
        effect->angle -= effect->spin;
        effect->size += effect->size >> 8;
        effect->radius += effect->growth;
        effect->growth += effect->growth >> 4;
        effect->frame++;
    }
}

// The dust is drawn towards the wind.
void MagicDrawDust(void) {
    MagicWindEffect* effect = CURRENT_EFFECT;
    VECTOR direction;
    s32 distance;
    s32 dust;
    s32 i;

    g_MagicDustSprite.frameIndex = effect->frame;
    dust = effect->first;
    for (i = 0; i < DUST_PER_FRAME; i++) {
        if (!g_BattlePaused) {
            direction.vx = g_MagicWindPos.vx - g_MagicDust[dust].vx;
            direction.vy = g_MagicWindPos.vy - g_MagicDust[dust].vy;
            direction.vz = g_MagicWindPos.vz - g_MagicDust[dust].vz;
            distance = SquareRoot0(VectorNormal(&direction, &direction)) >> 5;
            g_MagicDust[dust].vx += (distance * direction.vx) >> 12;
            g_MagicDust[dust].vy += (distance * direction.vy) >> 12;
            g_MagicDust[dust].vz += (distance * direction.vz) >> 12;
        }
        BattleSetBillboardMatrix(&g_MagicDust[dust], g_MagicDust[dust].pad, -(g_MagicDust[dust].pad >> 2));
        g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicDustSprite, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
        if (++dust >= DUST_COUNT) {
            dust = 0;
        }
    }
    if (effect->frame >= PUFF_LAST_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// Whirls up dust and puffs, darkens the stage and sways along the path when it wanders.
void MagicUpdateWind(void) {
    MagicWindEffect* effect;
    MagicWindEffect* child;
    s32 dust;
    s32 count;
    s32 level;
    s32 i;
    s32 size;
    s32 angle;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->frame >= 2 && effect->frame < WIND_FRAMES - 15) {
        dust = g_MagicNextDust;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDust)];
        count = DUST_PER_FRAME;
        child->first = dust;
        if (g_MagicWandering) {
            count = DUST_PER_FRAME + 1; // MagicDrawDust never draws the fifth
        }
        for (i = 0; i < count; i++) {
            size = rand() % 4096 + 0x800;
            g_MagicDust[dust].vx = effect->pos.vx + rand() % effect->radius - effect->size;
            g_MagicDust[dust].vy = 0;
            g_MagicDust[dust].vz = effect->pos.vz + rand() % effect->radius - effect->size;
            g_MagicDust[dust].pad = (effect->rise * size) >> 12;
            if (++dust >= DUST_COUNT) {
                dust = 0;
            }
        }
        g_MagicNextDust = dust;
    }
    if (effect->frame >= 5 && effect->frame < WIND_FRAMES - 10) {
        for (i = 0; i < 3; i++) {
            size = rand() % 2560 + 0xC00;
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPuff)];
            child->pos = effect->pos;
            angle = (i + g_MagicNextDust) & 0xFFF;
            child->angle = angle << 6;
            child->spin = rand() % 28 + 32;
            child->size = (effect->rise * size) >> 12;
            if (g_MagicWandering) {
                child->radius = rand() % 110 + 32;
                child->rise = -(rand() % 220 + 400);
                child->growth = rand() % 80 + 100;
            } else {
                child->radius = rand() % 180 + 48;
                child->rise = -(rand() % 260 + 500);
                child->growth = rand() % 100 + 120;
            }
        }
    }
    if (effect->frame < DARK_FRAMES) {
        g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
        level = effect->frame * (DARK_LEVEL / DARK_FRAMES);
    } else if (effect->frame < BRIGHTEN_FRAME) {
        level = DARK_LEVEL;
    } else {
        level = DARK_LEVEL - (effect->frame - BRIGHTEN_FRAME) * (DARK_LEVEL / (WIND_FRAMES - BRIGHTEN_FRAME));
    }
    if (effect->frame == IMPACT_FRAME) {
        HIT_TARGETS();
    }
    if (effect->frame >= WIND_FRAMES) {
        level = 0;
        effect->startFrame = EFFECT_DONE;
    }
    g_BattleStageTint.level = level;
    if (g_MagicWandering) {
        g_MagicPathPos.vx += g_MagicPathStep.vx;
        g_MagicPathPos.vy = 0;
        g_MagicPathPos.vz += g_MagicPathStep.vz;
        i = rsin(effect->angle); // i, dust and size are used again: with variables of their own the registers differ
        dust = effect->first * 8;
        size = (dust * i) >> 12;
        effect->angle += effect->spin;
        effect->pos.vx = ((size * g_MagicPathSide.vx) >> 12) + g_MagicPathPos.vx;
        effect->pos.vy = 0;
        effect->pos.vz = ((size * g_MagicPathSide.vz) >> 12) + g_MagicPathPos.vz;
    }
    g_MagicWindPos = effect->pos;
    effect->frame++;
}

// When it wanders, the path begins at a random place around the targets and ends at the opposite one.
void MagicBeginAnimation(void) {
    MagicWindEffect* effect;
    SVECTOR from;
    SVECTOR to;
    s32 step;
    s32 range;

    effect = CURRENT_EFFECT;
    effect->startFrame = EFFECT_DONE;
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateWind)];
    BattleEntityGetCenter(g_MagicTargets, &effect->pos);
    effect->pos.vy = 0;
    if (g_MagicWandering) {
        effect->angle = rand() % 4096;
        effect->spin = rand() % 96 + 72;
        effect->size = 0xD80;
        effect->radius = 0x1B00;
        effect->rise = 0x2507;
        range = PATH_RANGE;
        from.vx = (rand() % range - PATH_RANGE / 2) * 3;
        from.vz = (rand() % range - PATH_RANGE / 2) * 3;
        to.vx = effect->pos.vx - from.vx;
        to.vy = 0;
        to.vz = effect->pos.vz - from.vz;
        from.vx = effect->pos.vx + from.vx;
        from.vy = 0;
        from.vz = effect->pos.vz + from.vz;
        g_MagicPathPos = from;
        effect->pos = g_MagicPathPos;
        g_MagicPathDirection.vx = to.vx - from.vx;
        g_MagicPathDirection.vy = 0;
        g_MagicPathDirection.vz = to.vz - from.vz;
        step = SquareRoot0(VectorNormal(&g_MagicPathDirection, &g_MagicPathDirection)) / WIND_FRAMES;
        g_MagicPathSide.vx = -g_MagicPathDirection.vz;
        g_MagicPathSide.vy = 0;
        g_MagicPathSide.vz = g_MagicPathDirection.vx;
        g_MagicPathStep.vx = (step * g_MagicPathDirection.vx) >> 12;
        g_MagicPathStep.vy = 0;
        g_MagicPathStep.vz = (step * g_MagicPathDirection.vz) >> 12;
        effect->first = step;
    } else {
        effect->size = 0x900;
        effect->radius = 0x1200;
        effect->rise = 0x1EA0;
    }
    g_MagicWindPos = effect->pos;
}

void MagicStart(s32 targets) {
    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicBeginAnimation);
    g_MagicTargets = targets;
    g_MagicNextDust = 0;
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targets), 0x16A);
}
