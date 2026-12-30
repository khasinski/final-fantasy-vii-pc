//! PSYQ=3.3
#include "anim_step.h"
#include "combat.h"

// Whether a unit can meet others in a duel.
s16 CondorCanFight(CondorUnit* unit) { return CondorIsFighter(unit); }

// The red glow of a dead unit fades out as deadTimer counts down from 0x50 to 0.
void CondorUpdateDeathDissolve(CondorUnit* unit) {
    s32 i;
    s32 count;
    CondorFxTri* tri;

    count = g_CondorFxShapes[CONDOR_FX_DYING].count;
    tri = g_CondorFxShapes[CONDOR_FX_DYING].tris;
    for (i = 0; i < count; i++, tri++) {
        setRGB0(&tri->polys[g_CondorBufIdx], unit->deadTimer, 0, 0);
        setRGB1(&tri->polys[g_CondorBufIdx], unit->deadTimer, 0, 0);
        setRGB2(&tri->polys[g_CondorBufIdx], unit->deadTimer, 0, 0);
    }
}

void CondorUpdateUnitAnims(void) { CondorStepAllUnitAnims(); }

// Lets a dead unit go away, when no other one is doing so. The battle is won when it was the commander.
static inline void CondorUpdateDying(CondorUnit* unit, s32 i) {
    u16 x;

    if (g_CondorDyingActive == 0) {
        if (unit->deadTimer == CONDOR_DEAD) {
            x = unit->pos.vx;
            unit->deadTimer = 0x50;
            g_CondorSoundCmd = CONDOR_SOUND_CHANNEL3;
            g_CondorSoundId = CONDOR_SOUND_DEATH;
            g_CondorSoundParam1 = CONDOR_PAN(x);
            AkaoExec();
            CondorBuildFxMesh(unit, CONDOR_FX_DYING);
            g_CondorDyingActive = 1;
            g_CondorDyingIdx = i;
        }
    } else if (g_CondorDyingIdx == i) {
        if (unit->deadTimer != CONDOR_DEAD) {
            unit->deadTimer -= 2;
            if (unit->deadTimer <= 0) {
                unit->deadTimer = 0;
                unit->flags = 0;
                g_CondorDyingIdx = -1;
                g_CondorDyingActive = 0;
                if (unit->type == CONDOR_COMMANDER && g_CondorOutcome == 0) {
                    g_CondorOutcome = CONDOR_WON;
                }
            } else {
                CondorUpdateDeathDissolve(unit);
            }
        } else {
            unit->deadTimer = 0x3C;
        }
    }
}

// Moves all the units, takes the dead ones away one at a time, and finds how close the enemies are
// to the fort and how far the player can place soldiers. It never sets its result.
s32 CondorUpdateAllUnits(void) {
    s32 i;
    CondorUnit* unit;
    s32 enemyY;
    s32 deployY;
    s16 oldAdvance;
    s16 y;

    enemyY = CONDOR_MAP_HEIGHT;
    deployY = CONDOR_FIRST_DEPLOY_LINE_Y;
    unit = g_CondorUnits;
    for (i = 0; i < CONDOR_FIGHTERS; unit++, i++) {
        if (unit->flags == 0) {
            continue;
        }
        if (unit->deadTimer == 0) {
            if (unit->flags & CONDOR_UNIT_HURT) {
                CondorUpdateHurtTimer(unit);
            }
        }
        if (unit->deadTimer != 0) {
            CondorUpdateDying(unit, i);
            continue;
        }
        if (unit->type >= CONDOR_ENEMY) {
            if (enemyY >= unit->pos.vy) {
                enemyY = unit->pos.vy;
            }
        } else {
            y = unit->pos.vy + (unit->sight << 4);
            if (y >= deployY) {
                deployY = y;
            }
        }
        if (!(unit->flags & CONDOR_UNIT_DUEL)) {
            if (g_CondorUiState < CONDOR_UI_COMMANDS && g_CondorPauseFlag == 0) {
                unit->stepTimer -= g_CondorSpeedStep;
                if (unit->stepTimer == 0 || unit->stepTimer > 0xFEFF) {
                    unit->stepTimer = unit->stepReload;
                    CondorUpdateUnitAction(unit, i);
                }
            }
        } else {
            if (g_CondorUiState < CONDOR_UI_COMMANDS && g_CondorNotice == 0) {
                if (CondorIsFighter(unit)) {
                    CondorUpdateMeleeDuel(unit, i);
                }
            }
        }
        CondorStepUnitAnim(unit);
    }

    oldAdvance = g_CondorEnemyAdvance;
    if (enemyY <= CONDOR_FORT_Y) {
        g_CondorEnemyAdvance = CONDOR_GAUGE_HEIGHT;
    } else {
        g_CondorEnemyAdvance = CONDOR_GAUGE_HEIGHT - (enemyY - CONDOR_FORT_Y) / 6;
    }
    if (g_CondorEnemyAdvance < CONDOR_GAUGE_WARNING && oldAdvance >= CONDOR_GAUGE_WARNING) {
        g_CondorSoundCmd = CONDOR_SOUND_CHANNEL1;
        g_CondorSoundParam1 = CONDOR_PAN_MIDDLE;
        g_CondorSoundId = 0;
        AkaoExec();
    }
    g_CondorDeployLineY = deployY;
    if (deployY >= CONDOR_LAST_DEPLOY_LINE_Y) {
        g_CondorDeployLineY = CONDOR_LAST_DEPLOY_LINE_Y;
    }
    return 0;
}

// Counts down until the unit can be hurt again.
void CondorUpdateHurtTimer(CondorUnit* unit) {
    if (unit->hitTimer != 0) {
        unit->hitTimer--;
        if (unit->hitTimer == 0) {
            unit->flags &= 0xFF & ~CONDOR_UNIT_HURT;
            if (unit->anim != CONDOR_ANIM_ATTACK) {
                unit->anim = CONDOR_ANIM_WALK;
                CondorResetUnitAnim(unit);
            }
        }
    }
}

// Gives a unit some of its points back and shows how many.
void CondorHealUnit(CondorUnit* unit) {
    s16 amount;
    s16 slot;
    s16 hp;

    amount = CONDOR_DATA_HEADER[CONDOR_DATA_HEAL_AMOUNT];
    unit->flags &= 0xFF & ~CONDOR_UNIT_HEALED;
    slot = CondorFreePopup();
    if (slot != CONDOR_NO_POPUP) {
        g_CondorPopups[slot].timer = (s16)(CONDOR_POPUP_HEAL | 1);
        g_CondorPopups[slot].value = amount;
        g_CondorPopups[slot].x = unit->pos.vx;
        g_CondorPopups[slot].y = unit->pos.vy;
        CondorInitPopupDigits(slot, amount);
    }
    CondorPlayMenuSound(CONDOR_SOUND_OK);
    hp = unit->hp;
    hp += amount;
    if (hp >= unit->maxHp) {
        unit->flags &= 0xFF & ~CONDOR_UNIT_HEALED;
        hp = unit->maxHp;
    }
    unit->hp = hp;
    if (g_CondorCurUnit != -1) {
        CondorDrawUnitHpText();
    }
}

void CondorUpdateUnitAction(CondorUnit* unit, s32 index) {
    u16 flags;

    flags = unit->flags;
    if (flags & CONDOR_UNIT_HEALED) {
        CondorHealUnit(unit);
    }
    if (!(flags & (CONDOR_UNIT_HURT | CONDOR_UNIT_HEALED))) {
        CondorChooseUnitAction(unit, index);
    }
}

// A unit that has met another one gives and takes blows until they are apart again.
void CondorUpdateMeleeDuel(CondorUnit* unit, s32 index) {
    s32 other; // the number of the other one, and then the result of the blow

    if (CondorOverlapAt(unit, unit->opponent) != -1) {
        if (unit->duelStep == CONDOR_DUEL_NONE) {
            other = g_CondorUnits[index].opponent;
            if (g_CondorUnits[other].duelStep == CONDOR_DUEL_NONE) {
                unit->duelStep = CONDOR_DUEL_START;
            }
        } else if (g_CondorSubMode == CONDOR_MODE_BATTLE) {
            other = g_CondorUnits[index].opponent;
            other = CondorDuel(index, other);
            if (other == CONDOR_DUEL_SURVIVED) {
                unit->duelStep = CONDOR_DUEL_NONE;
                unit->damage = 120;
            }
        }
    } else {
        unit->flags = CONDOR_UNIT_USED;
        unit->opponent = CONDOR_NO_UNIT;
        unit->duelStep = CONDOR_DUEL_NONE;
        unit->damage = 0;
        unit->unused2F = 0;
        if (unit->type < CONDOR_ENEMY) {
            unit->dir = 0;
        } else {
            if (unit->pathPos & 0xFF) {
                unit->pathPos--;
            }
            CondorAdvancePath(unit);
        }
    }
}

// A frame of the movement. In some of them flash goes up to 0x1FF and down again, with 0x200 for the way down.
void CondorStepUnitAnim(CondorUnit* unit) {
    u16 light;
    u8* data;

    light = unit->flash & 0x1FF;
    if (unit->frameTimer != CONDOR_ANIM_OVER) {
        data = (u8*)CONDOR_DATA;
        if (unit->frameTimer == 0) {
            if (CondorReadAnimStep(unit, data) & CONDOR_STEP_FLASH) {
                if (!(unit->flash & 0x200)) {
                    light += 16;
                    unit->flash = light;
                    if (light >= 0x1FF) {
                        unit->flash = 0x3FF;
                    }
                } else {
                    light -= 16;
                    unit->flash = light | 0x200;
                    if (light > 0xFEFF) {
                        unit->flash = 0;
                    }
                }
            }
        } else {
            unit->frameTimer--;
        }
    }
    unit->aimDir = unit->dir;
}
