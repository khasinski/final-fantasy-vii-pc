//! PSYQ=3.3 CC1=2.6.3
#include "jet.h"

#define SPLASH_START_FRAME 6
#define HIT_FRAME 10
#ifdef RETAIL_JP
#define PATH_FRAMES 15
#else
#define PATH_FRAMES 20
#define DROPS_PER_FRAME 10
#endif

void MagicUpdatePath(void) {
    MagicJetEffect* effect = CURRENT_EFFECT;
    MagicJetEffect* child;
    SVECTOR rotation; // of a drop. The Japanese release has none, but reserves this space and that of the matrix
#ifndef RETAIL_JP
    SVECTOR speed;
#endif
    SVECTOR path;
    MATRIX matrix;
    s16 length;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawJet)];
        child->yaw = ratan2(effect->velocity.vx - effect->pos.vx, effect->velocity.vz - effect->pos.vz);
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        path.vx = child->velocity.vx = effect->velocity.vx - effect->pos.vx;
        path.vy = child->velocity.vy = effect->velocity.vy - effect->pos.vy;
        path.vz = child->velocity.vz = effect->velocity.vz - effect->pos.vz;
        length = SquareRoot0(path.vx * path.vx + path.vy * path.vy + path.vz * path.vz);
        child->length = (length << 12) / JET_BASE_LENGTH;
    }
    if (effect->frame == HIT_FRAME) {
        BattleQueueTargetImpact(effect->target);
    }
    if (effect->frame >= SPLASH_START_FRAME && effect->frame < HIT_FRAME) {
        for (i = 0; i < 2; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSplash)];
            BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->pos);
            child->pos.vx += rand() % 1200 - 600;
            child->pos.vy += rand() % 1200 - 600;
            child->pos.vz += rand() % 1200 - 600;
            child->picture = 0;
        }
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSplash)];
        BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->pos);
        child->pos.vx += rand() % 600 - 300;
        child->pos.vy += rand() % 600 - 300;
        child->pos.vz += rand() % 600 - 300;
        child->picture = 1;
#ifndef RETAIL_JP
        for (i = 0; i < DROPS_PER_FRAME; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDrop)];
            BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->pos);
            speed.vx = 0;
            speed.vy = 0;
            speed.vz = rand() % 100 + 250;
            rotation.vx = rand();
            rotation.vy = rand();
            rotation.vz = 0;
            RotMatrix(&rotation, &matrix);
            ApplyMatrixSV(&matrix, &speed, &child->velocity);
        }
#endif
    }
    if (++effect->frame == PATH_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}
