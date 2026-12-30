//! PSYQ=3.3
#include "combat.h"
#include "angle.h"
#include "anim_step.h"
#include "line.h"
#include "spawn.h"

// Things that are thrown or set: stones, shells, arrows, bombs and the marks of blows.

#define CONDOR_GRAVITY 20

static inline s32 CondorHasLanded(CondorUnit* unit) {
    s32 landed;

    landed = 0;
    if (unit->targetY >= unit->view.vy + CONDOR_MIDDLE_Y) {
        if (unit->targetX == unit->pos.vx) {
            unit->vel.vx = 0;
        }
        if (unit->targetY == unit->pos.vy) {
            unit->vel.vy = 0;
        }
        if ((unit->vel.vx | unit->vel.vy) == 0) {
            landed = 1;
        }
    } else {
        landed = 1;
    }
    return landed;
}

// The stones roll for some time, the shells fall in a curve and explode, and the arrows go
// three pixels in a frame until they hit somebody or have gone three times the range. It never sets its result.
s16 CondorMoveProjectile(CondorUnit* unit) {
    s16 hit;

    CondorApplyVelocity(unit);
    switch (unit->frame) {
    case CONDOR_FRAME_STONE:
    case CONDOR_FRAME_STONE + 1:
        unit->angle.vx += 0x80;
        CondorHitEnemies(unit);
        break;
    case CONDOR_FRAME_SHELL:
    case CONDOR_FRAME_FIRE_SHELL:
        unit->angle.vx += 0x200;
        unit->view.vy = ((s16)unit->fallSpeed >> 8) + unit->view.vy;
        unit->fallSpeed += CONDOR_GRAVITY;
        break;
    case CONDOR_FRAME_ARROW:
    case CONDOR_FRAME_ARROW + 1:
        CondorApplyVelocity(unit);
        CondorApplyVelocity(unit);
        unit->angle.vx = 0x200;
        if (unit->hp >= 4) {
            if (unit->unitClass == CONDOR_SHOOTER) {
                hit = CondorHitEnemies(unit);
            } else {
                hit = CondorHitAllies(unit);
            }
            if (hit) {
                unit->hp = 2;
            }
        }
        unit->hp--;
        if (unit->hp == 0) {
            unit->flags = 0;
        }
        break;
    }
    switch (unit->frame) {
    case CONDOR_FRAME_STONE:
    case CONDOR_FRAME_STONE + 1:
        unit->hp--;
        if (unit->hp == 0) {
            unit->flags = 0;
            unit->deadTimer = 0;
            CONDOR_STOP_CHANNEL(CONDOR_SOUND_CHANNEL2);
        }
        break;
    case CONDOR_FRAME_SHELL:
    case CONDOR_FRAME_FIRE_SHELL:
        hit = CondorHasLanded(unit);
        if (hit) {
            unit->flags = 0;
            unit->deadTimer = 0;
            CondorAddExplosion(unit);
        }
        break;
    }
    return 0;
}

// Moves what is in the air, takes the marks of blows away and lets the bombs go off under an enemy. It never sets its
// result.
s16 CondorUpdateProjectiles(void) {
    CondorUnit* unit;
    CondorUnit* thrower;
    CondorUnit* owner;
    s16 i;

    if (g_CondorUiState >= CONDOR_UI_COMMANDS || g_CondorPauseFlag != 0 || g_CondorSubMode == CONDOR_MODE_RING) {
        return 0;
    }
    unit = &g_CondorUnits[CONDOR_FIGHTERS];
    for (i = CONDOR_FIGHTERS; i < CONDOR_UNITS; unit++, i++) {
        if (unit->flags == 0) {
            continue;
        }
        unit->stepTimer--;
        if (unit->stepTimer == 0) {
            unit->stepTimer = unit->stepReload;
            if (unit->type == CONDOR_MISSILE) {
                CondorMoveProjectile(unit);
            } else {
                if (unit->anim == CONDOR_ANIM_BLOW) {
                    thrower = &g_CondorUnits[unit->unitClass];
                    if (thrower->deadTimer != 0) {
                        unit->flags = 0;
                    }
                    if (thrower->anim != CONDOR_ANIM_ATTACK) {
                        unit->flags = 0;
                    }
                }
                if (unit->type == CONDOR_BOMB && CondorFindOverlaps(unit, CONDOR_ALLIES, CONDOR_FIGHTERS) != -1) {
                    unit->flags = 0;
                    unit->deadTimer = 0;
                    CondorAddExplosion(unit);
                    owner = &g_CondorUnits[unit->opponent];
                    if (owner->flags != 0 && owner->type == CONDOR_WORKER) {
                        owner->pathPos &= 0xFF & ~CONDOR_BOMB_IS_SET;
                    }
                }
                CondorStepUnitAnim(unit);
                if (unit->frameTimer == CONDOR_ANIM_OVER) {
                    unit->flags = 0;
                    unit->deadTimer = 0;
                }
            }
        }
    }
    return 0;
}

// Sets the step to a vector with this angle and length.
void CondorAngleToVectorScaled(s32 angle, s16 length) { CondorTurnStep(angle, length); }

static inline void CondorPlayAt(s32 command, s32 sound, u16 x) {
    g_AkaoCmd.opcode = command;
    g_AkaoCmd.params[0] = CONDOR_PAN(x);
    g_AkaoCmd.params[1] = sound;
    AkaoExec();
}

// Puts what a unit of a kind has just thrown in its place and plays its sound.
void CondorStartProjectile(CondorUnit* owner, CondorUnit* unit) {
    u16 x;

    switch (owner->type) {
    case CONDOR_SHOOTER:
    case CONDOR_BARBARIAN:
        unit->frame = CONDOR_FRAME_ARROW;
        unit->height = 2;
        unit->width = 2;
        unit->pos.vy -= 16;
        unit->view.vy -= 16;
        x = unit->pos.vx;
        CONDOR_STOP_CHANNEL(CONDOR_SOUND_CHANNEL3);
        g_CondorSoundCmd = CONDOR_SOUND_CHANNEL3;
        g_AkaoCmd.params[1] = CONDOR_SOUND_ARROW;
        g_AkaoCmd.params[0] = CONDOR_PAN(x);
        AkaoExec();
        break;
    case CONDOR_STONER:
        unit->frame = CONDOR_FRAME_STONE;
        CondorPlayAt(CONDOR_SOUND_CHANNEL2, CONDOR_SOUND_STONE, unit->pos.vx);
        break;
    case CONDOR_TRISTONER:
        unit->frame = CONDOR_FRAME_STONE;
        CondorSpawnProjectile(unit, 0);
        CondorSpawnProjectile(unit, 1);
        CondorPlayAt(CONDOR_SOUND_CHANNEL2, CONDOR_SOUND_THREE_STONES, unit->pos.vx);
        break;
    case CONDOR_CATAPULT:
        unit->frame = CONDOR_FRAME_SHELL;
        unit->pos.vy -= 40;
        unit->view.vy -= 40;
        CondorPlayAt(CONDOR_SOUND_CHANNEL2, CONDOR_SOUND_CATAPULT, unit->pos.vx);
        break;
    case CONDOR_FIRE_CATAPULT:
        unit->frame = CONDOR_FRAME_FIRE_SHELL;
        unit->pos.vy -= 40;
        unit->view.vy -= 40;
        CondorPlayAt(CONDOR_SOUND_CHANNEL2, CONDOR_SOUND_CATAPULT, unit->pos.vx);
        break;
    case CONDOR_MISSILE:
        if (unit->frame == 0) {
            unit->pos.vx -= 16;
            unit->view.vx -= 16;
        } else {
            unit->pos.vx += 16;
            unit->view.vx += 16;
        }
        unit->frame = CONDOR_FRAME_STONE;
        break;
    }
}

// Throws or sets something of a kind; 0 and 1 are the two stones that a tristoner throws beside the
// first one. The result is the number of its unit, -1 when there is no place for one.
s16 CondorSpawnProjectile(CondorUnit* owner, s16 type) {
    u16 slot;
    CondorPoint point;
    CondorUnit* unit;
    s16 dist;
    s16 fall;
    s16 i; // first the kind of what is thrown

    slot = CondorFindFreeUnit(CONDOR_FIGHTERS, CONDOR_ARROW);
    if (slot != CONDOR_NO_SLOT) {
        if (type < 2) {
            i = CONDOR_MISSILE;
        } else {
            i = type;
        }
        g_CondorSpawnBuf->type = i;
        CondorClearSpawn(&point);
        unit = &g_CondorUnits[slot];
        CondorInitUnit(unit, g_CondorSpawnBuf, slot, &point);
        CondorCopyPlace(unit, owner);
        unit->dir = owner->dir;
        unit->pos.vz -= 20;
        unit->view.vz -= 20;
        unit->attack = owner->attack;
        unit->stepTimer = 1;
        unit->stepReload = 1;
        unit->unitClass = owner->type;
        if (type <= CONDOR_MISSILE) {
            if (type < 2) {
                unit->frame = type;
                unit->hp = owner->hp;
                unit->unitClass = owner->unitClass;
            } else {
                unit->hp = owner->range;
            }
            CondorStartProjectile(owner, unit);
            CondorReadAnimStep(unit, (u8*)CONDOR_DATA);
        }
        unit->maxHp = unit->hp;
        switch (unit->frame) {
        case CONDOR_FRAME_SHELL:
        case CONDOR_FRAME_FIRE_SHELL:
            CondorTurnStep(unit->dir, owner->range);
            break;
        default:
            CondorTurnStep(unit->dir, 100);
            break;
        }
        unit->targetX = unit->pos.vx + g_CondorLineStepX;
        unit->targetY = unit->pos.vy + g_CondorLineStepY;
        CondorStartLine(unit->pos.vx, unit->pos.vy, unit->targetX, unit->targetY);
        unit->vel.vx = g_CondorLineStepX;
        unit->vel.vy = g_CondorLineStepY;
        switch (unit->frame) {
        case CONDOR_FRAME_SHELL:
        case CONDOR_FRAME_FIRE_SHELL:
            if (unit->vel.vx == 0x100) {
                dist = unit->pos.vx - unit->targetX;
            } else {
                dist = unit->pos.vy - unit->targetY;
            }
            if (dist < 0) {
                dist = -dist;
            }
            fall = 0;
            for (i = 0; i < dist / 2; i++) {
                fall += CONDOR_GRAVITY;
            }
            unit->fallSpeed = dist * 2 - fall;
            break;
        }
        return slot;
    }
    return -1;
}
