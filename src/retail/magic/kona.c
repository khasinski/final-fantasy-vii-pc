//! PSYQ=3.3 CC1=2.6.3
#include "kona.h"

#define FLASH_FRAMES 100
#define THREAD_FRAMES 32
#define DISC_FRAMES 30
#define DISC_SPAWN_FRAMES 20 // with new sparkles
#define DISC_START 48
#define HIT_FRAME 70
#define ATTACK_FRAMES 80

s16 g_MagicFlashLevel;
extern SpriteRenderDesc g_MagicSparkle;
extern SpriteAnim* g_MagicSparkleFrames[];
extern ModelRenderDesc g_MagicGlowDisc;
extern SVECTOR g_MagicGlowDiscRotation;
s32 g_MagicOrbFrameCount; // of its animation
extern SpriteRenderDesc g_MagicOrb;
extern SpriteRenderDesc g_MagicMoon;
s32 g_MagicMoonFrameCount;

void MagicDrawFlash(void) {
    MagicPowderEffect* effect = CURRENT_EFFECT;

    g_BattlePrim = BattleAddScreenFlash(g_MagicFlashLevel, 0, g_MagicFlashLevel);
    if (!g_BattlePaused) {
        if (effect->frame < 16) {
            g_MagicFlashLevel += 3;
        }
        if (effect->frame >= FLASH_FRAMES - 15) {
            g_MagicFlashLevel -= 3;
        }
        if (++effect->frame == FLASH_FRAMES) {
            g_MagicFlashDone = 1;
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The first kind is larger and sinks.
void MagicDrawSparkle(void) {
    MagicPowderEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, effect->kind == 0 ? 0x3000 : 0x2000, 0);
    g_MagicSparkle.frameIndex = effect->frame;
    g_MagicSparkle.frames = g_MagicSparkleFrames[effect->kind];
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSparkle, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->kind == 0) {
            effect->pos.vy += 20;
        }
        if (++effect->frame == g_MagicSparkleFrames[effect->kind]->frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// A disc of light at the target that faces the camera, widens and fades. Meanwhile sparkles appear in a circle around
// the target, lower and lower.
void MagicDrawGlowDisc(void) {
    MATRIX matrix;
    MATRIX turn;
    s32 flag;
    s16 i;
    MagicPowderEffect* effect = CURRENT_EFFECT;
    MagicPowderEffect* child;
    s16 angle;
    s32 offset;
    s32 height;

    for (i = 0; i < 3; i++) {
        matrix.m[0][i] = matrix.m[1][i] = matrix.m[2][i] = 0;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->pos, (VECTOR*)matrix.t, &flag);
    matrix.m[0][0] = matrix.m[1][1] = matrix.m[2][2] = effect->frame * 300 + 0x800;
    RotMatrixYXZ(&g_MagicGlowDiscRotation, &turn);
    MulMatrix(&matrix, &turn);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    g_MagicGlowDisc.color = effect->frame * 128;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicGlowDisc, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame < DISC_SPAWN_FRAMES) {
            for (i = 0; i < 2; i++) {
                angle = rand() % 4096;
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSparkle)];
                child->pos.vx = effect->pos.vx + ((rsin(angle) * 600) >> 12);
                offset = rand();
                height = (u16)effect->pos.vy + effect->frame * 50;
                child->pos.vy = offset % 800 + height - 1000;
                child->pos.vz = effect->pos.vz + ((rcos(angle) * 600) >> 12);
                child->kind = 0;
            }
        }
        if (++effect->frame == DISC_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// An orb with a smaller one that circles around it.
void MagicDrawOrb(void) {
    SVECTOR pos;
    MagicOrb* orb = &g_MagicOrbs[g_MagicOrbIndex];

    BattleSetBillboardMatrix(&orb->pos, 0x2000, 0);
    g_MagicOrb.frameIndex = orb->picture;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicOrb, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    pos.vx = orb->pos.vx + ((rcos(orb->angle) * orb->radius) >> 12);
    pos.vy = orb->pos.vy + ((rsin(orb->angle) * orb->radius) >> 12);
    pos.vz = orb->pos.vz;
    BattleSetBillboardMatrix(&pos, orb->scale, 0);
    g_MagicMoon.frameIndex = orb->frame % g_MagicMoonFrameCount;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicMoon, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        orb->pos.vx += orb->velocity.vx;
        orb->pos.vy += orb->velocity.vy;
        orb->pos.vz += orb->velocity.vz;
        orb->angle += 0x100;
        if (++orb->frame >> 1 == g_MagicOrbFrameCount) {
            orb->state = EFFECT_DONE;
        }
    }
}

// Leaves an orb every other frame. Each drifts to the side its place in the thread gives it.
void MagicUpdateThread(void) {
    SVECTOR rotation;
    SVECTOR offset;
    MATRIX matrix;
    s32 flag;
    MagicPowderEffect* effect = CURRENT_EFFECT;
    MagicOrb* orb;
    s16 radius;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame % 2 == 0) {
        radius = ((rsin(effect->frame << 6) * 320) >> 12) + 320;
        orb = &g_MagicOrbs[MagicAddOrb()];
        orb->pos.vx = effect->pos.vx;
        orb->pos.vy = effect->pos.vy;
        orb->pos.vz = effect->pos.vz;
        orb->picture = effect->frame >> 1;
        orb->scale = radius * 10 + 0x1000;
        orb->radius = radius;
        orb->angle = rand() % 4096;
        offset.vx = 0;
        offset.vy = 0;
        offset.vz = effect->speed;
        rotation.vx = 0;
        rotation.vy = -rsin(effect->frame * 136) / 16;
        rotation.vz = 0x200;
        RotMatrixZYX(&rotation, &matrix);
        RotMatrixY(effect->angle, &matrix);
        matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        RotTransSV(&offset, &orb->velocity, &flag);
    }
    if (++effect->frame == THREAD_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicUpdatePath(void) {
    MagicPowderEffect* effect = CURRENT_EFFECT;
    MagicPowderEffect* child;
    SVECTOR rotation; // unused, like `matrix`: left over, MagicUpdatePath in mizu.c turns its drops by them
    SVECTOR distance;
    MATRIX matrix;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateThread)];
        child->angle = ratan2(effect->targetPos.vx - effect->pos.vx, effect->targetPos.vz - effect->pos.vz);
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        distance.vx = effect->targetPos.vx - child->pos.vx;
        distance.vz = effect->targetPos.vz - child->pos.vz;
        child->speed = SquareRoot0(distance.vx * distance.vx + distance.vz * distance.vz) / 24;
    }
    if (effect->frame == HIT_FRAME) {
        BattleQueueTargetImpact(effect->target);
    }
    if (effect->frame == DISC_START) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawGlowDisc)];
        child->pos.vx = effect->targetPos.vx;
        child->pos.vy = effect->targetPos.vy;
        child->pos.vz = effect->targetPos.vz;
        BattlePlaySoundAtActor(0x19B, effect->target, 0);
    }
    if (++effect->frame == ATTACK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}
