//! PSYQ=3.3 CC1=2.6.3
#include "sekika.h"
#include "hit_draw.h"

SVECTOR g_MagicDirection;

// The beams reach for the target, a pulse and coloured flares cover it, and a rock closes around it and breaks.
void MagicUpdatePath(void) {
    MagicStoneEffect* effect = CURRENT_EFFECT;
    MagicStoneEffect* child;
    SVECTOR drift; // of a flare, before its random yaw
    SVECTOR rotation;
    MATRIX matrix;
    s32 flag;
    s16 length;
    s16 angle;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        g_MagicDirection.vx = effect->velocity.vx - effect->pos.vx;
        g_MagicDirection.vy = effect->velocity.vy - effect->pos.vy;
        g_MagicDirection.vz = effect->velocity.vz - effect->pos.vz;
        length = SquareRoot0(g_MagicDirection.vx * g_MagicDirection.vx + g_MagicDirection.vy * g_MagicDirection.vy +
                             g_MagicDirection.vz * g_MagicDirection.vz);
        for (i = 0; i < 4; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister((void (*)(void))MagicDrawSight)];
            child->pos.vx = effect->pos.vx;
            child->pos.vy = effect->pos.vy;
            child->pos.vz = effect->pos.vz;
            child->velocity.vy = ratan2(effect->velocity.vx - effect->pos.vx, effect->velocity.vz - effect->pos.vz);
            child->type = i;
            child->radius = length;
            child->scale = length * 0x1500 / 2800;
        }
    }
    if (effect->frame == 45) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPulse)];
        BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->pos);
        BattlePlaySoundAtActor(0x188, effect->target, 0);
    }
    if (effect->frame >= 45 && effect->frame < 57) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPuff)];
        BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->pos);
        child->pos.vx += rand() % 1200 - 600;
        child->pos.vy += rand() % 1200 - 600;
        child->pos.vz += rand() % 1200 - 600;
        child->type = rand() % 3;
        child->scale = (rand() % 3) * 0x800 + 0x1000;
        angle = rand() % 4096;
        drift.vx = (rcos(angle) * 60) >> 12;
        drift.vy = (rsin(angle) * 60) >> 12;
        drift.vz = 0;
        rotation.vx = rotation.vz = 0;
        rotation.vy = rand() % 4096;
        RotMatrixYXZ(&rotation, &matrix);
        matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        RotTransSV(&drift, &child->velocity, &flag);
    }
    if (effect->frame == 55) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRock)];
        BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->pos);
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSparks)];
        BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->pos);
        child->pos.vy -= 1400;
        BattlePlaySoundAtActor(0x13C, effect->target, 0);
    }
    if (effect->frame == 85) {
        BattleQueueTargetImpact(effect->target);
        BattlePlaySoundAtActor(0x189, effect->target, 0);
    }
    if (++effect->frame == 100) {
        effect->startFrame = EFFECT_DONE;
        BattleStartStageFade(0, 10);
    }
}
