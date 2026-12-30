//! PSYQ=3.3 CC1=2.6.3
#include "aeroga.h"
#include "effect_prims.h"

// Aeroga: spirals of wind widen around each target. They are made of short strips that change their colour with age.
#define STRIP_HALF_HEIGHT 50
#define SPAWN_FRAMES 16 // a spiral on every second one
#define FADE_FRAME 45
#define HIT_FRAME 50
#define WIND_FRAMES 60

void MagicDrawStrip(MagicStrip* strip) {
    SVECTOR corners[4];
    CVECTOR head;
    CVECTOR tail;
    s32 p;
    s32 flag;
    POLY_G4* poly;
    s32 depth;
    u32 code = G4_CODE_TRANS;

    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    corners[0].vx = strip->head.vx;
    corners[0].vy = strip->head.vy - STRIP_HALF_HEIGHT;
    corners[0].vz = strip->head.vz;
    corners[1].vx = strip->tail.vx;
    corners[1].vy = strip->tail.vy - STRIP_HALF_HEIGHT;
    corners[1].vz = strip->tail.vz;
    corners[2].vx = strip->head.vx;
    corners[2].vy = strip->head.vy + STRIP_HALF_HEIGHT;
    corners[2].vz = strip->head.vz;
    corners[3].vx = strip->tail.vx;
    corners[3].vy = strip->tail.vy + STRIP_HALF_HEIGHT;
    corners[3].vz = strip->tail.vz;
    poly = g_MagicPrimBuffer;
    depth = RotAverage4(&corners[0], &corners[1], &corners[2], &corners[3], (s32*)&poly->x0, (s32*)&poly->x1,
                        (s32*)&poly->x2, (s32*)&poly->x3, &p, &flag);
    if (depth > 0) {
        head.r = (g_MagicStripColors[strip->frame % STRIP_COLORS].r * g_MagicBrightness) >> 1;
        head.g = (g_MagicStripColors[strip->frame % STRIP_COLORS].g * g_MagicBrightness) >> 1;
        head.b = (g_MagicStripColors[strip->frame % STRIP_COLORS].b * g_MagicBrightness) >> 1;
        tail.r = (g_MagicStripColors[(strip->frame + 1) % STRIP_COLORS].r * g_MagicBrightness) >> 1;
        tail.g = (g_MagicStripColors[(strip->frame + 1) % STRIP_COLORS].g * g_MagicBrightness) >> 1;
        tail.b = (g_MagicStripColors[(strip->frame + 1) % STRIP_COLORS].b * g_MagicBrightness) >> 1;
        setlen(poly, 8);
        PRIM_WORD(poly->r0) = PRIM_WORD(poly->r2) = head.r | code | (head.g << 8) | (head.b << 16);
        PRIM_WORD(poly->r1) = PRIM_WORD(poly->r3) = tail.r | code | (tail.g << 8) | (tail.b << 16);
        AddPrim(&g_CurrentDb->ot[depth >> 2], poly);
        g_MagicPrimBuffer = poly + 1;
    }
    if (!g_BattlePaused) {
        strip->frame += 2;
        if (strip->frame >= STRIP_LIFETIME) {
            strip->active = 0;
        }
    }
}

void MagicDrawStrips(void) {
    s32 i;

    for (i = 0; i < STRIP_COUNT; i++) {
        if (g_MagicStrips[i].active) {
            MagicDrawStrip(&g_MagicStrips[i]);
        }
    }
}

MagicStrip* MagicAddStrip(void) {
    s32 i;

    for (i = 0; i < STRIP_COUNT; i++) {
        if (!g_MagicStrips[i].active) {
            g_MagicStrips[i].active = 1;
            return &g_MagicStrips[i];
        }
    }
    return 0;
}

// Leaves two strips behind in each frame on its way round and out.
void MagicUpdateSpiral(void) {
    MagicWindEffect* effect = CURRENT_EFFECT;
    MagicStrip* strip;
    SVECTOR to;
    SVECTOR from;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    for (i = 0; i < 2; i++) {
        from.vx = (rcos(effect->angle) * effect->radius) >> 12;
        from.vz = (rsin(effect->angle) * effect->radius) >> 12;
        effect->angle += 0x100;
        effect->radius += effect->growth;
        to.vx = (rcos(effect->angle) * effect->radius) >> 12;
        to.vz = (rsin(effect->angle) * effect->radius) >> 12;
        strip = MagicAddStrip();
        if (strip != 0) {
            strip->head.vx = to.vx + effect->pos.vx;
            strip->head.vy = effect->pos.vy;
            strip->head.vz = to.vz + effect->pos.vz;
            strip->tail.vx = from.vx + effect->pos.vx;
            strip->tail.vy = effect->pos.vy;
            strip->tail.vz = from.vz + effect->pos.vz;
            strip->frame = 1 - i;
        }
    }
    if (g_MagicFinished) {
        effect->startFrame = EFFECT_DONE;
    }
}

// The wind around one target: starts the spirals at different heights and lets all of them fade together.
// Bug of the original: the strips, their brightness and the end are shared. With several targets each wind draws and
// ages all strips, the brightness falls below 0 and the first wind that is over ends the spirals of the others.
void MagicUpdateWind(void) {
    MagicWindEffect* effect = CURRENT_EFFECT;
    MagicWindEffect* spiral;
    s32 row;
    s16 height;
    s32 jitter;

    MagicDrawStrips();
    if (g_BattlePaused) {
        return;
    }
    if (effect->frame >= 0 && effect->frame < SPAWN_FRAMES && effect->frame % 2 == 0) {
        spiral = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSpiral)];
        row = g_MagicSpiralHeights[effect->frame >> 1];
        height = row << 7;
        spiral->pos.vx = effect->target.vx;
        jitter = rand();
        spiral->pos.vy = effect->target.vy + height;
        spiral->pos.vy = jitter % 100 + spiral->pos.vy - 562;
        spiral->pos.vz = effect->target.vz;
        spiral->radius = ((rsin(height * 2) * 600) >> 12) + 200;
        spiral->growth = ((rsin(height * 2) * 5) >> 12) + 5;
        spiral->angle = rand() % 4096;
    }
    if (effect->frame == HIT_FRAME) {
        BattleQueueTargetImpact(effect->targetIndex);
    }
    if (effect->frame >= FADE_FRAME) {
        g_MagicBrightness--;
    }
    if (++effect->frame == WIND_FRAMES) {
        g_MagicFinished = 1;
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicSpawnWind(s32 target, s32 caster) {
    MagicWindEffect* effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateWind)];

    BattleGetPartPosition(target, FIRST_BONE(target), &effect->target);
    effect->targetIndex = target;
    BattlePlaySoundAtActor(0xA3, target, AKAO_PAN_CENTER);
}

void MagicStart(s32 targets, s32 caster) {
    s32 i;

    BattleEffectRegister(MagicFlipPage);
    MagicAnimationRegister(targets, caster, 4, MagicSpawnWind);
    for (i = 0; i < STRIP_COUNT; i++) {
        g_MagicStrips[i].active = 0;
    }
}
