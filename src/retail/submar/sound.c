//! PSYQ=3.3 CC1=2.7.2 COMM=true

#include "submar.h"

#define SUB_BEHIND_COS -2048 // more than 120 degrees from the direction of the player

// How far a sound is at the side, from -2048 to 2048: half the cosine of the angle
// dot / 4, so one from ahead or behind is in the middle. No function: as an inline it gives other code.
#define GET_PAN(pan, dot, sideDot)                                                                 \
    if (dot < 0) {                                                                                 \
        dot = -dot;                                                                                \
    }                                                                                              \
    dot /= 4;                                                                                      \
    pan = g_SubSinCos[dot & (SUB_CIRCLE - 1)];                                                     \
    pan >>= 17;                                                                                    \
    if (sideDot < 0) {                                                                             \
        pan = -pan;                                                                                \
    }

// The mean of what the sounds have added, as a side and a volume.
#define GET_MEANS(panSum, volSum, count)                                                           \
    panSum /= 256;                                                                                 \
    volSum /= 256;                                                                                 \
    panSum /= count;                                                                               \
    volSum /= count;                                                                               \
    panSum /= 32;                                                                                  \
    volSum /= SUB_SND_VOL_DIV;                                                                     \
    if (panSum < AKAO_PAN_LEFT - AKAO_PAN_CENTER) {                                                \
        panSum = AKAO_PAN_LEFT - AKAO_PAN_CENTER;                                                  \
    }                                                                                              \
    if (panSum > AKAO_PAN_RIGHT - AKAO_PAN_CENTER) {                                               \
        panSum = AKAO_PAN_RIGHT - AKAO_PAN_CENTER;                                                 \
    }

// Like SubUpdateEnemySound for the torpedoes that move. Only those of the enemies set SUB_ALERT_TORPEDO, but
// SUB_ALERT_TORPEDO_BEHIND is set by those of the player as well.
void SubUpdateTorpedoSound(void) {
    s32 i;
    s32 count;
    s32 panSum;
    s32 volSum;
    s32 weight;
    s32 dot;
    s32 pan;
    SubTorpedo* torp;
    SubPlayer* player;

    count = 0;
    volSum = 0;
    panSum = 0;
    i = 0;
    player = &g_SubPlayer;
    torp = g_SubTorpedoes;
    for (; i < SUB_TORPEDOES; i++, torp++) {
        if (torp->flags & SUB_TORPEDO_MOVES) {
            if (torp >= &g_SubTorpedoes[SUB_PLAYER_TORPEDOES]) {
                player->alerts |= SUB_ALERT_TORPEDO;
            }
            weight = torp->dist;
            weight = SUB_SND_RANGE - weight;
            if (weight >= 0) {
                dot = torp->fwdDot;
                count++;
                if (dot < SUB_BEHIND_COS && (torp->flags & SUB_TORPEDO_RUNS)) {
                    player->alerts |= SUB_ALERT_TORPEDO_BEHIND;
                }
                GET_PAN(pan, dot, torp->sideDot);
                panSum += pan * weight;
                volSum += weight * weight;
            }
        }
    }

    if (count != 0) {
        GET_MEANS(panSum, volSum, count);
        if (volSum > AKAO_VOL_MAX) {
            volSum = AKAO_VOL_MAX;
        }
        if (volSum == 0) {
            volSum = 1;
        }
        g_AkaoCmd.opcode = AKAO_SLIDE_VOL_BALANCE_SLOT0;
        g_AkaoCmd.params[0] = SUB_SND_STEPS;
        g_AkaoCmd.params[1] = volSum;
        AkaoExec();
        panSum += AKAO_PAN_CENTER;
        g_AkaoCmd.opcode = AKAO_SLIDE_PAN_SLOT0;
        g_AkaoCmd.params[0] = SUB_SND_STEPS;
        g_AkaoCmd.params[1] = panSum;
    } else {
        g_AkaoCmd.opcode = AKAO_SLIDE_VOL_BALANCE_SLOT0;
        g_AkaoCmd.params[0] = 8;
        g_AkaoCmd.params[1] = 1;
        AkaoExec();
        g_AkaoCmd.opcode = AKAO_SLIDE_PAN_SLOT0;
        g_AkaoCmd.params[0] = 2;
        g_AkaoCmd.params[1] = AKAO_PAN_CENTER;
    }
    AkaoExec();
}

// Warns of the enemies that the sonar has found, and sets the volume and the side of the engines of all: the nearer
// they are, the more they count.
void SubUpdateEnemySound(void) {
    s32 count;
    s32 panSum;
    s32 volSum;
    s32 weight;
    s32 dot;
    s32 pan;
    SubEnemy* enemy;
    SubPlayer* player;

    count = 0;
    volSum = 0;
    panSum = 0;
    player = &g_SubPlayer;
    enemy = g_SubEnemies;
    do {
        if (enemy->flags & SUB_ENEMY_PRESENT) {
            if (enemy->lockState & SUB_LOCK_MASK) {
                player->alerts |= SUB_ALERT_ENEMY;
            }
            weight = enemy->dist;
            weight = SUB_SND_RANGE - weight;
            if (weight >= 0) {
                dot = enemy->fwdDot;
                count++;
                if (dot < SUB_BEHIND_COS && (enemy->flags & SUB_ENEMY_AIMS)) {
                    player->alerts |= SUB_ALERT_ENEMY_BEHIND;
                }
                GET_PAN(pan, dot, enemy->sideDot);
                panSum += pan * weight;
                volSum += weight * weight;
            }
        }
        enemy++;
    } while (enemy < &g_SubEnemies[SUB_ENEMIES]);

    if (count != 0) {
        GET_MEANS(panSum, volSum, count);
    }

    volSum += 24;
    panSum += AKAO_PAN_CENTER;
    if (volSum > AKAO_VOL_MAX) {
        volSum = AKAO_VOL_MAX;
    }

    g_AkaoCmd.opcode = AKAO_SLIDE_VOL_BALANCE_SLOT1;
    g_AkaoCmd.params[0] = SUB_SND_STEPS;
    g_AkaoCmd.params[1] = volSum;
    AkaoExec();
    g_AkaoCmd.opcode = AKAO_SLIDE_PAN_SLOT1;
    g_AkaoCmd.params[0] = SUB_SND_STEPS;
    g_AkaoCmd.params[1] = panSum;
    AkaoExec();
}
