//! PSYQ=3.3 CC1=2.6.3
#include "odin1.h"

#define JET_COUNT 15
#define JETS_PER_FRAME 5
#define SWIRL_FRAMES 80
#define SWIRL_FADE_FRAMES 15
#define SWIRL_PARTICLE_FRAMES 45

typedef struct {
    SVECTOR vector; // the angles, then the direction; of the mist: a bone in the view
    VECTOR out;     // the bone in the scene
    MATRIX matrix;
} MagicSmokeWork;

// A jet that turns and is replaced after a few particles.
typedef struct {
    SVECTOR rotation;
    s16 speed;
    s16 particlesLeft;
} MagicJet;

MagicJet g_MagicJets[JET_COUNT];
extern MagicSmokeWork* g_MagicMistWork;
extern MagicSmokeWork* g_MagicDustWork;

// Fades with the whole swirl, whenever it was made.
void MagicDrawSwirl(MagicParticle* particle) {
    s32 flag;
    s32 age;

    SetRotMatrix(&g_MagicView);
    SetTransMatrix(&g_MagicView);
    RotTrans(&particle->pos, (VECTOR*)g_MagicSwirlMatrix.t, &flag);
    if (g_MagicSwirlMatrix.t[2] > 0) {
        BattleAddDrawModePrim((OT_TYPE*)&g_CurrentDb->ot[g_MagicSwirlMatrix.t[2] >> 4], BLEND_ADD);
    }
    SetRotMatrix(&g_MagicSwirlMatrix);
    SetTransMatrix(&g_MagicSwirlMatrix);
    age = particle->frame + particle->startFrame;
    if (age >= SWIRL_FRAMES) {
        age -= SWIRL_FRAMES;
        g_MagicSwirl.color.r = g_MagicSwirl.color.g = g_MagicSwirl.color.b =
            (((age << 12) / SWIRL_FADE_FRAMES * -32) >> 12) + 32;
    } else {
        PRIM_WORD(g_MagicSwirl.color) = FT4_CODE_TRANS | 0x202020;
    }
    g_MagicSwirl.frameIndex = particle->frame * (u8)g_MagicSmokeFrames.frameCount / SWIRL_PARTICLE_FRAMES;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicSwirl, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        if (++particle->frame >= SWIRL_PARTICLE_FRAMES ||
            particle->frame + particle->startFrame >= SWIRL_FRAMES + SWIRL_FADE_FRAMES) {
            particle->startFrame = EFFECT_DONE;
            return;
        }
        particle->pos.vx += particle->velocity.vx;
        particle->pos.vy += particle->velocity.vy;
        particle->pos.vz += particle->velocity.vz;
        particle->velocity.vx = (particle->velocity.vx * 0xFF) >> 8;
        particle->velocity.vy = (particle->velocity.vy * 0xFF) >> 8;
        particle->velocity.vz = (particle->velocity.vz * 0x41) >> 6;
    }
}

void MagicUpdateSwirl(void) {
    MagicOdinEffect* effect = CURRENT_EFFECT;
    MagicParticle* particle;
    s32 first;
    s32 angle;
    s32 i;
    s32 j;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        for (j = 0; j < JET_COUNT; j++) {
            g_MagicJets[j].particlesLeft = 0;
        }
        MagicClearParticles();
        BattleEffectRegister(MagicUpdateParticles);
    }
    if (effect->frame < SWIRL_FRAMES) {
        first = effect->frame % (JET_COUNT / JETS_PER_FRAME) * JETS_PER_FRAME;
        for (i = first; i < first + JETS_PER_FRAME; i++) {
            particle = MagicAddParticle(MagicDrawSwirl);
            particle->startFrame = effect->frame;
            particle->pos.vx = rand() % 200 - 100;
            particle->pos.vy = rand() % 200 - 2100;
            particle->pos.vz = rand() % 200 - 3100;
            if (--g_MagicJets[i].particlesLeft == -1) {
                angle = (rand() & 0x7FF) + 1024;
                angle += g_MagicJetAngle;
                g_MagicJetAngle = angle;
                g_MagicJets[i].rotation.vx = angle;
                g_MagicJets[i].rotation.vy = 1024;
                g_MagicJets[i].rotation.vz = rand() % 128 + 384;
                g_MagicJets[i].speed = rand() % 50 + 100;
                g_MagicJets[i].particlesLeft = rand() % 2 + 3;
            }
            RotMatrixYXZ(&g_MagicJets[i].rotation, &g_MagicSwirlWork->matrix);
            g_MagicSwirlWork->vector.vx = 0;
            g_MagicSwirlWork->vector.vy = g_MagicJets[i].speed;
            g_MagicSwirlWork->vector.vz = 0;
            ApplyMatrixSV(&g_MagicSwirlWork->matrix, &g_MagicSwirlWork->vector, &particle->velocity);
            g_MagicJets[i].rotation.vx += 256;
        }
    } else {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicDrawMist(MagicParticle* particle) {
    s32 flag;

    SetRotMatrix(&g_MagicView);
    SetTransMatrix(&g_MagicView);
    RotTrans(&particle->pos, (VECTOR*)g_MagicMistMatrix.t, &flag);
    if (g_MagicMistMatrix.t[2] > 0) {
        BattleAddDrawModePrim((OT_TYPE*)&g_CurrentDb->ot[g_MagicMistMatrix.t[2] >> 4], BLEND_ADD);
    }
    SetRotMatrix(&g_MagicMistMatrix);
    SetTransMatrix(&g_MagicMistMatrix);
    g_MagicMist.frameIndex = particle->frame;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicMist, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        if (++particle->frame >= (u8)g_MagicSmokeFrames.frameCount) {
            particle->startFrame = EFFECT_DONE;
            return;
        }
        applyVector(&particle->pos, 0, -20, -40, +=);
    }
}

// Appears beside random bones of Odin's model.
void MagicUpdateMist(void) {
    MagicOdinEffect* effect = CURRENT_EFFECT;
    MagicParticle* particle;
    s32 bone;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    TransposeMatrix(&g_MagicView, &g_MagicMistWork->matrix);
    SetRotMatrix(&g_MagicMistWork->matrix);
    SetTransMatrix(&g_MagicMistWork->matrix);
    for (i = 0; i < 3; i++) {
        particle = MagicAddParticle(MagicDrawMist);
        bone = rand() % g_BattleModels[EFFECT_MODEL_SLOT].numBones;
        g_MagicMistWork->vector.vx = g_BattleModels[EFFECT_MODEL_SLOT].bones[bone].m.t[0] - g_MagicView.t[0];
        g_MagicMistWork->vector.vy = g_BattleModels[EFFECT_MODEL_SLOT].bones[bone].m.t[1] - g_MagicView.t[1];
        g_MagicMistWork->vector.vz = g_BattleModels[EFFECT_MODEL_SLOT].bones[bone].m.t[2] - g_MagicView.t[2];
        ApplyRotMatrix(&g_MagicMistWork->vector, &g_MagicMistWork->out);
        particle->pos.vx = g_MagicMistWork->out.vx + rand() % 400 - 200 - 1000;
        particle->pos.vy = g_MagicMistWork->out.vy + (rand() % 400 - 200);
        particle->pos.vz = g_MagicMistWork->out.vz + rand() % 400 - 200 + 500;
    }
    if (++effect->frame >= 30) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicDrawDust(MagicParticle* particle) {
    s32 flag;

    SetRotMatrix(&g_MagicView);
    SetTransMatrix(&g_MagicView);
    RotTrans(&particle->pos, (VECTOR*)g_MagicDustMatrix.t, &flag);
    if (g_MagicDustMatrix.t[2] > 0) {
        BattleAddDrawModePrim((OT_TYPE*)&g_CurrentDb->ot[g_MagicDustMatrix.t[2] >> 4], BLEND_ADD);
    }
    SetRotMatrix(&g_MagicDustMatrix);
    SetTransMatrix(&g_MagicDustMatrix);
    g_MagicDust.frameIndex = particle->frame;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicDust, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        if (++particle->frame >= (u8)g_MagicSmokeFrames.frameCount) {
            particle->startFrame = EFFECT_DONE;
            return;
        }
        particle->pos.vx += particle->velocity.vx;
        particle->pos.vy += particle->velocity.vy;
        particle->pos.vz += particle->velocity.vz;
        particle->velocity.vx = (particle->velocity.vx * 15) >> 4;
        particle->velocity.vy = (particle->velocity.vy * 33) >> 5;
        particle->velocity.vz = (particle->velocity.vz * 15) >> 4;
    }
}

// In a ring around Odin's feet, up and outwards.
void MagicSpawnDust(void) {
    MagicOdinEffect* effect = CURRENT_EFFECT;
    MagicParticle* particle;
    s32 distance;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    for (i = 0; i < 5; i++) {
        particle = MagicAddParticle(MagicDrawDust);
        g_MagicDustWork->vector.vx = rand() % 256 + 256;
        g_MagicDustWork->vector.vy = rand() % 1024 - 512;
        g_MagicDustWork->vector.vz = 0;
        distance = rand() % 200 + 300;
        particle->pos.vx = (distance * rsin(g_MagicDustWork->vector.vy)) >> 12;
        particle->pos.vy = 0;
        particle->pos.vz = (distance * rcos(g_MagicDustWork->vector.vy)) >> 12;
        RotMatrixYXZ(&g_MagicDustWork->vector, &g_MagicDustWork->matrix);
        g_MagicDustWork->vector.vx = 0;
        g_MagicDustWork->vector.vy = 0;
        g_MagicDustWork->vector.vz = rand() % 100 + 200;
        ApplyMatrixSV(&g_MagicDustWork->matrix, &g_MagicDustWork->vector, &particle->velocity);
    }
    if (++effect->frame >= 5) {
        effect->startFrame = EFFECT_DONE;
    }
}
