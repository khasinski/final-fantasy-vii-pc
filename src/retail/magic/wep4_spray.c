//! PSYQ=3.3 CC1=2.7.2
#include "wep4.h"

// Blue discharges around two bones on each side of the caster, and dust that falls to the ground on both sides.
MagicSprayParticle g_MagicSpray[SPRAY_COUNT][SPRAY_SIZE];
extern SpriteRenderDesc g_MagicLeftDischarge;
extern SpriteRenderDesc g_MagicRightDischarge;
extern SpriteRenderDesc g_MagicGroundDust;
extern SpriteRenderDesc g_MagicFlyingDust;

// Finds a free particle and starts it. Leaves the loop around it when there is none.
#define TAKE_PARTICLE(particles, j)                                                                                    \
    for (j = 0; j < SPRAY_SIZE; j++) {                                                                                 \
        if (!particles[j].active) {                                                                                    \
            break;                                                                                                     \
        }                                                                                                              \
    }                                                                                                                  \
    if (j >= SPRAY_SIZE) {                                                                                             \
        break;                                                                                                         \
    }                                                                                                                  \
    particles[j].active = 1;                                                                                           \
    particles[j].frame = 0

// Turned round, so that the sprite faces the other way. Nothing sets velocity.vz here, so all particles are drawn at
// the depth of the caster, and the depth that they get at random is lost.
void MagicSprayLeft(void) {
    MagicEruptionEffect* effect = CURRENT_EFFECT;
    MagicSprayParticle* particles = g_MagicSpray[effect->index];
    SVECTOR first;
    SVECTOR second;
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    s32 count;
    s32 scaleBase;
    s32 value;
    s32 offset;
    s32 i;
    s32 j;

    // Bones of Emerald WEAPON, not entries of boneIndices
    BattleGetPartPosition(g_MagicCaster, 8, &first);
    BattleGetPartPosition(g_MagicCaster, 10, &second);
    rotation.vx = 0;
    rotation.vy = 0x800;
    rotation.vz = 0;
    for (i = 0; i < SPRAY_SIZE; i++) {
        if (particles[i].active) {
            g_MagicLeftDischarge.frameIndex = particles[i].frame;
            offset = particles[i].velocity.vz;
            if (offset & 1) {
                particles[i].pos.vz = g_MagicCasterPos.vz + offset;
            } else {
                particles[i].pos.vz = g_MagicCasterPos.vz - offset;
            }
            RotMatrix(&rotation, &matrix);
            scale.vx = scale.vy = scale.vz = particles[i].size;
            ScaleMatrix(&matrix, &scale);
            BattleSetMatrixPosition(&particles[i].pos, -(particles[i].size >> 3), &matrix);
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicLeftDischarge, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
            if (!g_BattlePaused) {
                particles[i].pos.vx += particles[i].velocity.vx;
                particles[i].pos.vy += particles[i].velocity.vy;
                particles[i].velocity.vx -= particles[i].velocity.vx >> 3;
                particles[i].velocity.vy -= particles[i].velocity.vy >> 3;
                if (particles[i].frame >= 7) {
                    particles[i].active = 0;
                }
                particles[i].frame++;
            }
        }
    }
    if (g_BattlePaused) {
        return;
    }
    if (effect->frame >= 118) {
        effect->startFrame = EFFECT_DONE;
    }
    if (effect->frame >= 32 && effect->frame < 112) {
        scaleBase = 0x1900;
        count = effect->frame >> 4; // always 2 in the end: the frame is at least 32
        if (count == 0) {
            count = 1;
        }
        if (count >= 2) {
            count = 2;
        }
        for (i = 0; i < count; i++) {
            TAKE_PARTICLE(particles, j);
            particles[j].pos.vx = first.vx + (700 - rand() % 1100);
            particles[j].pos.vy = first.vy + (-900 + rand() % 1400);
            particles[j].pos.vz = rand() % 1000 + 700;
            particles[j].velocity.vx = -(rand() % 55 + 30);
            particles[j].velocity.vy = rand() % 40 + 28;
            value = rand() % 2816 + 0xB00;
            particles[j].size = (scaleBase * value) >> 12;
        }
        for (i = 0; i < count; i++) {
            TAKE_PARTICLE(particles, j);
            particles[j].pos.vx = second.vx - rand() % 2100 + 2000;
            particles[j].pos.vy = second.vy + (-600 + rand() % 1200);
            particles[j].pos.vz = rand() % 900 + 700;
            particles[j].velocity.vx = -(rand() % 105 + 60);
            particles[j].velocity.vy = rand() % 40 + 28;
            value = rand() % 0x800 + 0xA00;
            particles[j].size = (scaleBase * value) >> 12;
        }
    }
    effect->frame++;
}

// The same on the other side.
void MagicSprayRight(void) {
    MagicEruptionEffect* effect = CURRENT_EFFECT;
    MagicSprayParticle* particles = g_MagicSpray[effect->index];
    SVECTOR first;
    SVECTOR second;
    s32 count;
    s32 scaleBase;
    s32 value;
    s32 offset;
    s32 i;
    s32 j;

    BattleGetPartPosition(g_MagicCaster, 21, &first);
    BattleGetPartPosition(g_MagicCaster, 23, &second);
    for (i = 0; i < SPRAY_SIZE; i++) {
        if (particles[i].active) {
            g_MagicRightDischarge.frameIndex = particles[i].frame;
            offset = particles[i].velocity.vz;
            if (offset & 1) {
                particles[i].pos.vz = g_MagicCasterPos.vz + offset;
            } else {
                particles[i].pos.vz = g_MagicCasterPos.vz - offset;
            }
            BattleSetBillboardMatrix(&particles[i].pos, particles[i].size, -(particles[i].size >> 3));
            g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicRightDischarge, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
            if (!g_BattlePaused) {
                particles[i].pos.vx += particles[i].velocity.vx;
                particles[i].pos.vy += particles[i].velocity.vy;
                particles[i].velocity.vx -= particles[i].velocity.vx >> 3;
                particles[i].velocity.vy -= particles[i].velocity.vy >> 3;
                if (particles[i].frame >= 7) {
                    particles[i].active = 0;
                }
                particles[i].frame++;
            }
        }
    }
    if (g_BattlePaused) {
        return;
    }
    if (effect->frame >= 118) {
        effect->startFrame = EFFECT_DONE;
    }
    if (effect->frame >= 32 && effect->frame < 112) {
        scaleBase = 0x1900;
        count = effect->frame >> 4; // always 2 in the end: the frame is at least 32
        if (count == 0) {
            count = 1;
        }
        if (count >= 2) {
            count = 2;
        }
        for (i = 0; i < count; i++) {
            TAKE_PARTICLE(particles, j);
            particles[j].pos.vx = first.vx + (-700 + rand() % 1100);
            particles[j].pos.vy = first.vy + (-900 + rand() % 1400);
            particles[j].pos.vz = rand() % 1000 + 700;
            particles[j].velocity.vx = rand() % 55 + 30;
            particles[j].velocity.vy = rand() % 40 + 28;
            value = rand() % 2816 + 0xB00;
            particles[j].size = (scaleBase * value) >> 12;
        }
        for (i = 0; i < count; i++) {
            TAKE_PARTICLE(particles, j);
            particles[j].pos.vx = second.vx + rand() % 2100 - 2000;
            particles[j].pos.vy = second.vy + (-600 + rand() % 1200);
            particles[j].pos.vz = rand() % 900 + 700;
            particles[j].velocity.vx = rand() % 105 + 60;
            particles[j].velocity.vy = rand() % 40 + 28;
            value = rand() % 0x800 + 0xA00;
            particles[j].size = (scaleBase * value) >> 12;
        }
    }
    effect->frame++;
}

// Falls from above the first bone of the caster and drifts outwards, on both sides.
void MagicSprayGround(void) {
    MagicEruptionEffect* effect = CURRENT_EFFECT;
    MagicSprayParticle* particles = g_MagicSpray[effect->index];
    s32 count;
    s32 scaleBase;
    s32 value;
    s32 i;
    s32 j;

    for (i = 0; i < SPRAY_SIZE; i++) {
        if (particles[i].active) {
            g_MagicGroundDust.frameIndex = particles[i].frame;
            BattleSetBillboardMatrix(&particles[i].pos, particles[i].size, -(particles[i].size >> 3));
            g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicGroundDust, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
            if (!g_BattlePaused) {
                particles[i].pos.vx += particles[i].velocity.vx;
                particles[i].pos.vy += particles[i].velocity.vy;
                particles[i].pos.vz += particles[i].velocity.vz;
                particles[i].velocity.vx -= particles[i].velocity.vx >> 4;
                particles[i].velocity.vy -= particles[i].velocity.vy >> 4;
                particles[i].velocity.vz -= particles[i].velocity.vz >> 4;
                if (particles[i].frame >= 15) {
                    particles[i].active = 0;
                }
                particles[i].frame++;
            }
        }
    }
    if (g_BattlePaused) {
        return;
    }
    if (effect->frame >= 91) {
        effect->startFrame = EFFECT_DONE;
    }
    if (effect->frame >= 1 && effect->frame < 77) {
        scaleBase = 0x1900;
        count = effect->frame >> 3;
        if (count == 0) {
            count = 1;
        }
        if (count >= 3) {
            count = 3;
        }
        for (i = 0; i < count; i++) {
            TAKE_PARTICLE(particles, j);
            particles[j].pos.vx = rand() % 2600 + 400;
            particles[j].pos.vy = g_MagicCasterPos.vy - 400;
            particles[j].pos.vz = g_MagicCasterPos.vz + (-150 + rand() % 300);
            particles[j].velocity.vx = rand() % 55 + 30;
            particles[j].velocity.vy = rand() % 80 + 160;
            particles[j].velocity.vz = -(rand() % 60 + 20);
            value = rand() % 0x800 + 0xB00;
            particles[j].size = (scaleBase * value) >> 12;
        }
        for (i = 0; i < count; i++) {
            TAKE_PARTICLE(particles, j);
            particles[j].pos.vx = -(rand() % 2600 + 400);
            particles[j].pos.vy = g_MagicCasterPos.vy - 400;
            particles[j].pos.vz = g_MagicCasterPos.vz + (150 - rand() % 300);
            particles[j].velocity.vx = -(rand() % 55 + 30);
            particles[j].velocity.vy = rand() % 80 + 160;
            particles[j].velocity.vz = rand() % 60 + 20;
            value = rand() % 0x800 + 0xB00;
            particles[j].size = (scaleBase * value) >> 12;
        }
    }
    effect->frame++;
}

// A puff of dust that flies off and slows down. Nothing in the effect starts it.
void MagicDrawFlyingDust(void) {
    MagicEruptionEffect* effect = CURRENT_EFFECT;

    g_MagicFlyingDust.frameIndex = effect->frame;
    BattleSetBillboardMatrix(&effect->pos, effect->size, -(effect->size >> 3));
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicFlyingDust, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 15) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vx -= effect->velocity.vx >> 4;
        effect->velocity.vy -= effect->velocity.vy >> 4;
        effect->velocity.vz -= effect->velocity.vz >> 4;
        effect->frame++;
    }
}
