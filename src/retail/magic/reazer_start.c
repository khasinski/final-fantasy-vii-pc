//! PSYQ=3.3 CC1=2.6.3
#include "reazer.h"
#include "pages.h"

// Sends the bolts off within twelve frames, up to three in one, each to a random point about the target.
void MagicUpdateReazer(void) {
    MagicMatraEffect* effect = CURRENT_EFFECT;
    VECTOR direction;
    VECTOR side;
    MATRIX unused; // the original reserves this space
    s16 launchFrames[MISSILE_COUNT] = {1, 1, 1, 2, 3, 3, 5, 6, 8, 9, 10, 11};
    MATRIX matrix;
    MagicMissile* missile;
    s32 slot;
    s32 radius;
    s32 i;
    s32 j;
    s32 k;

    if (g_BattlePaused) {
        return;
    }
    if (effect->next < MISSILE_COUNT) {
        radius = effect->size;
        for (i = 0; i < MISSILE_COUNT; i++) {
            if (effect->frame == launchFrames[i]) {
                j = radius >> 1;
                j *= j;
                k = radius * 2;
                slot = effect->next;
                effect->next++;
                g_BattleEffectSlots[BattleEffectRegister(MagicUpdateBolt)].pos.vx = slot;
                g_MagicMissiles[slot].state = MISSILE_LAUNCH;
                g_MagicMissiles[slot].pos = g_MagicOrigin;
                missile = &g_MagicMissiles[slot];
                missile->hit = effect->pos;
                g_MagicMissiles[slot].goal = missile->hit;
                g_MagicMissiles[slot].goal.vx += rand() % k - radius;
                g_MagicMissiles[slot].goal.vy += rand() % k - radius;
                g_MagicMissiles[slot].goal.vz += rand() % k - radius;
                g_MagicMissiles[slot].goal.pad = radius;
                g_MagicMissiles[slot].reach = j;
                g_MagicMissiles[slot].write = 0;
                g_MagicMissiles[slot].read = 0;
                j = rand() % 0x1000;
                direction.vx = g_MagicMissiles[slot].goal.vx - g_MagicOrigin.vx;
                direction.vy = g_MagicMissiles[slot].goal.vy - g_MagicOrigin.vy;
                direction.vz = g_MagicMissiles[slot].goal.vz - g_MagicOrigin.vz;
                side.vx = -direction.vy - direction.vz;
                side.vy = direction.vx - direction.vz;
                side.vz = direction.vx + direction.vy;
                VectorNormal(&direction, &direction);
                VectorNormal(&side, &side);
                MagicRotateAboutAxis(j, &matrix, &direction);
                ApplyMatrixLV(&matrix, &side, &side);
                g_MagicMissiles[slot].direction = direction;
                g_MagicMissiles[slot].side = side;
                for (j = MISSILE_TRAIL - 1; j >= 0; j--) {
                    g_MagicMissiles[slot].trail[j].pad = 0;
                }
            }
        }
    }
    if (g_MagicHitCount >= 8) {
        if (g_MagicEndFrame == 15) {
            BattleQueueTargetImpact(g_MagicTarget);
        }
        g_MagicEndFrame++;
    }
    if (g_MagicEndFrame >= 20) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}

void MagicBeginAnimation(void) {
    MagicMatraEffect* slots = g_BattleEffectSlots;
    MagicMatraEffect* effect;
    s32 radius;

    g_BattleEffectSlots[g_BattleEffectCursor].startFrame = EFFECT_DONE;
    effect = &slots[BattleEffectRegister(MagicUpdateReazer)];
    BattleGetPartPosition(g_MagicTarget, FIRST_BONE(g_MagicTarget), &effect->pos);
    radius = g_BattleModels[g_MagicTarget].collisionRadius + 170;
    if (radius > MAX_UNIT_RADIUS_SMALL) {
        radius = MAX_UNIT_RADIUS_SMALL;
    }
    effect->size = radius;
    effect->next = 0;
    BattleGetPartPosition(g_MagicCaster, FIRST_BONE(g_MagicCaster), &g_MagicOrigin);
    g_MagicOriginSize = g_BattleModels[g_MagicCaster].collisionRadius + 300;
    if (g_MagicOriginSize > MAX_UNIT_RADIUS) {
        g_MagicOriginSize = MAX_UNIT_RADIUS;
    }
}

// MagicSelectPage with what looks like leftover debugging: the triangle counters of
// the battle module receive the number of effects and the last two slots in use.
void MagicSelectReazerPage(void) {
    s32 i;

    g_MagicPrimBuffer = g_DbIndex == 0 ? g_MagicPages[0] : g_MagicPages[1];
    if (g_BattleEffectCount < 2) {
        *g_MagicPageTask = EFFECT_DONE;
    }
    g_BattleTrianglesTested = g_BattleEffectCount;
    for (i = 0; i < LEN(g_BattleEffectCallbacks); i++) {
        if (g_BattleEffectCallbacks[i] != NULL) {
            g_BattleTrianglesDrawn = (g_BattleTrianglesDrawn << 8) | i;
        }
    }
}

void MagicStart(s32 targets, s32 caster) {
    s32 i;
    s32 count;

    g_MagicPageTask = (s32*)&g_BattleEffectSlots[BattleEffectRegister(MagicSelectReazerPage)];
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    COUNT_TARGETS(i, count, (targets >> i) & 1, g_MagicTarget);
    g_MagicCaster = caster;
    g_MagicEndFrame = 0;
    g_MagicHitCount = 0;
    g_MagicMissCount = 0;
    BattleEffectRegister(MagicBeginAnimation);
    BattleAkaoCommand(AKAO_PLAY_SLOT2, BattleEntityGetStereoPan(targets), SFX_LASER);
}
