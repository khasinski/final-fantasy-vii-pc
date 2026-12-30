//! PSYQ=3.3 CC1=2.6.3
#include "flame.h"

void MagicStartRight(s32 targets, s32 caster) {
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicFlipPage);
    MagicAnimationRegister(targets, caster, 0, MagicAttachRight);
}

void MagicStartLeft(s32 targets, s32 caster) {
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicFlipPage);
    MagicAnimationRegister(targets, caster, 0, MagicAttachLeft);
}

// Two streams begin wide apart and cross in front of the caster.
#define SWEEP_ANGLE 0x200
#define SWEEP_SPEED 56

#define START_SWEEP(function, update)                                                                                  \
    void function(s32 targets, s32 caster) {                                                                           \
        SVECTOR direction;                                                                                             \
        SVECTOR pos;                                                                                                   \
        MagicStreamEffect* effect;                                                                                     \
                                                                                                                       \
        BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);                                                               \
        BattleEffectRegister(MagicFlipPage);                                                                           \
        g_MagicTargets = targets;                                                                                      \
        BattleEntityGetCenter(targets, &direction);                                                                    \
        direction.vy = -500;                                                                                           \
        BattleGetPartPosition(caster, FIRST_BONE(caster), &pos);                                                       \
        direction.vx -= pos.vx;                                                                                        \
        direction.vy -= pos.vy;                                                                                        \
        direction.vz -= pos.vz;                                                                                        \
        effect = &g_BattleEffectSlots[BattleEffectRegister(update)];                                                   \
        effect->startFrame = caster;                                                                                   \
        effect->direction = direction;                                                                                 \
        effect->angle = SWEEP_ANGLE;                                                                                   \
        effect->turn = -SWEEP_SPEED;                                                                                   \
    }

START_SWEEP(MagicStartBoth, MagicUpdateBoth)
START_SWEEP(MagicStartMuzzles, MagicUpdateMuzzles)
