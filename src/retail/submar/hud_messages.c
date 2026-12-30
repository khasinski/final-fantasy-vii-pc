//! PSYQ=3.3 CC1=2.7.2 COMM=true

#include "submar.h"

#ifdef SUB_TRANSLATED
#define SUB_SCORE_BLANK_DIGIT 15
#else
#define SUB_SCORE_BLANK_DIGIT 12
#endif

// The five digits are the end of the text.
#define SCORE_DIGIT(i) g_SubTextScore[SUB_SCORE_LAST - 4 + (i)]

// Puts the score into its text: the damage of the enemies, the own hull and, after a victory, the time that is left,
// less 100 for every torpedo that g_SubMisses counts.
void SubUpdateScoreHud(void) {
    s32 score;
    s32 disp;
    s32 digit;
    s32 leadZero;
    SubEnemy* enemy;

    score = 0;
    enemy = g_SubEnemies;
    do {
        if (enemy->flags & SUB_ENEMY_PRESENT) {
            score += enemy->hp;
        }
        enemy++;
    } while (enemy < &g_SubEnemies[SUB_ENEMIES]);

    score = g_SubTotalEnemyHp - score;
    score += g_SubPlayer.hp;
    score += g_SubTimeBonus;
    score -= g_SubMisses * 100;
    if (score < 0) {
        score = 0;
    }
    if (score > 99999) {
        score = 99999;
    }

    leadZero = 1;

    digit = score / 10000;
    disp = digit;
    if (digit == 0) {
        disp = SUB_SCORE_BLANK_DIGIT;
    } else {
        leadZero = 0;
    }
    score -= digit * 10000;
    SCORE_DIGIT(0).u0 = disp << 4;

    digit = score / 1000;
    disp = digit;
    if (digit == 0 && leadZero == 1) {
        disp = SUB_SCORE_BLANK_DIGIT;
    } else {
        leadZero = 0;
    }
    score -= digit * 1000;
    SCORE_DIGIT(1).u0 = disp << 4;

    digit = score / 100;
    disp = digit;
    if (digit == 0 && leadZero == 1) {
        disp = SUB_SCORE_BLANK_DIGIT;
    } else {
        leadZero = 0;
    }
    score -= digit * 100;
    SCORE_DIGIT(2).u0 = disp << 4;

    digit = score / 10;
    disp = digit;
    if (digit == 0 && leadZero == 1) {
        disp = SUB_SCORE_BLANK_DIGIT;
    }
    digit = score - digit * 10;
    SCORE_DIGIT(3).u0 = disp << 4;

    SCORE_DIGIT(4).u0 = digit << 4;
}

#define SUB_COLOR_MARKED SUB_SPRITE_COLOR(0x808080)
#define SUB_COLOR_DIM SUB_SPRITE_COLOR(0x202020)

// Puts the number of the sunk enemies into the text of the end, before the number of all of them.
void SubSetSunkCount(void) {
    int digit;
    int value = g_SubEnemySunk + g_SubEnemySinking;

    digit = value / 10;
    g_SubTextTarget[SUB_TARGET_LAST - 4].u0 = digit * 16;
    digit = value % 10;
    digit *= 16;
    g_SubTextTarget[SUB_TARGET_LAST - 3].u0 = digit;
}

// Lights one of the two answers to the question whether to give up, and darkens the other one.
void SubMarkQuitChoice(int yes) {
    u32 yesColor = SUB_COLOR_MARKED;
    u32 noColor = SUB_COLOR_DIM;

    if (!yes) {
        yesColor = SUB_COLOR_DIM;
        noColor = SUB_COLOR_MARKED;
    }
    WORD(g_SubTextQuit[SUB_QUIT_LAST - 2].r0) = yesColor;
    WORD(g_SubTextQuit[SUB_QUIT_LAST].r0) = noColor;
}

// Puts the primitives of a part or a message into a layer that is empty. No function: as an inline it gives other code.
#define FILL_LAYER(layer, part)                                                                    \
    {                                                                                              \
        SubPrimSpan* span = part;                                                                  \
        void* head = span->head;                                                                   \
        void* tail = span->tail;                                                                   \
                                                                                                   \
        if (head != NULL && tail != NULL) {                                                        \
            addPrims(&g_SubHudOt[layer], head, tail);                                              \
        }                                                                                          \
    }

// Shows or hides one part of the display. Bug of the original: the last layer, SUB_LAYER_TINT, is linked to the word
// behind the table. That is the start of g_SubAlertOt, so the list still ends.
void SubSetHudLayer(u32 idx, s32 enable) {
    if (idx >= SUB_LAYERS) {
        return;
    }
    setaddr(&g_SubHudOt[idx], &g_SubHudOt[idx + 1]);
    if (enable == 1) {
        FILL_LAYER(idx, &g_SubHudPrims[idx]);
    }
}

// Shows one of the messages over the picture, or none.
void SubShowMessage(s32 idx) {
    setaddr(&g_SubHudOt[SUB_LAYER_MESSAGE], &g_SubHudOt[SUB_LAYER_MESSAGE + 1]);
    if (idx != SUB_MESSAGE_NONE) {
        FILL_LAYER(SUB_LAYER_MESSAGE, &g_SubMessagePrims[idx]);
    }
}

// The same for a second message, which is the score.
void SubShowSecondMessage(s32 idx) {
    setaddr(&g_SubHudOt[SUB_LAYER_SECOND_MESSAGE], &g_SubHudOt[SUB_LAYER_SECOND_MESSAGE + 1]);
    if (idx != SUB_MESSAGE_NONE) {
        FILL_LAYER(SUB_LAYER_SECOND_MESSAGE, &g_SubMessagePrims[idx]);
    }
}

// Shows what the player is warned of, and makes the alert music louder the more there is.
void SubUpdateAlertPrims(void) {
    u32 flags = g_SubPlayer.alerts;
    s32 level = 0;

    if (flags & SUB_ALERT_FLOOR_MASK) {
        SubModeSprite* prim = &g_SubAlertSprites[0];
        g_SubAlertSprites[0].sprite.clut = g_SubGaugeTimInfo.clut + SUB_CLUT_LAMP;
        if (flags & SUB_ALERT_FLOOR_HIT) {
            g_SubAlertSprites[0].sprite.clut = g_SubGaugeTimInfo.clut + SUB_CLUT_ALARM;
        }
        addPrim(&g_SubAlertOt[0], prim);
        level = 1;
    }
    if (flags & SUB_ALERT_MINE) {
        addPrim(&g_SubAlertOt[1], &g_SubAlertSprites[1]);
        level += 2;
    }
    if (flags & SUB_ALERT_ENEMY) {
        addPrim(&g_SubAlertOt[2], &g_SubAlertSprites[2]);
        level += 3;
    }
    if (flags & SUB_ALERT_TORPEDO) {
        addPrim(&g_SubAlertOt[2], &g_SubAlertSprites[3]);
        level += 5;
    }

    if (level != 0) {
        level <<= 3;
        if (level > AKAO_VOL_MAX) {
            level = AKAO_VOL_MAX;
        }
    } else {
        level = 1;
    }
    g_SubAlertVolume = level;
}
