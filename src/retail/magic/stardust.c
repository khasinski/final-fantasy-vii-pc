//! PSYQ=3.3 CC1=2.6.3

#include "dispatch.h"
#include "stardust.h"
#include "draw_model.h"
#include "effect_prims.h"
#include <inline_c.h>

// Stardust (sdust): stars and glowing grains rain on the targets before a starry sky.
// The particles live in their own arrays instead of effect slots.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 angle; // of the shooting star
    s16 pad0E;
    s16 size;  // or a radius: of the target, or of the area where the rings appear
    s16 speed; // of a ring: how much its size grows in a frame
    s16 pad14[3];
    s16 target; // index into g_BattleTargetSlots
    s16 pad1C[2];
} HOST_SLOT MagicStardustEffect;

typedef struct {
    s16 active;
    s16 frame;        // of a piece of the sky: which picture, though only 0 gives the other one
    SVECTOR pos;      // pad: the angle of a slowing star
    SVECTOR velocity; // pad: how the fall changes; it goes down by one a frame, so that the fall ends;
                      // for MagicUpdateStars the angle
    s16 spin;         // or the number of pairs of rays
    s16 size;
} MagicStardustParticle;

#define GRAIN_COUNT 180
#define STAR_COUNT 120
#define GLOW_COUNT 120
#define SKY_TILE_COUNT 30

// Grains, stars and glows: the last frame of each one, counted from 0, and in how many frames new ones come. The tasks
// end with the last but one frame of the particles that come last.
#define PARTICLE_LAST_FRAME 31
#define SPAWN_FRAMES 25

// Work area in the scratchpad.
typedef struct {
    u8 pad00[8];
    s32 otz;
    s32 pad0C;
    SVECTOR points[24];
    SVECTOR center; // or the angles of a star
    SVECTOR offset;
    s32 screen[32];
    MATRIX matrix;
    VECTOR scale;
} MagicStardustWork;

#define STARDUST_WORK ((MagicStardustWork*)PSX_SCRATCHPAD(0x000))

extern MagicStardustEffect g_BattleEffectSlots[];
MagicStardustParticle g_MagicGrains[GRAIN_COUNT];
MagicStardustParticle g_MagicStars[STAR_COUNT];
MagicStardustParticle g_MagicGlows[GLOW_COUNT];
MagicStardustParticle g_MagicSkyTiles[SKY_TILE_COUNT];

#define NEXT_INDEX() (g_MagicRandomIndex = (g_MagicRandomIndex + 1) & 0xFF)

void MagicDrawHit(void) {
    MagicStardustEffect* effect = CURRENT_EFFECT;

    g_MagicHit.frameIndex = effect->frame;
    BattleSetBillboardMatrix(&effect->pos, effect->size, -(effect->size >> 4));
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicHit, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 3) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicSpawnHits(void) {
    MagicStardustEffect* effect;
    MagicStardustEffect* hit;
    s32 radius;
    s32 scale;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    radius = effect->size;
    scale = 0xC80;
    for (i = 0; i < 4; i++) {
        hit = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawHit)];
        hit->pos.vx = effect->pos.vx + rand() % (radius * 2) - radius;
        hit->pos.vy = effect->pos.vy + rand() % (radius * 2) - radius;
        hit->pos.vz = effect->pos.vz + rand() % (radius * 2) - radius;
        hit->size = (scale * (rand() % 0x1000 + 0x800)) >> 12;
    }
    if (effect->frame >= 4) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

// Shoots across the screen, faster and faster.
void MagicDrawShootingStar(void) {
    MagicStardustEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX view;
    VECTOR scale;
    VECTOR direction;

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = effect->angle;
    RotMatrix(&rotation, &view);
    view.t[0] = effect->pos.vx;
    view.t[1] = effect->pos.vy;
    view.t[2] = 0x200;
    ApplyMatrixLV(&view, &g_MagicShootingStarDirection, &direction);
    scale.vx = scale.vy = scale.vz = effect->size;
    ScaleMatrix(&view, &scale);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicShootingStarModel, MODEL_DEPTH_CUE, 0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, &g_CurrentDb->ot[0xFFE], 0, g_MagicPrimBuffer);
    if (effect->frame >= 20) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->pos.vx += (effect->speed * direction.vx) >> 12;
        effect->pos.vy += (effect->speed * direction.vy) >> 12;
        effect->speed += effect->speed >> 4;
        effect->frame++;
    }
}

// A piece of the starry sky, 32 by 32 on the screen. Picture 0 is the right one of the two in the texture, every other
// number the left one. Original bug: the last corner has line 0 of the texture instead of 31.
void MagicAddSkyTile(SVECTOR* pos, s32 picture, s32 color) {
    POLY_FT4* poly = g_MagicPrimBuffer;

    poly->x0 = poly->x2 = pos->vx;
    poly->y0 = poly->y1 = pos->vy;
    poly->x1 = poly->x3 = poly->x0 + 32;
    poly->y2 = poly->y3 = poly->y0 + 32;
    if (picture) {
        PRIM_WORD(poly->u0) = getClut(128, 483) << 16;
        PRIM_WORD(poly->u1) = ((BLEND_ADD | 13) << 16) | UV(31, 0);
        PRIM_WORD(poly->u2) = UV(0, 31);
        PRIM_WORD(poly->u3) = UV(31, 0);
    } else {
        PRIM_WORD(poly->u0) = (getClut(128, 483) << 16) | UV(32, 0);
        PRIM_WORD(poly->u1) = ((BLEND_ADD | 13) << 16) | UV(63, 0);
        PRIM_WORD(poly->u2) = UV(32, 31);
        PRIM_WORD(poly->u3) = UV(63, 0);
    }
    PRIM_WORD(poly->r0) = color | (PRIM_POLY_FT4 << 24);
    setlen(poly, 9);
    addPrim(OT_BACK, poly);
    poly++;
    g_MagicPrimBuffer = poly;
}

// The pieces of the sky stay at their places until the effect fades out.
void MagicUpdateSkyTiles(void) {
    MagicStardustEffect* effect = CURRENT_EFFECT;
    s32 level;
    s32 n;
    s32 i; // also the colour: the registers show that the original has both in one variable

    if (effect->frame < 8) {
        level = effect->frame * 16;
    } else if (effect->frame >= 57) {
        level = 128 - (effect->frame - 57) * 16;
    } else {
        level = 128;
    }
    i = (level << 16) | (level << 8) | level;
    for (n = 0; n < SKY_TILE_COUNT; n++) {
        if (g_MagicSkyTiles[n].active) {
            MagicAddSkyTile(&g_MagicSkyTiles[n].pos, g_MagicSkyTiles[n].frame, i);
        }
    }
    if (g_BattlePaused) {
        return;
    }
    if (effect->frame >= 65) {
        effect->startFrame = EFFECT_DONE;
    }
    if (effect->frame == 0) {
        for (n = 0; n < 24; n++) {
            for (i = 0; i < SKY_TILE_COUNT; i++) {
                if (!g_MagicSkyTiles[i].active) {
                    break;
                }
            }
            if (i >= SKY_TILE_COUNT) {
                break;
            }
            g_MagicSkyTiles[i].active = 1;
            g_MagicSkyTiles[i].frame = NEXT_INDEX();
            g_MagicSkyTiles[i].pos.vx = rand() % 300;
            g_MagicSkyTiles[i].pos.vy = rand() % 150;
        }
    }
    effect->frame++;
}

void MagicDrawRing(void) {
    MagicStardustEffect* effect = CURRENT_EFFECT;
    SVECTOR rotation;
    MATRIX view;
    VECTOR scale;

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    PLACE_MODEL(rotation, view, scale, effect->pos, effect->size);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicRingModel, MODEL_SEMI_TRANS | MODEL_DEPTH_CUE, 0, 0, 0);
    if (effect->frame >= 4) {
        SCRATCH_MODEL->color = (effect->frame - 4) * 0x200;
    }
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 12) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->size += effect->speed;
        effect->frame++;
    }
}

// 70 to 170 to either side.
#define SET_RAY_OFFSET(component)                                                                                      \
    length = NEXT_INDEX();                                                                                             \
    length = g_MagicRandom[length] % 200 - 100;                                                                        \
    work->offset.component = length > 0 ? length + 70 : length - 70

// Pairs of rays from a grain to both sides, in random directions.
void MagicAddRays(MagicStardustWork* work, SVECTOR* pos, s32 pairs, u8 level) {
    LINE_G2* line;
    s32 length;
    s32 color;
    s32 n;
    s32 i;

    gte_SetRotMatrix(&g_BattleWorldView.m);
    gte_SetTransMatrix(&g_BattleWorldView.m);
    work->center = *pos;
    work->points[0] = work->center;
    n = 1;
    for (i = 0; i < pairs; i++) {
        SET_RAY_OFFSET(vx);
        SET_RAY_OFFSET(vy);
        SET_RAY_OFFSET(vz);
        gte_ldv0(&work->points[n - 1]);
        gte_rtps();
        work->points[n].vx = work->center.vx + work->offset.vx;
        work->points[n].vy = work->center.vy + work->offset.vy;
        work->points[n].vz = work->center.vz + work->offset.vz;
        gte_stsxy(&work->screen[n - 1]);
        n++;
        gte_ldv0(&work->points[n - 1]);
        gte_rtps();
        work->points[n].vx = work->center.vx - work->offset.vx;
        work->points[n].vy = work->center.vy - work->offset.vy;
        work->points[n].vz = work->center.vz - work->offset.vz;
        gte_stsxy(&work->screen[n - 1]);
        n++;
    }
    gte_ldv0(&work->points[n - 1]);
    gte_rtps();
    gte_stsxy(&work->screen[n - 1]);
    if ((u32)work->otz >= LEN(g_CurrentDb->ot)) {
        return; // too far away, the original does not look
    }
    line = g_MagicPrimBuffer;
    color = (level << 16) | (level << 8) | level | G2_CODE_TRANS;
    for (n = 1; n <= pairs * 2; n++) {
        PRIM_WORD(line->x0) = work->screen[0];
        PRIM_WORD(line->x1) = work->screen[n];
        PRIM_WORD(line->r0) = color;
        PRIM_WORD(line->r1) = 0;
        setlen(line, 4);
        addPrim(&g_CurrentDb->ot[work->otz], line);
        g_BattleTrianglesDrawn++; // left from debugging: counts the lines with the triangles
        line++;
    }
    g_MagicPrimBuffer = line;
}

// Shining grains that fall slower and slower while they drift outwards.
void MagicUpdateGrains(void) {
    MagicStardustWork* work = STARDUST_WORK;
    MagicStardustEffect* effect = CURRENT_EFFECT;
    s32 count;
    s32 random;
    s32 length;
    s32 scale;
    u8 level;
    s32 n;
    s32 i;

    for (i = 0; i < GRAIN_COUNT; i++) {
        if (g_MagicGrains[i].active) {
            level = 128 - (u8)g_MagicGrains[i].frame * 4;
            g_MagicGrain.color.r = g_MagicGrain.color.g = g_MagicGrain.color.b = level;
            work->otz =
                BattleSetBillboardMatrix(&g_MagicGrains[i].pos, g_MagicGrains[i].size, -(g_MagicGrains[i].size >> 3))
                    ->t[2] >>
                4;
            g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicGrain, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
            MagicAddRays(work, &g_MagicGrains[i].pos, g_MagicGrains[i].spin, g_MagicGrain.color.r);
            if (!g_BattlePaused) {
                g_MagicGrains[i].pos.vx += g_MagicGrains[i].velocity.vx;
                g_MagicGrains[i].pos.vy += g_MagicGrains[i].velocity.vy;
                g_MagicGrains[i].pos.vz += g_MagicGrains[i].velocity.vz;
                g_MagicGrains[i].velocity.vy += g_MagicGrains[i].velocity.pad;
                if (g_MagicGrains[i].velocity.vy < 0) {
                    g_MagicGrains[i].velocity.vy = 0;
                } else {
                    g_MagicGrains[i].velocity.pad -= 1;
                }
                if (g_MagicGrains[i].pos.vy > 0 || g_MagicGrains[i].frame >= PARTICLE_LAST_FRAME) {
                    g_MagicGrains[i].active = 0;
                }
                g_MagicGrains[i].frame++;
            }
        }
    }
    if (g_BattlePaused) {
        return;
    }
    if (effect->frame >= SPAWN_FRAMES + PARTICLE_LAST_FRAME - 1) {
        effect->startFrame = EFFECT_DONE;
    }
    if (effect->frame < SPAWN_FRAMES) {
        count = 8 - (effect->frame >> 1);
        if (count < 4) {
            count = 4;
        }
        scale = 0xF33;
        for (n = 0; n < count; n++) {
            for (i = 0; i < GRAIN_COUNT; i++) {
                if (!g_MagicGrains[i].active) {
                    break;
                }
            }
            if (i >= GRAIN_COUNT) {
                break;
            }
            g_MagicGrains[i].active = 1;
            g_MagicGrains[i].frame = 0;
            random = rand() % 0x1000;
            length = rand() % 180 + 80;
            g_MagicGrains[i].pos.vx = effect->pos.vx + ((rcos(random) * length) >> 12);
            g_MagicGrains[i].pos.vy = effect->pos.vy;
            g_MagicGrains[i].pos.vz = effect->pos.vz + ((rsin(random) * length) >> 12);
            length = rand() % 80 + 50;
            g_MagicGrains[i].velocity.vx = (rcos(random) * length) >> 12;
            g_MagicGrains[i].velocity.vy = rand() % 110 + 220;
            g_MagicGrains[i].velocity.vz = (rsin(random) * length) >> 12;
            g_MagicGrains[i].velocity.pad = -(rand() % 4 + 4);
            g_MagicGrains[i].spin = rand() % 5 + 3;
            random = rand() % 0x1000 + 0xA00 - effect->frame * 20;
            g_MagicGrains[i].size = (scale * random) >> 12;
        }
    }
    effect->frame++;
}

// Unused: turning stars that fall evenly.
void MagicUpdateStars(void) {
    MagicStardustWork* work = STARDUST_WORK;
    MagicStardustEffect* effect = CURRENT_EFFECT;
    s32 count;
    s32 random;
    s32 length;
    s32 scale;
    u8 level;
    s32 n;
    s32 i;

    work->center.vx = 0;
    work->center.vy = 0;
    work->center.vz = 0;
    for (i = 0; i < STAR_COUNT; i++) {
        if (g_MagicStars[i].active) {
            if (g_MagicStars[i].frame >= 16) {
                level = 128 - ((u8)g_MagicStars[i].frame - 16) * 8;
                g_MagicStar.color.r = g_MagicStar.color.g = g_MagicStar.color.b = level;
            } else {
                g_MagicStar.color.r = g_MagicStar.color.g = g_MagicStar.color.b = 128;
            }
            work->center.vz = g_MagicStars[i].velocity.pad;
            RotMatrix(&work->center, &work->matrix);
            work->scale.vx = work->scale.vy = work->scale.vz = g_MagicStars[i].size;
            ScaleMatrix(&work->matrix, &work->scale);
            BattleSetMatrixPosition(&g_MagicStars[i].pos, -(g_MagicStars[i].size >> 3), &work->matrix);
            SetRotMatrix(&work->matrix);
            SetTransMatrix(&work->matrix);
            g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicStar, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
            if (!g_BattlePaused) {
                g_MagicStars[i].pos.vx += g_MagicStars[i].velocity.vx;
                g_MagicStars[i].pos.vy += g_MagicStars[i].velocity.vy;
                g_MagicStars[i].pos.vz += g_MagicStars[i].velocity.vz;
                g_MagicStars[i].velocity.pad += g_MagicStars[i].spin;
                if (g_MagicStars[i].pos.vy > 0 || g_MagicStars[i].frame >= PARTICLE_LAST_FRAME) {
                    g_MagicStars[i].active = 0;
                }
                g_MagicStars[i].frame++;
            }
        }
    }
    if (g_BattlePaused) {
        return;
    }
    if (effect->frame >= SPAWN_FRAMES + PARTICLE_LAST_FRAME - 1) {
        effect->startFrame = EFFECT_DONE;
    }
    if (effect->frame < SPAWN_FRAMES) {
        count = 6 - (effect->frame >> 1);
        if (count < 3) {
            count = 3;
        }
        scale = 0x10E0;
        for (n = 0; n < count; n++) {
            for (i = 0; i < STAR_COUNT; i++) {
                if (!g_MagicStars[i].active) {
                    break;
                }
            }
            if (i >= STAR_COUNT) {
                break;
            }
            g_MagicStars[i].active = 1;
            g_MagicStars[i].frame = 0;
            random = rand() % 0x1000;
            length = rand() % 180 + 80;
            g_MagicStars[i].pos.vx = effect->pos.vx + ((rcos(random) * length) >> 12);
            g_MagicStars[i].pos.vy = effect->pos.vy + length;
            g_MagicStars[i].pos.vz = effect->pos.vz + ((rsin(random) * length) >> 12);
            length = rand() % 110 + 90;
            g_MagicStars[i].velocity.vx = (rcos(random) * length) >> 12;
            g_MagicStars[i].velocity.vy = rand() % 170 + 130;
            g_MagicStars[i].velocity.vz = (rsin(random) * length) >> 12;
            g_MagicStars[i].velocity.pad = NEXT_INDEX();
            g_MagicStars[i].spin = rand() % 220 + 150;
            if (g_MagicStars[i].velocity.pad & 1) {
                g_MagicStars[i].spin = -g_MagicStars[i].spin;
            }
            random = rand() % 0x1400 + 0x800 - effect->frame * 4;
            g_MagicStars[i].size = (scale * random) >> 12;
        }
    }
    effect->frame++;
}

// Turning stars that fall slower and slower.
void MagicUpdateSlowingStars(void) {
    MagicStardustWork* work = STARDUST_WORK;
    MagicStardustEffect* effect = CURRENT_EFFECT;
    s32 count;
    s32 random;
    s32 length;
    s32 scale;
    u8 level;
    s32 n;
    s32 i;

    work->center.vx = 0;
    work->center.vy = 0;
    work->center.vz = 0;
    for (i = 0; i < STAR_COUNT; i++) {
        if (g_MagicStars[i].active) {
            if (g_MagicStars[i].frame >= 16) {
                level = 128 - ((u8)g_MagicStars[i].frame - 16) * 8;
                g_MagicSlowingStar.color.r = g_MagicSlowingStar.color.g = g_MagicSlowingStar.color.b = level;
            } else {
                g_MagicSlowingStar.color.r = g_MagicSlowingStar.color.g = g_MagicSlowingStar.color.b = 128;
            }
            work->center.vz = g_MagicStars[i].pos.pad;
            RotMatrix(&work->center, &work->matrix);
            work->scale.vx = work->scale.vy = work->scale.vz = g_MagicStars[i].size;
            ScaleMatrix(&work->matrix, &work->scale);
            BattleSetMatrixPosition(&g_MagicStars[i].pos, -(g_MagicStars[i].size >> 3), &work->matrix);
            SetRotMatrix(&work->matrix);
            SetTransMatrix(&work->matrix);
            g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSlowingStar, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
            if (!g_BattlePaused) {
                g_MagicStars[i].pos.vx += g_MagicStars[i].velocity.vx;
                g_MagicStars[i].pos.vy += g_MagicStars[i].velocity.vy;
                g_MagicStars[i].pos.vz += g_MagicStars[i].velocity.vz;
                g_MagicStars[i].velocity.vy += g_MagicStars[i].velocity.pad;
                g_MagicStars[i].pos.pad += g_MagicStars[i].spin;
                if (g_MagicStars[i].velocity.vy < 0) {
                    g_MagicStars[i].velocity.vy = 0;
                } else {
                    g_MagicStars[i].velocity.pad -= 1;
                }
                if (g_MagicStars[i].pos.vy > 0 || g_MagicStars[i].frame >= PARTICLE_LAST_FRAME) {
                    g_MagicStars[i].active = 0;
                }
                g_MagicStars[i].frame++;
            }
        }
    }
    if (g_BattlePaused) {
        return;
    }
    if (effect->frame >= SPAWN_FRAMES + PARTICLE_LAST_FRAME - 1) {
        effect->startFrame = EFFECT_DONE;
    }
    if (effect->frame < SPAWN_FRAMES) {
        count = 6 - (effect->frame >> 1);
        if (count < 3) {
            count = 3;
        }
        scale = 0x10E0;
        for (n = 0; n < count; n++) {
            for (i = 0; i < STAR_COUNT; i++) {
                if (!g_MagicStars[i].active) {
                    break;
                }
            }
            if (i >= STAR_COUNT) {
                break;
            }
            g_MagicStars[i].active = 1;
            g_MagicStars[i].frame = 0;
            random = rand() % 0x1000;
            length = rand() % 180 + 80;
            g_MagicStars[i].pos.vx = effect->pos.vx + ((rcos(random) * length) >> 12);
            g_MagicStars[i].pos.vy = effect->pos.vy + length;
            g_MagicStars[i].pos.vz = effect->pos.vz + ((rsin(random) * length) >> 12);
            g_MagicStars[i].pos.pad = NEXT_INDEX();
            length = rand() % 85 + 50;
            g_MagicStars[i].velocity.vx = (rcos(random) * length) >> 12;
            g_MagicStars[i].velocity.vy = rand() % 130 + 200;
            g_MagicStars[i].velocity.vz = (rsin(random) * length) >> 12;
            g_MagicStars[i].velocity.pad = -(rand() % 4 + 4);
            g_MagicStars[i].spin = rand() % 220 + 150;
            if (g_MagicStars[i].pos.pad & 1) {
                g_MagicStars[i].spin = -g_MagicStars[i].spin;
            }
            random = rand() % 0x1400 + 0x800 - effect->frame * 4;
            g_MagicStars[i].size = (scale * random) >> 12;
        }
    }
    effect->frame++;
}

// Unused: glowing balls that fall evenly.
void MagicUpdateGlows(void) {
    MagicStardustEffect* effect = CURRENT_EFFECT;
    s32 count;
    s32 random;
    s32 length;
    s32 scale;
    u8 level;
    s32 n;
    s32 i;

    for (i = 0; i < GLOW_COUNT; i++) {
        if (g_MagicGlows[i].active) {
            level = 128 - (u8)g_MagicGlows[i].frame * 4;
            g_MagicGlow.color.r = g_MagicGlow.color.g = g_MagicGlow.color.b = level;
            BattleSetBillboardMatrix(&g_MagicGlows[i].pos, g_MagicGlows[i].size, -(g_MagicGlows[i].size >> 3));
            g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicGlow, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
            if (!g_BattlePaused) {
                g_MagicGlows[i].pos.vx += g_MagicGlows[i].velocity.vx;
                g_MagicGlows[i].pos.vy += g_MagicGlows[i].velocity.vy;
                g_MagicGlows[i].pos.vz += g_MagicGlows[i].velocity.vz;
                if (g_MagicGlows[i].pos.vy > 0 || g_MagicGlows[i].frame >= PARTICLE_LAST_FRAME) {
                    g_MagicGlows[i].active = 0;
                }
                g_MagicGlows[i].frame++;
            }
        }
    }
    if (g_BattlePaused) {
        return;
    }
    if (effect->frame >= SPAWN_FRAMES + PARTICLE_LAST_FRAME - 1) {
        effect->startFrame = EFFECT_DONE;
    }
    if (effect->frame < SPAWN_FRAMES) {
        count = 6 - (effect->frame >> 1);
        if (count < 3) {
            count = 3;
        }
        scale = 0x1400;
        for (n = 0; n < count; n++) {
            for (i = 0; i < GLOW_COUNT; i++) {
                if (!g_MagicGlows[i].active) {
                    break;
                }
            }
            if (i >= GLOW_COUNT) {
                break;
            }
            g_MagicGlows[i].active = 1;
            g_MagicGlows[i].frame = 0;
            random = rand() % 0x1000;
            length = rand() % 180 + 80;
            g_MagicGlows[i].pos.vx = effect->pos.vx + ((rcos(random) * length) >> 12);
            g_MagicGlows[i].pos.vy = effect->pos.vy + length;
            g_MagicGlows[i].pos.vz = effect->pos.vz + ((rsin(random) * length) >> 12);
            length = rand() % 110 + 90;
            g_MagicGlows[i].velocity.vx = (rcos(random) * length) >> 12;
            g_MagicGlows[i].velocity.vy = rand() % 180 + 120;
            g_MagicGlows[i].velocity.vz = (rsin(random) * length) >> 12;
            random = rand() % 0x1200 + 0xA00;
            g_MagicGlows[i].size = (scale * random) >> 12;
        }
    }
    effect->frame++;
}

// Glowing balls that fall slower and slower.
void MagicUpdateSlowingGlows(void) {
    MagicStardustEffect* effect = CURRENT_EFFECT;
    s32 count;
    s32 random;
    s32 length;
    s32 scale;
    u8 level;
    s32 n;
    s32 i;

    for (i = 0; i < GLOW_COUNT; i++) {
        if (g_MagicGlows[i].active) {
            level = 128 - (u8)g_MagicGlows[i].frame * 4;
            g_MagicSlowingGlow.color.r = g_MagicSlowingGlow.color.g = g_MagicSlowingGlow.color.b = level;
            BattleSetBillboardMatrix(&g_MagicGlows[i].pos, g_MagicGlows[i].size, -(g_MagicGlows[i].size >> 3));
            g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSlowingGlow, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
            if (!g_BattlePaused) {
                g_MagicGlows[i].pos.vx += g_MagicGlows[i].velocity.vx;
                g_MagicGlows[i].pos.vy += g_MagicGlows[i].velocity.vy;
                g_MagicGlows[i].pos.vz += g_MagicGlows[i].velocity.vz;
                g_MagicGlows[i].velocity.vy += g_MagicGlows[i].velocity.pad;
                if (g_MagicGlows[i].velocity.vy < 0) {
                    g_MagicGlows[i].velocity.vy = 0;
                } else {
                    g_MagicGlows[i].velocity.pad -= 1;
                }
                if (g_MagicGlows[i].pos.vy > 0 || g_MagicGlows[i].frame >= PARTICLE_LAST_FRAME) {
                    g_MagicGlows[i].active = 0;
                }
                g_MagicGlows[i].frame++;
            }
        }
    }
    if (g_BattlePaused) {
        return;
    }
    if (effect->frame >= SPAWN_FRAMES + PARTICLE_LAST_FRAME - 1) {
        effect->startFrame = EFFECT_DONE;
    }
    if (effect->frame < SPAWN_FRAMES) {
        count = 6 - (effect->frame >> 1);
        if (count < 3) {
            count = 3;
        }
        scale = 0x1400;
        for (n = 0; n < count; n++) {
            for (i = 0; i < GLOW_COUNT; i++) {
                if (!g_MagicGlows[i].active) {
                    break;
                }
            }
            if (i >= GLOW_COUNT) {
                break;
            }
            g_MagicGlows[i].active = 1;
            g_MagicGlows[i].frame = 0;
            random = rand() % 0x1000;
            length = rand() % 180 + 80;
            g_MagicGlows[i].pos.vx = effect->pos.vx + ((rcos(random) * length) >> 12);
            g_MagicGlows[i].pos.vy = effect->pos.vy + length;
            g_MagicGlows[i].pos.vz = effect->pos.vz + ((rsin(random) * length) >> 12);
            length = rand() % 90 + 50;
            g_MagicGlows[i].velocity.vx = (rcos(random) * length) >> 12;
            g_MagicGlows[i].velocity.vy = rand() % 130 + 200;
            g_MagicGlows[i].velocity.vz = (rsin(random) * length) >> 12;
            g_MagicGlows[i].velocity.pad = -(rand() % 4 + 4);
            random = rand() % 0x1000 + 0x800;
            g_MagicGlows[i].size = (scale * random) >> 12;
        }
    }
    effect->frame++;
}

// Unused: bars down the screen, each brighter by a step.
void MagicAddGradient(s32 step, s32 y, s32 height) {
    POLY_G4* poly = g_MagicPrimBuffer;
    s32 color = 0;
    s32 right;
    s32 i;

    y <<= 16;
    right = y + VIEW_WIDTH - 1;
    height <<= 16;
    for (i = 0; i < 70; i++) {
        PRIM_WORD(poly->x0) = y;
        y += height;
        PRIM_WORD(poly->x1) = right;
        right += height;
        if ((y & 0xFFFF0000) > 170 << 16) {
            color += step;
            continue;
        }
        PRIM_WORD(poly->r1) = color;
        PRIM_WORD(poly->r0) = color;
        color += step;
        PRIM_WORD(poly->x2) = y;
        PRIM_WORD(poly->x3) = right;
        if (color > 0xE0E0E0) {
            color = 0xE0E0E0;
        }
        PRIM_WORD(poly->r3) = color;
        PRIM_WORD(poly->r2) = color;
        setPolyG4(poly);
        addPrim(OT_BACK, poly);
        poly++;
    }
    g_MagicPrimBuffer = poly;
}

// Unused: the same grey over the upper part of the screen.
void MagicAddGreyBars(s32 level) {
    POLY_G4* poly = g_MagicPrimBuffer;
    s32 left = 0;
    s32 right = VIEW_WIDTH - 1;
    s32 height = 4 << 16;
    s32 color = (level << 16) | (level << 8) | level;
    s32 i;

    for (i = 0; i < 42; i++) {
        PRIM_WORD(poly->x0) = left;
        left += height;
        PRIM_WORD(poly->x1) = right;
        right += height;
        PRIM_WORD(poly->x2) = left;
        PRIM_WORD(poly->x3) = right;
        PRIM_WORD(poly->r3) = color;
        PRIM_WORD(poly->r2) = color;
        PRIM_WORD(poly->r1) = color;
        PRIM_WORD(poly->r0) = color;
        setPolyG4(poly);
        addPrim(OT_BACK, poly);
        poly++;
    }
    g_MagicPrimBuffer = poly;
}

void MagicUpdateStardust(void) {
    MagicStardustEffect* effect = CURRENT_EFFECT;
    MagicStardustEffect* child;
    BattleEvent* event;
    s32 fade;
    s32 size;   // of the area where the rings appear, then of a ring
    s32 target; // also a random factor for a ring: the registers show that the original has both in one variable

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 31) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateGrains)];
        child->pos = effect->pos;
        BattleAkaoCommand(AKAO_PLAY_SLOT1, BattlePositionToStereoPan(&effect->pos), 0x265);
    }
    if (effect->frame == 31) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSlowingStars)];
        child->pos = effect->pos;
    }
    if (effect->frame == 31) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSlowingGlows)];
        child->pos = effect->pos;
    }
    if (effect->frame == 8) {
        g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSkyTiles)].pos = effect->pos;
    }
    if (effect->frame == 54) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawShootingStar)];
        child->pos.vx = 170;
        child->pos.vy = -80;
        child->angle = -0x4D2;
        child->size = 0x28F;
        child->speed = 16;
    }
    if (effect->frame >= 40 && effect->frame < 61 && (effect->frame & 1)) {
        size = effect->size;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRing)];
        child->pos.vx = effect->pos.vx + rand() % (size * 2) - size;
        child->pos.vy = 0;
        child->pos.vz = effect->pos.vz + rand() % (size * 2) - size;
        size = 0x1174;
        target = rand() % 0xA00 + 0x800;
        child->size = 0;
        child->speed = ((target * size) >> 12) / 6;
    }
    if (effect->frame < 8) {
        g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
        fade = effect->frame << 9;
    } else if (effect->frame >= 72) {
        g_BattleStageHideFlags &= ~STAGE_HIDE_SCENE;
        fade = 0x1000 - ((effect->frame - 72) << 9);
    } else {
        g_BattleStageHideFlags |= STAGE_HIDE_SCENE;
        fade = 0x1000;
    }
    if (effect->frame >= 38 && effect->frame % 4 == 0) {
        target = g_BattleTargetSlots[effect->target];
        if (target != TARGET_LIST_END) {
            event = BattleEventQueuePush(BATTLE_EVENT_TARGET_SEQUENCE);
            event->target = target;
            event->u.hit = effect->target;
            effect->target++;
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicSpawnHits)];
            BattleGetPartPosition(target, FIRST_BONE(target), &child->pos);
            child->size = g_BattleModels[target].collisionRadius;
        }
    }
    if (effect->frame >= 80) {
        fade = 0;
        g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
        effect->startFrame = EFFECT_DONE;
        BattleAkaoCommand(AKAO_PLAY_SLOT2, BattlePositionToStereoPan(&effect->pos), SFX_NULL);
    }
    g_BattleStageTint.level = fade;
    effect->frame++;
}

void MagicBeginAnimation(void) {
    MagicStardustEffect* effect;
    s32 i;

    effect = CURRENT_EFFECT;
    effect->startFrame = EFFECT_DONE;
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateStardust)];
    BattleEntityGetCenter(g_MagicTargets, &effect->pos);
    effect->pos.vy = -0x10E0;
    effect->size = 0x900;
    effect->target = 0;
    for (i = 0; i < GRAIN_COUNT; i++) {
        g_MagicGrains[i].active = 0;
    }
    for (i = 0; i < STAR_COUNT; i++) {
        g_MagicStars[i].active = 0;
    }
    for (i = 0; i < GLOW_COUNT; i++) {
        g_MagicGlows[i].active = 0;
    }
    for (i = 0; i < SKY_TILE_COUNT; i++) {
        g_MagicSkyTiles[i].active = 0;
    }
    g_MagicRandomIndex = rand() % 256;
    BattleAkaoCommand(AKAO_PLAY_SLOT2, BattlePositionToStereoPan(&effect->pos), 0x128);
}

void MagicStart(s32 targetMask, s32 unusedCaster) {
    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicBeginAnimation);
    g_MagicTargets = targetMask;
}
