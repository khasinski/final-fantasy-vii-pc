//! PSYQ=3.3 CC1=2.6.3

#include "confu.h"

// The doll comes down over the head of one target or the middle of a group, and stars start from there.
void MagicBeginStars(void) {
    MagicOrbitEffect* effect;
    MagicOrbitEffect* stars;
    SVECTOR head;
    s32 count;
    s32 target;
    s32 radius;
    s32 i;

    COUNT_TARGETS(i, count, (1 << i) & g_MagicTargets, target);
    effect = (MagicOrbitEffect*)CURRENT_EFFECT;
    effect->startFrame = EFFECT_DONE;
    effect = (MagicOrbitEffect*)&g_BattleEffectSlots[BattleEffectRegister(MagicUpdateGroup)];
    if (count == 1) {
        BattleGetPartPosition(target, FIRST_BONE(target), &effect->pos);
        BattleGetPartPosition(target, g_BattleModels[target].boneIndices[PART_HEAD], &head);
        radius = 0x460;
        effect->pos.vy = head.vy - 0x1C0;
        stars = (MagicOrbitEffect*)&g_BattleEffectSlots[BattleEffectRegister(MagicSpawnOrbit)];
        stars->pos = effect->pos;
        stars->radius = radius;
    } else {
        BattleEntityGetCenter(g_MagicTargets, &effect->pos);
        radius = 0xA80;
        effect->pos.vy = -0x620;
        stars = (MagicOrbitEffect*)&g_BattleEffectSlots[BattleEffectRegister(MagicSpawnFallingStars)];
        stars->pos = effect->pos;
        stars->radius = radius;
    }
    effect->pos.vy -= DESCENT_FRAMES * DESCENT_SPEED;
    effect->angle = (g_BattleModels[g_MagicCaster].rootRot.vy + 0x800) & 0xFFF;
    effect->descent = DESCENT_SPEED;
}
