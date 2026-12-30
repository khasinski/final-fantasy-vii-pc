//! PSYQ=3.3 CC1=2.6.3
#include "alex.h"
#include "work_types.h"

#define JET_COUNT 3
#define JET_FRAMES 5
#define JET_SMOKE_FRAMES 10
#define JOLT_FRAMES 10
#define JOLT_HEIGHT 40

s16 g_MagicJetAngles[JET_COUNT];
s16 g_MagicJetFrames[JET_COUNT];
s16 g_MagicJetSpeeds[JET_COUNT];
extern SVECTOR g_MagicMouthPos;
extern VectorWork* g_MagicJetWork;

// Shakes the camera up and down, less and less.
void MagicJoltCamera(void) {
    AlexEffect* effect = CURRENT_EFFECT;
    s32 offset;

    if (!g_BattlePaused) {
        offset = (effect->frame << 12) / JOLT_FRAMES;
        offset = ((FP12_ONE - offset) * JOLT_HEIGHT) >> 12;
        if (effect->frame & 1) {
            g_BattleCameraPos.vy += offset;
            g_BattleCameraTarget.vy += offset;
        } else {
            g_BattleCameraPos.vy -= offset;
            g_BattleCameraTarget.vy -= offset;
        }
        effect->frame++;
        if (effect->frame >= JOLT_FRAMES) {
            effect->state = EFFECT_DONE;
        }
    }
}

// Dust that is thrown up by the feet. It rises evenly and slows down to the sides.
void MagicUpdateDampedSmoke(void) {
    AlexEffect* effect = CURRENT_EFFECT;

    MagicDrawAlexSmoke(&effect->pos, effect->frame, effect->scale);
    if (!g_BattlePaused) {
        if (++effect->frame >= (u8)g_MagicSmokeAnim.frameCount) {
            effect->state = EFFECT_DONE;
        } else {
            effect->pos.vx += effect->vel.vx;
            effect->pos.vy += effect->vel.vy;
            effect->pos.vz += effect->vel.vz;
            effect->vel.vx = (effect->vel.vx * 15) >> 4;
            effect->vel.vz = (effect->vel.vz * 15) >> 4;
        }
    }
}

// Smoke from the mouth.
void MagicUpdateDampedSubSmoke(MagicParticle* slot) {
    MagicSetSpriteMatrix(&slot->pos, slot->scale, 0);
    g_MagicSmokeDesc2.frameIndex =
        ((slot->frame * (u8)g_MagicSmokeAnim.frameCount) / JET_SMOKE_FRAMES) | SPRITE_CLUT_BIAS;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicSmokeDesc2, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        slot->frame++;
        if (slot->frame >= JET_SMOKE_FRAMES) {
            slot->startFrame = EFFECT_DONE;
        } else {
            slot->pos.vx += slot->vel.vx;
            slot->pos.vy += slot->vel.vy;
            slot->pos.vz += slot->vel.vz;
            slot->vel.vx = (slot->vel.vx * 7) >> 3;
            slot->vel.vy = (slot->vel.vy * 7) >> 3;
            slot->vel.vz = (slot->vel.vz * 7) >> 3;
        }
    }
}

// Blows smoke out of the mouth in jets that keep their direction for a few frames.
// Declared with a result that it never sets; as a void function it does not match.
s32 MagicSpawnMouthSmoke(void) {
    AlexEffect* effect = CURRENT_EFFECT;
    MagicParticle* smoke;
    s32 i;

    if (!g_BattlePaused) {
        if (effect->frame == 0) {
            for (i = 0; i < JET_COUNT; i++) {
                g_MagicJetFrames[i] = 0;
            }
        }
        for (i = 0; i < JET_COUNT; i++) {
            if (--g_MagicJetFrames[i] == -1) {
                g_MagicJetAngles[i] = rand() % 0x600 + 0x100;
                g_MagicJetFrames[i] = rand() % 3 + 2;
                g_MagicJetSpeeds[i] = rand() % 300 + 100;
            }
            g_MagicJetWork->vector.vx = 0;
            g_MagicJetWork->vector.vy = g_MagicJetAngles[i];
            g_MagicJetWork->vector.vz = -0x120;
            RotMatrixYXZ(&g_MagicJetWork->vector, &g_MagicJetWork->matrix);
            smoke = MagicAddParticle(MagicUpdateDampedSubSmoke);
            g_MagicJetWork->vector.vx = -300;
            g_MagicJetWork->vector.vy = 0;
            g_MagicJetWork->vector.vz = 0;
            ApplyMatrixSV(&g_MagicJetWork->matrix, &g_MagicJetWork->vector, &g_MagicJetWork->vector);
            smoke->pos.vx = g_MagicJetWork->vector.vx + g_MagicMouthPos.vx;
            smoke->pos.vy = g_MagicJetWork->vector.vy + g_MagicMouthPos.vy;
            smoke->pos.vz = g_MagicJetWork->vector.vz + g_MagicMouthPos.vz;
            g_MagicJetWork->vector.vx = -g_MagicJetSpeeds[i];
            g_MagicJetWork->vector.vy = 0;
            g_MagicJetWork->vector.vz = 0;
            ApplyMatrixSV(&g_MagicJetWork->matrix, &g_MagicJetWork->vector, &smoke->vel);
            smoke->scale = rand() % 0x800 + 0x1000;
        }
        if (++effect->frame >= JET_FRAMES) {
            effect->state = EFFECT_DONE;
        }
    }
    return 0;
}
