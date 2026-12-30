//! PSYQ=3.3 CC1=2.6.3
#include "sldfang_ribbons.h"

#define RIBBONS 3
#define SET_COLOR(color, red, green, blue) (color).r = red, (color).g = green, (color).b = blue

s32 g_MagicTargets;
s32 g_MagicTarget;
s32 g_MagicNextSpark;
extern u32 g_MagicTextures[];

void MagicUpdateAttack(void) {
    SVECTOR center;
    MagicRibbonEffect* effect;
    MagicRibbonEffect* added;
    s32 trail;
    s32 i;

    if (!g_BattlePaused) {
        effect = CURRENT_EFFECT;
        if (effect->frame == 12) {
            trail = effect->trail;
            for (i = 0; i < RIBBONS; i++) {
                added = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRibbon)];
                added->trail = trail;
                added->angle = i * 1360;
                added->radius = 120;
                added->reach = -600;
                BattleGetPartPosition(g_MagicCaster, g_BattleModels[g_MagicCaster].boneIndices[PART_HEAD],
                                      &g_MagicTrailPoints[trail][0]);
                g_MagicTrailPoints[trail][0].vy = TRAIL_HEIGHT;
                MagicTrailPush(&g_MagicTrails[trail], &g_MagicTrailPoints[trail][0]);
                trail++;
            }
            effect->trail = trail;
            BattleAkaoCommand(AKAO_PLAY_SOUND, AKAO_PAN_CENTER, 0x186);
        }
        if (effect->frame == 27) {
            BattleGetPartPosition(g_MagicCaster, FIRST_BONE(g_MagicCaster), &center);
            added = &g_BattleEffectSlots[BattleEffectRegister(MagicAddHitSparks)];
            added->pos.vx = effect->pos.vx;
            added->pos.vy = center.vy;
            added->pos.vz = effect->pos.vz;
            effect->startFrame = EFFECT_DONE;
            BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&added->pos), 0x1A3);
        }
        effect->frame++;
    }
}

// Two sets of ribbons, the second one wider and shorter.
void MagicUpdateBigAttack(void) {
    SVECTOR center;
    MagicRibbonEffect* effect;
    MagicRibbonEffect* added;
    s32 trail;
    s32 i;

    if (!g_BattlePaused) {
        effect = CURRENT_EFFECT;
        if (effect->frame == 12) {
            trail = effect->trail;
            for (i = 0; i < RIBBONS; i++) {
                added = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRibbon)];
                added->trail = trail;
                added->angle = i * 1360;
                added->radius = 120;
                added->reach = -600;
                BattleGetPartPosition(g_MagicCaster, g_BattleModels[g_MagicCaster].boneIndices[PART_HEAD],
                                      &g_MagicTrailPoints[trail][0]);
                g_MagicTrailPoints[trail][0].vy = TRAIL_HEIGHT;
                MagicTrailPush(&g_MagicTrails[trail], &g_MagicTrailPoints[trail][0]);
                trail++;
            }
            effect->trail = trail;
            BattleAkaoCommand(AKAO_PLAY_SOUND, AKAO_PAN_CENTER, 0x186);
        }
        if (effect->frame == 21) {
            trail = effect->trail;
            for (i = 0; i < RIBBONS; i++) {
                added = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawShortRibbon)];
                added->trail = trail;
                added->angle = i * 1360 + 1000;
                added->radius = 300;
                added->reach = -800;
                BattleGetPartPosition(g_MagicCaster, g_BattleModels[g_MagicCaster].boneIndices[PART_HEAD],
                                      &g_MagicTrailPoints[trail][0]);
                g_MagicTrailPoints[trail][0].vy = TRAIL_HEIGHT;
                MagicTrailPush(&g_MagicTrails[trail], &g_MagicTrailPoints[trail][0]);
                trail++;
            }
            effect->trail = trail;
        }
        if (effect->frame == 27) {
            BattleGetPartPosition(g_MagicCaster, FIRST_BONE(g_MagicCaster), &center);
            added = &g_BattleEffectSlots[BattleEffectRegister(MagicAddBigHitSparks)];
            added->pos.vx = effect->pos.vx;
            added->pos.vy = center.vy;
            added->pos.vz = effect->pos.vz;
            i = g_BattleModels[g_MagicCaster].collisionRadius + 256;
            if (i > MAX_UNIT_RADIUS) {
                i = MAX_UNIT_RADIUS;
            }
            added->angle = i; // never read: MagicAddBigHitSparks has a fixed range
            effect->startFrame = EFFECT_DONE;
            BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&added->pos), 0x1A3);
        }
        effect->frame++;
    }
}

void MagicBeginAttack(void) {
    MagicRibbonEffect* effect;

    effect = CURRENT_EFFECT;
    effect->startFrame = EFFECT_DONE;
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateAttack)];
    BattleGetPartPosition(g_MagicTarget, FIRST_BONE(g_MagicTarget), &effect->pos);
    effect->trail = 0;
    SET_COLOR(g_MagicRibbonLooks[0].far, 0x20, 0x20, 0x88);
    SET_COLOR(g_MagicRibbonLooks[0].color, 0, 0, 8);
    g_MagicRibbonLooks[0].spin = -48;
    g_MagicRibbonLooks[0].twist = 64;
    SET_COLOR(g_MagicRibbonLooks[1].far, 0x28, 0x28, 0xA0);
    SET_COLOR(g_MagicRibbonLooks[1].color, 0, 0, 8);
    g_MagicRibbonLooks[1].spin = -144;
    g_MagicRibbonLooks[1].twist = 82;
    MagicClearTrails();
}

void MagicBeginBigAttack(void) {
    MagicRibbonEffect* effect;

    effect = CURRENT_EFFECT;
    effect->startFrame = EFFECT_DONE;
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateBigAttack)];
    BattleGetPartPosition(g_MagicTarget, FIRST_BONE(g_MagicTarget), &effect->pos);
    effect->trail = 0;
    SET_COLOR(g_MagicRibbonLooks[0].far, 0x88, 0x20, 0x20);
    SET_COLOR(g_MagicRibbonLooks[0].color, 8, 0, 0);
    g_MagicRibbonLooks[0].spin = -48;
    g_MagicRibbonLooks[0].twist = 64;
    SET_COLOR(g_MagicRibbonLooks[1].far, 0xA0, 0x28, 0x28);
    SET_COLOR(g_MagicRibbonLooks[1].color, 8, 0, 0);
    g_MagicRibbonLooks[1].spin = -144;
    g_MagicRibbonLooks[1].twist = 82;
    MagicClearTrails();
}

void MagicStartVariant(s32 targets, s32 caster, s32 big) {
    s32 count;
    s32 i;

    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTextures, 0, 0, 0);
    g_MagicTargets = targets; // not read
    COUNT_TARGETS(i, count, (targets >> i) & 1, g_MagicTarget);
    g_MagicCaster = caster;
    if (big) {
        BattleEffectRegister(MagicBeginBigAttack);
    } else {
        BattleEffectRegister(MagicBeginAttack);
    }
    g_MagicNextSpark = 0;
}
