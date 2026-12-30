//! PSYQ=3.3 CC1=2.6.3
#include "hades.h"

#define FLOW_PARTICLE_COUNT 430
#define FLOW_FRAMES 68
#define FLOW_SPAWN_FRAMES 40
#define FLOW_LAST_PICTURE 0xF // of the 16 of the animation, also the mask: a spark goes out when it would come up
#define BLAST_FRAMES 29
#define BLAST_LIFETIME 24 // of one of its particles
#define START_DELAY 2
#define PARTICLE_SCALE 6160
#define FLOW_COLOR(channels) (PRIM_WORD(channels) | FT4_CODE_TRANS) // red and blue of a particle

typedef struct {
    s32 distance[2]; // of the nearest two points
    s32 pad08[2];
    s32 nearest[2];
    s32 pad18[2];
    MATRIX world;
    MATRIX mat;
    MATRIX screen;
    SpriteRenderDesc desc;
    HadesFlowPoint points[FLOW_POINT_COUNT];
} HadesFlowWork;

extern SpriteRenderDesc g_MagicBlastDesc;
MATRIX g_MagicBlastMat;

// Lets the colour of a particle go from red to blue and back.
#define SWING_COLOR(particle)                                                                                          \
    if ((particle).toBlue) {                                                                                           \
        (particle).red -= (particle).colorStep;                                                                        \
        (particle).blue += (particle).colorStep;                                                                       \
        if ((particle).red < 0) {                                                                                      \
            (particle).red = 0;                                                                                        \
            (particle).toBlue ^= 1;                                                                                    \
        }                                                                                                              \
    } else {                                                                                                           \
        (particle).red += (particle).colorStep;                                                                        \
        (particle).blue -= (particle).colorStep;                                                                       \
        if ((particle).blue < 0) {                                                                                     \
            (particle).blue = 0;                                                                                       \
            (particle).toBlue ^= 1;                                                                                    \
        }                                                                                                              \
    }

// Copies what the sparks need into the scratchpad.
#define PREPARE_FLOW(work, i)                                                                                          \
    (work)->world = g_MagicCauldronWorldMat;                                                                           \
    (work)->mat.m[0][1] = (work)->mat.m[0][2] = (work)->mat.m[1][0] = (work)->mat.m[1][2] =                            \
        (work)->mat.m[2][0] = (work)->mat.m[2][1] = 0;                                                                 \
    (work)->desc.frames = &g_MagicFlowFrames;                                                                          \
    PRIM_WORD((work)->desc.color) = FT4_CODE_TRANS | 0x686868;                                                         \
    for (i = 0; i < FLOW_POINT_COUNT; i++) {                                                                           \
        (work)->points[i] = g_MagicFlowPoints[i];                                                                      \
    }

// Moves and draws the sparks. Each follows the nearest two points of the flow field. Original bug: a point that is
// farther than the nearest one so far is never taken as the second, even if it is nearer than the second one.
void MagicUpdateFlow(HadesFlowParticle* particles, HadesFlowWork* work) {
    s32 i;
    s32 n; // flow point, then the inertia of the particle
    s32 x, y, z;
    s32 dx, dy, dz; // dx: also the sum of all three, the distance to the point
    s32 rest;

    for (i = 0; i < FLOW_PARTICLE_COUNT; i++) {
        if (particles[i].frame) {
            x = particles[i].x;
            y = particles[i].y;
            z = particles[i].z;
            work->distance[0] = work->distance[1] = 0x7FFFFFFF;
            work->nearest[0] = work->nearest[1] = 0;
            for (n = 0; n < FLOW_POINT_COUNT; n++) {
                dx = x - work->points[n].pos.vx;
                dx = abs(dx);
                dy = y - work->points[n].pos.vy;
                dy = abs(dy);
                dz = z - work->points[n].pos.vz;
                dz = abs(dz);
                dx = dx + dy + dz;
                if (dx < work->distance[0]) {
                    if (work->distance[0] < work->distance[1]) {
                        work->distance[1] = work->distance[0];
                        work->nearest[1] = work->nearest[0];
                    }
                    work->distance[0] = dx;
                    work->nearest[0] = n;
                }
            }
            n = particles[i].inertia;
            work->desc.frameIndex = particles[i].frame & FLOW_LAST_PICTURE;
            PRIM_WORD(work->desc.color) = FLOW_COLOR(particles[i].red);
            if (g_BattlePaused) {
                dx = dy = dz = 0;
            } else {
                dx = work->points[work->nearest[0]].velocity.vx / n +
                     (work->points[work->nearest[1]].velocity.vx >> 1) / n;
                dy = work->points[work->nearest[0]].velocity.vy / n +
                     (work->points[work->nearest[1]].velocity.vy >> 1) / n;
                dz = work->points[work->nearest[0]].velocity.vz / n +
                     (work->points[work->nearest[1]].velocity.vz >> 1) / n;
                particles[i].frame++;
                if (particles[i].frame >= particles[i].lifetime) {
                    rest = particles[i].frame & FLOW_LAST_PICTURE;
                    if (rest == FLOW_LAST_PICTURE) {
                        particles[i].frame = 0;
                    } else {
                        particles[i].lifetime += FLOW_LAST_PICTURE - rest;
                    }
                }
                if (particles[i].inertia > 5) {
                    particles[i].inertia--;
                }
                particles[i].scale += particles[i].scale >> 5;
                SWING_COLOR(particles[i]);
            }
            work->mat.m[0][0] = work->mat.m[1][1] = work->mat.m[2][2] = particles[i].scale;
            work->mat.t[0] = particles[i].x = x + dx;
            work->mat.t[1] = particles[i].y = y + dy;
            work->mat.t[2] = particles[i].z = z + dz;
            ApplyMatrixLV(&work->world, (VECTOR*)work->mat.t, (VECTOR*)work->screen.t);
            work->screen.t[0] += work->world.t[0];
            work->screen.t[1] += work->world.t[1];
            work->screen.t[2] += work->world.t[2];
            SetRotMatrix(&work->mat);
            SetTransMatrix(&work->screen);
            g_BattlePrim = BattleSpriteAnimAdd(&work->desc, g_CurrentDb->ot, 12, g_BattlePrim);
        }
    }
}

// Sparks that start in a ring above the cauldron. Nothing starts them: MagicStartRingSparks is not used.
void MagicUpdateRingSparks(void) {
    EffectSlot* slot = &CURRENT_EFFECT->base;
    HadesFlowWork* work = (HadesFlowWork*)HADES_SCRATCHPAD;
    HadesFlowParticle* particles = g_MagicParticles->u.flow;
    s32 i;
    s32 j;
    s32 count;
    s32 angle;  // later the size: with a variable of its own the code differs
    s32 radius; // later the frames from red to blue, for the same reason

    PREPARE_FLOW(work, i);
    MagicUpdateFlow(particles, work);
    if (slot->frame >= FLOW_FRAMES) {
        slot->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (slot->frame < FLOW_SPAWN_FRAMES) {
            s32 scale = PARTICLE_SCALE;

            count = (60 - slot->frame) / 8 + rand() % 6;
            for (i = 0; i < count; i++) {
                for (j = 0; j < FLOW_PARTICLE_COUNT; j++) {
                    if (!particles[j].frame) {
                        break;
                    }
                }
                if (j >= FLOW_PARTICLE_COUNT) {
                    break;
                }
                particles[j].frame = rand() % 8; // with 0 the spark stays free and is not seen
                particles[j].lifetime = particles[j].frame + (rand() % 24 + 24);
                angle = rand() % 4096;
                radius = rand() % 460 + 60;
                particles[j].x = (rcos(angle) * radius) >> 12;
                particles[j].y = -(rand() % 550 + 30);
                particles[j].z = -((rsin(angle) * radius) >> 12);
                radius = rand() % 6 + 6;
                particles[j].colorStep = 0x80 / radius;
                particles[j].red = 0x80;
                particles[j].blue = 0;
                particles[j].toBlue = 0;
                particles[j].inertia = rand() % 40 + 22;
                angle = rand() % 3584 + 2048;
                particles[j].scale = (scale * angle) >> 12;
            }
        }
        slot->frame++;
    }
}

// The blast of steam as Hades attacks.
void MagicUpdateBlast(void) {
    MATRIX screen;
    EffectSlot* slot = &CURRENT_EFFECT->base;
    HadesBlastParticle* particles = g_MagicParticles->blast;
    HadesBlastParticle* p;
    s32 i;
    s32 j;
    s32 count;
    s32 angle; // later the size: with a variable of its own the code differs
    s32 speed; // first the distance from the middle, later the frames from red to blue

    for (i = 0; i < BLAST_PARTICLE_COUNT; i++) {
        p = &particles[i];
        if (p->active) {
            g_MagicBlastDesc.frameIndex = p->frame & FLOW_LAST_PICTURE;
            PRIM_WORD(g_MagicBlastDesc.color) = FLOW_COLOR(p->red);
            g_MagicBlastMat.m[0][0] = g_MagicBlastMat.m[1][1] = g_MagicBlastMat.m[2][2] = p->scale;
            g_MagicBlastMat.t[0] = p->x;
            g_MagicBlastMat.t[1] = p->y;
            g_MagicBlastMat.t[2] = p->z;
            CompMatrix(&g_MagicCauldronWorldMat, &g_MagicBlastMat, &screen);
            SetRotMatrix(&g_MagicBlastMat);
            SetTransMatrix(&screen);
            g_BattlePrim = BattleSpriteAnimAdd(&g_MagicBlastDesc, g_CurrentDb->ot, 12, g_BattlePrim);
            if (!g_BattlePaused) {
                p->x += p->vx;
                p->y += p->vy;
                p->z += p->vz;
                p->vx -= p->vx >> 6;
                p->vz -= p->vz >> 6;
                p->scale += p->growth;
                p->vy += p->gravity;
                p->gravity -= p->gravity >> 4;
                SWING_COLOR(*p);
                if (p->frame >= BLAST_LIFETIME - 1) {
                    p->active = 0;
                }
                p->frame++;
            }
        }
    }

    if (!g_BattlePaused) {
        if (slot->frame >= BLAST_FRAMES) {
            slot->startFrame = EFFECT_DONE;
        }
        if (slot->frame < BLAST_FRAMES) {
            s32 scale = PARTICLE_SCALE;

            count = (59 - slot->frame) / 6 + rand() % 6;
            if (count < 10) {
                count = 10;
            }
            for (i = 0; i < count; i++) {
                for (j = 0; j < BLAST_PARTICLE_COUNT; j++) {
                    if (!particles[j].active) {
                        break;
                    }
                }
                if (j >= BLAST_PARTICLE_COUNT) {
                    break;
                }
                particles[j].active = 1;
                particles[j].frame = 0;
                angle = rand() % 4096;
                speed = rand() % 400 + 60;
                particles[j].x = (rcos(angle) * speed) >> 12;
                particles[j].y = -(rand() % 110 + 35);
                particles[j].z = -((rsin(angle) * speed) >> 12);
                particles[j].growth = rand() % 16 + 32;
                speed = rand() % 80 + 115;
                particles[j].vx = (rcos(angle) * speed) >> 12;
                particles[j].vy = -(rand() % 150 + 400);
                particles[j].vz = -((rsin(angle) * speed) >> 12);
                particles[j].gravity = rand() % 14 + 28;
                speed = rand() % 6 + 6;
                particles[j].colorStep = 0x80 / speed;
                particles[j].red = 0x80;
                particles[j].blue = 0;
                particles[j].toBlue = 0;
                angle = rand() % 2816 + 2048;
                particles[j].scale = (scale * angle) >> 12;
            }
        }
        slot->frame++;
    }
}

// Sparks that start across the stage in front of Hades. The flow field carries them towards the targets.
void MagicUpdateStageSparks(void) {
    EffectSlot* slot = &CURRENT_EFFECT->base;
    HadesFlowWork* work = (HadesFlowWork*)HADES_SCRATCHPAD;
    HadesFlowParticle* particles = g_MagicParticles->u.flow;
    s32 i;
    s32 j;
    s32 count;

    PREPARE_FLOW(work, i);
    MagicUpdateFlow(particles, work);
    if (slot->frame >= FLOW_FRAMES) {
        slot->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (slot->frame < FLOW_SPAWN_FRAMES) {
            s32 scale = PARTICLE_SCALE;

            count = (80 - slot->frame) / 6 + rand() % 6;
            for (i = 0; i < count; i++) {
                for (j = 0; j < FLOW_PARTICLE_COUNT; j++) {
                    if (!particles[j].frame) {
                        break;
                    }
                }
                if (j >= FLOW_PARTICLE_COUNT) {
                    break;
                }
                particles[j].frame = rand() % 8; // with 0 the spark stays free and is not seen
                particles[j].lifetime = particles[j].frame + (rand() % 14 + 16);
                particles[j].x = rand() % 8000 - 4000;
                particles[j].y = rand() % 2100 - 940;
                particles[j].z = -(rand() % 1500 + 400);
                particles[j].colorStep = 0x80 / (rand() % 6 + 6);
                particles[j].red = 0x80;
                particles[j].blue = 0;
                particles[j].toBlue = 0;
                particles[j].inertia = rand() % 40 + 22;
                particles[j].scale = (scale * (rand() % 3584 + 2048)) >> 12;
            }
        }
        slot->frame++;
    }
}

void MagicStartRingSparks(void) {
    EffectSlot* slot;
    s32 i;

    if (!g_BattlePaused) {
        slot = &CURRENT_EFFECT->base;
        if (slot->frame == START_DELAY) {
            BattleEffectRegister(MagicUpdateRingSparks);
            for (i = FLOW_PARTICLE_COUNT - 1; i >= 0; i--) {
                g_MagicParticles->u.flow[i].frame = 0;
            }
            slot->startFrame = EFFECT_DONE;
        }
        slot->frame++;
    }
}

// Starts a task after a delay and clears the particles of the blast.
static inline void StartBlastParticles(void (*task)(void)) {
    EffectSlot* slot;
    s32 i;

    if (!g_BattlePaused) {
        slot = &CURRENT_EFFECT->base;
        if (slot->frame == START_DELAY) {
            BattleEffectRegister(task);
            for (i = BLAST_PARTICLE_COUNT - 1; i >= 0; i--) {
                g_MagicParticles->blast[i].active = 0;
            }
            slot->startFrame = EFFECT_DONE;
        }
        slot->frame++;
    }
}

void MagicStartBlast(void) { StartBlastParticles(MagicUpdateBlast); }

// Original bug: clears the particles of the blast instead of the sparks. Those share the memory of the dust, which has
// gone by then: `active` of a cloud lies where a spark has `frame`.
void MagicStartStageSparks(void) { StartBlastParticles(MagicUpdateStageSparks); }
