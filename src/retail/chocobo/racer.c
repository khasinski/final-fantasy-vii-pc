//! PSYQ=4.0 CC1=2.7.2 UNROLL=true FORCE_ADDR=true
//! JP: PSYQ=3.3 CC1=2.7.2 UNROLL=true FORCE_ADDR=true

#include <game.h>
#include <libgte.h>
#include <inline_c.h>
#include "chocobo_retail.h"

#define MIDDLE_LANE 127 // Of the camera anchor

// Changes the abilities of a racer. In the Japanese versions the effect comes with the name of a rival; the
// other ones always pass 0, which does nothing.
void ChocoboApplyNameEffect(s32 id, s32 effect) {
    Chocobo* c = &g_ChocoboRacers[id];

    switch (effect) {
    case NAME_EFFECT_LATE_SPURT:
        c->spurtSegment = g_ChocoboTrack->spurtSegment + 20;
        break;
    case NAME_EFFECT_STAMINA:
        c->maxStamina += c->maxStamina * 4 / 3;
        c->stamina = c->maxStamina;
        break;
    case NAME_EFFECT_EARLY_SPURT:
        c->spurtSegment = g_ChocoboTrack->spurtSegment - 20;
        break;
    case NAME_EFFECT_WILD:
        c->personality = PERSONALITY_WILD;
        break;
    case NAME_EFFECT_NO_SPURT:
        c->canSpurt = 0;
        break;
    case NAME_EFFECT_CLEVER:
        c->intelligence = 100;
        c->racingLine = 0;
        c->raceStyle = RACE_STYLE_SPURT;
        break;
    case NAME_EFFECT_UNUSED:
        c->unusedEffect = -1;
        break;
    case NAME_EFFECT_TIRED:
        c->maxStamina /= 2;
        c->stamina = c->maxStamina;
        break;
    case NAME_EFFECT_WATER:
        c->slowSurfaces &= SURFACE_ROUGH; // Not slowed by water any more.
        break;
    case NAME_EFFECT_ROUGH:
        c->slowSurfaces &= SURFACE_WATER; // Not slowed by rough ground any more.
        break;
    case NAME_EFFECT_FAST_START:
        c->fastStart = -1;
        if (rand() & 1) {
            c->maxStamina /= 2;
        }
        break;
    case NAME_EFFECT_STEADY:
        c->steadySpeed = -1;
        break;
    case NAME_EFFECT_WORST_LINE:
        c->racingLine = 3;
        break;
    }
}

// The field variables of the player's bird from CHOCOBO_VAR_TOP_SPEED on.
#define STAT(name) (&stats[CHOCOBO_VAR_##name - CHOCOBO_VAR_TOP_SPEED])
#define CLASS_SPEED g_ChocoboClassSpeeds[Savemap.memory_bank_3[CHOCOBO_VAR_CLASS]]

#if defined(RETAIL_JP) || defined(RETAIL_JP_INT)
// A Japanese name is put together from two entries of the same kind.
#define TWO_PART_NAMES
#define TEIOH_LENGTH 8
#else
#define TEIOH_LENGTH 7
// The number of names that the racers draw from. No entry is drawn twice in a race.
#if defined(RETAIL_PAL_FR)
#define NUM_NAMES 40 // One more than the table has.
#elif defined(RETAIL_PAL_DE) || defined(RETAIL_PAL_ES) || defined(RETAIL_PAL_ES_REV1)
#define NUM_NAMES 41
#else
#define NUM_NAMES 43
#endif
#endif

#define START_SEGMENT 10

// The direction from the place of a racer to its next way point.
static inline void FindDirection(Chocobo* c, VECTOR* dir) {
    dir->vx = c->next.vx - c->pos.vx;
    dir->vy = c->next.vy - c->pos.vy;
    dir->vz = c->next.vz - c->pos.vz;
    VectorNormal(dir, dir);
}

void ChocoboSetupRacers(void) {
    VECTOR dir;
#ifndef TWO_PART_NAMES
    s32 ids[44]; // Room for 43 or 44 in every version, also where the list is shorter. The first NUM_NAMES are used.
#endif
    SVECTOR pos;
    SVECTOR next;
    // The frame has 8 bytes behind next that no instruction uses. GCC may have reserved them for a sign extension that
    // it removed later: a 16-bit stamina or drawn racer number brings them back, but also adds instructions.
    SVECTOR unused;
    Chocobo* c;
    FieldModel* model;
    u8* stats;
    s16 i;
    s32 lane;
    s32 otherLane;
    s32 j;
#ifndef TWO_PART_NAMES
    s32 k;
#endif

    for (i = 0; i < NUM_CHOCOBO; i++) {
        c = &g_ChocoboRacers[i];
        c->laneWeight = i * 224 / NUM_CHOCOBO + 16;
    }
    for (i = 0; i < 40; i++) {
        s32 a = rand() % NUM_CHOCOBO;
        s32 b = rand() % NUM_CHOCOBO;
        Chocobo* first = &g_ChocoboRacers[a];
        Chocobo* second = &g_ChocoboRacers[b];
        s32 weight = first->laneWeight;

        first->laneWeight = second->laneWeight;
        second->laneWeight = weight;
    }
    stats = &Savemap.memory_bank_3[CHOCOBO_VAR_TOP_SPEED];
    for (i = 0; i < NUM_CHOCOBO; i++) {
        c = &g_ChocoboRacers[i];
        if (g_ChocoboPlayerRacing && i == 0) {
            s32 stamina;

            c->topSpeed = STAT(TOP_SPEED)[0] + (STAT(TOP_SPEED)[1] << 8);
            c->runSpeed = STAT(RUN_SPEED)[0] + (STAT(RUN_SPEED)[1] << 8);
            c->acceleration = *STAT(ACCELERATION);
            c->cooperation = *STAT(COOPERATION);
            c->raceStyle = rand() % NUM_RACE_STYLES;
            stamina = STAT(STAMINA)[0] + (STAT(STAMINA)[1] << 8);
            c->autoControl = 1;
            c->stamina = c->maxStamina = stamina;
            c->personality = *STAT(PERSONALITY);
            c->unusedSkill = c->intelligence / 10;
            switch (*STAT(COLOR)) {
            case CHOCOBO_GREEN:
                c->slowSurfaces = SURFACE_WATER;
                break;
            case CHOCOBO_BLUE:
                c->slowSurfaces = SURFACE_ROUGH;
                break;
            case CHOCOBO_BLACK:
            case CHOCOBO_GOLD:
                c->slowSurfaces = 0;
                break;
            default:
                c->slowSurfaces = SURFACE_WATER | SURFACE_ROUGH;
                break;
            }
            c->intelligence = Savemap.memory_bank_3[CHOCOBO_VAR_INTELLIGENCE];
        } else {
            s32 stamina;

            c->topSpeed = CLASS_SPEED.dash + rand() % CLASS_SPEED.dashRange;
            c->runSpeed = CLASS_SPEED.run + rand() % CLASS_SPEED.runRange;
            c->acceleration = 50;
            c->cooperation = 100;
            c->raceStyle = rand() % NUM_RACE_STYLES;
            stamina = CLASS_SPEED.dash + rand() % 300;
            c->autoControl = 1;
            c->stamina = c->maxStamina = stamina;
            c->personality = (rand() & 7) ? PERSONALITY_NORMAL : PERSONALITY_WILD;
            c->slowSurfaces = SURFACE_WATER | SURFACE_ROUGH;
            c->unusedSkill = c->intelligence / 10;
            c->intelligence = (rand() & 1) * 50 + 50;
        }
        if (c->intelligence < 40) {
            c->racingLine = 3;
            c->laneStep = (40 - c->intelligence) / 10;
        } else if (c->intelligence < 60) {
            c->racingLine = 2;
            c->laneStep = (60 - c->intelligence) / 5;
        } else if (c->intelligence < 80) {
            c->racingLine = 1;
            c->laneStep = (80 - c->intelligence) / 5;
        } else {
            c->racingLine = 0;
            c->laneStep = (110 - c->intelligence) / 5;
        }
        c->unusedSkill = c->intelligence / 8;
        c->spurtSegment = g_ChocoboTrack->spurtSegment;
        c->rank = i;
        c->speed = c->runSpeed / 2;
        c->stuckTime = 0;
        c->fastStart = 0;
        c->unusedFlag = 0;
        c->unusedEffect = 0;
        c->steadySpeed = 0;
        lane = c->laneWeight;
        c->spurtLane = lane;
        c->targetSpeed = c->runSpeed;
        c->segment = START_SEGMENT;
        c->nextSegment = START_SEGMENT + 1;
        c->canSpurt = -1;
        otherLane = LANE_SCALE - lane;
        SET_LANE_POINT(c->pos, c->segment, otherLane);
        c->startPos.vx = c->pos.vx;
        c->startPos.vy = c->pos.vy;
        c->startPos.vz = c->pos.vz;
        SET_LANE_POINT(c->next, c->nextSegment, otherLane);
        c->heading.vx = 0;
        c->heading.vy = 0;
        c->heading.vz = 0;
        c->targetHeading.vx = 0;
        c->targetHeading.vy = 0;
        c->targetHeading.vz = 0;
        c->heading.vy =
            ChocoboCalcAngleToPoint(&g_ChocoboSegments[START_SEGMENT].p0, &g_ChocoboSegments[START_SEGMENT + 1].p0);
        c->finishPlace = 0;
        c->animationTime = 0;
        c->finished = 0;
        c->animation = CHOCOBO_ANIM_RUN;
        c->animationStep = c->speed / g_ChocoboAnimationDivisor;
        FindDirection(c, &dir);
        c->heading.vy = c->targetHeading.vy = ChocoboCalcAngle(dir.vx, dir.vz);
    }

    if (Savemap.memory_bank_3[CHOCOBO_VAR_SPECIAL_RIVAL]) {
        // Teioh starts as a slightly better copy of the player's bird.
        pos = g_ChocoboRacers[1].pos;
        next = g_ChocoboRacers[1].next;
        g_ChocoboRacers[1] = g_ChocoboRacers[0];
        g_ChocoboRacers[1].pos = pos;
        g_ChocoboRacers[1].startPos = pos;
        g_ChocoboRacers[1].next = next;
        g_ChocoboRacers[1].maxStamina += g_ChocoboRacers[1].maxStamina / 4;
        g_ChocoboRacers[1].stamina += g_ChocoboRacers[1].stamina / 4;
        g_ChocoboRacers[1].acceleration = 100;
        g_ChocoboRacers[1].intelligence = 100;
        g_ChocoboRacers[1].runSpeed += g_ChocoboRacers[1].runSpeed / 10;
        g_ChocoboRacers[1].topSpeed += g_ChocoboRacers[1].topSpeed / 10;
        g_ChocoboRacers[1].riderModel = 2; // Replaced by Joe below.
        g_ChocoboRacers[1].raceStyle = RACE_STYLE_SPURT;
        g_ChocoboRacers[1].slowSurfaces = 0;
        g_ChocoboRacers[1].riderModel = MODEL_JOE;
        g_ChocoboRacers[1].mountModel = 1;
    }

#ifndef TWO_PART_NAMES
    for (k = 0; k < NUM_NAMES; k++) {
        ids[k] = k;
    }
    for (k = 0; k < 200; k++) {
        s32 a = rand() % NUM_NAMES;
        s32 b = rand() % NUM_NAMES;
        s32 id = ids[a];

        ids[a] = ids[b];
        ids[b] = id;
    }
#endif
    for (i = 0; i < NUM_CHOCOBO; i++) {
        if (Savemap.memory_bank_3[CHOCOBO_VAR_SPECIAL_RIVAL] && i == 1) {
            for (j = 0; j < TEIOH_LENGTH; j++) {
                g_ChocoboRacers[i].name[j] = g_ChocoboTeiohName[j];
            }
        } else {
#ifdef TWO_PART_NAMES
            // A name is the first part of one entry and the second part of another entry of the same kind. start and
            // end are byte offsets: the registers hold them already multiplied by the size of an entry.
            u8* names;
            u8* name;
            s32 headLen;
            s32 tailLen;
            s32 start;
            s32 end;

            switch (rand() % 3) {
            case 0:
                headLen = 3;
                tailLen = 3;
                names = g_ChocoboRacerData.names[0].name;
                break;
            case 1:
                headLen = 2;
                tailLen = 4;
                names = g_ChocoboRacerData.names[11].name;
                break;
            case 2:
                headLen = 4;
                tailLen = 2;
                names = g_ChocoboRacerData.names[22].name;
                break;
            }
            start = rand() % 11 * sizeof(ChocoboName);
            name = names + start;
            for (j = 0; j < headLen; j++) {
                g_ChocoboRacers[i].name[j] = *name++;
            }
            end = rand() % 11 * sizeof(ChocoboName);
            name = names + end + headLen;
            for (j = 0; j < tailLen; j++) {
                g_ChocoboRacers[i].name[j + headLen] = *name++;
            }
            g_ChocoboRacers[i].name[j + headLen] = TEXT_END;
            if (g_ChocoboPlayerRacing && i != 0) {
                // The two effects of an entry follow its letters.
                s32 headEffect = names[start + CHOCOBO_NAME_LEN];
                s32 tailEffect = names[end + CHOCOBO_NAME_LEN + 1];

                ChocoboApplyNameEffect(i, headEffect);
                ChocoboApplyNameEffect(i, tailEffect);
            }
#else
            u8* name = g_ChocoboRacerData.names[ids[i]];

            for (j = 0; j < CHOCOBO_NAME_LEN; j++) {
                g_ChocoboRacers[i].name[j] = *name++;
            }
            g_ChocoboRacers[i].name[CHOCOBO_NAME_LEN] = TEXT_END;
            if (g_ChocoboPlayerRacing && i != 0) {
                ChocoboApplyNameEffect(i, NAME_EFFECT_NONE);
                ChocoboApplyNameEffect(i, NAME_EFFECT_NONE);
            }
#endif
        }
    }
    if (g_ChocoboPlayerRacing) {
        g_ChocoboRacers[0].name[CHOCOBO_NAME_LEN] = TEXT_END;
        // Six letters. One memcpy for all of them loads the last two with a sign, and loops or structures of bytes and
        // halfwords give other code. <libc.h> would make calls of these, so the file leaves memcpy to the compiler.
        memcpy(&g_ChocoboRacers[0].name[0], &Savemap.memory_bank_3[CHOCOBO_VAR_NAME], 4);
        memcpy(&g_ChocoboRacers[0].name[4], &Savemap.memory_bank_3[CHOCOBO_VAR_NAME + 4], 2);
    }

    // The colour of the rider shows the race style.
    for (i = 0; i < NUM_CHOCOBO; i++) {
        c = &g_ChocoboRacers[i];
        model = &MODEL_LIST(g_ChocoboModelData)[c->riderModel];
        if (Savemap.memory_bank_3[CHOCOBO_VAR_SPECIAL_RIVAL] && i == 1) {
            continue;
        }
        if (g_ChocoboPlayerRacing && i == 0) {
            continue;
        }
        switch (c->raceStyle) {
        case RACE_STYLE_FOLLOW:
            SET_MODEL_LIGHT(0, 0, 0);
            break;
        case RACE_STYLE_LAST:
            SET_MODEL_LIGHT(64, 64, 0);
            break;
        case RACE_STYLE_LEAD:
            SET_MODEL_LIGHT(64, 16, 0);
            break;
        case RACE_STYLE_SPURT:
            SET_MODEL_LIGHT(0, 16, 64);
            break;
        }
        g_KawaiBufferIndex[0] = 0;
        KawaiAddColorToModel(model, g_ChocoboLightParams);
        g_KawaiBufferIndex[0] = 1;
        KawaiAddColorToModel(model, g_ChocoboLightParams);
    }
}

// Ranks the racers by their segment, then moves them and the camera anchor.
void ChocoboUpdateRacers(void) {
    s32 keys[NUM_CHOCOBO];
    s32 ids[NUM_CHOCOBO];
    s32 i;
    s32 j;
    s32 tmp;
    Chocobo* c;

    for (i = 0; i < NUM_CHOCOBO; i++) {
        c = &g_ChocoboRacers[i];
        keys[i] = c->segment;
        ids[i] = i;
    }
    for (i = 0; i < NUM_CHOCOBO; i++) {
        for (j = i; j < NUM_CHOCOBO; j++) {
            if (keys[i] < keys[j]) {
                tmp = keys[i];
                keys[i] = keys[j];
                keys[j] = tmp;
                tmp = ids[i];
                ids[i] = ids[j];
                ids[j] = tmp;
            }
        }
    }
    for (i = 0; i < NUM_CHOCOBO; i++) {
        g_ChocoboRacers[ids[i]].rank = i;
    }
    g_ChocoboLastRacerId = ids[NUM_CHOCOBO - 1];
    for (i = 0; i < NUM_CHOCOBO; i++) {
        ChocoboUpdateRacer(i);
    }
    if (g_ChocoboPlayerRacing) {
        ChocoboUpdateCameraAnchor(1);
    } else {
        ChocoboUpdateCameraAnchor(0);
    }
}

#define MODEL(id) MODEL_LIST(g_ChocoboModelData)[id]

// Moves one racer, lets it push the racers next to it, and places its two models.
void ChocoboUpdateRacer(s16 id) {
    DVECTOR screen;
    VECTOR dir;
    s32 flag;
    s32 depth;
    Chocobo* c;
    Chocobo* other;
    FieldModel* model;
    FieldModelAnimation* animations;
    s32 i, dz, push, pushOther, angle;
    s32 dist; // First the difference in x: the original keeps both in the same register.

    c = &g_ChocoboRacers[id];
    if (!g_ChocoboRaceStarted) {
        c->animation = CHOCOBO_ANIM_STAND;
        c->animationStep = 256;
        c->speed = 10;
    } else if (c->speed) {
        ChocoboMoveRacer(id);
        c->animationStep = c->speed / g_ChocoboAnimationDivisor;
    } else {
        g_ChocoboFinishTime++;
        if (Savemap.memory_bank_3[CHOCOBO_VAR_SPECIAL_RIVAL] && c->mountModel == 1) {
            switch (c->finishPlace) {
            case 1:
                c->animation = CHOCOBO_ANIM_WIN;
                break;
            case 2:
                c->animation = CHOCOBO_ANIM_STAND;
                break;
            default:
                c->animation = CHOCOBO_ANIM_LOSE;
                break;
            }
        } else {
            switch (c->finishPlace) {
            case 1:
                c->animation = CHOCOBO_ANIM_WIN;
                break;
            case NUM_CHOCOBO:
                c->animation = CHOCOBO_ANIM_LOSE;
                break;
            default:
                c->animation = CHOCOBO_ANIM_STAND;
                break;
            }
        }
        c->animationStep = 256;
    }

    c->animationTime += c->animationStep;
    c->riderTime += c->animationStep;
    model = &MODEL_LIST(g_ChocoboModelData)[c->mountModel];
    animations = GET_ANIMATIONS(model);
    if (c->animationTime >> 8 >= animations[c->animation].frameCount) {
        if (c->lastAnimation != c->animation) {
            c->lastAnimation = c->animation;
            c->animationTime = 0;
        } else {
            c->animationTime &= 0xFF;
        }
    }

    for (i = 0; i < NUM_CHOCOBO; i++) {
        if (i == id) {
            continue;
        }
        other = &g_ChocoboRacers[i];
        dist = c->pos.vx - other->pos.vx;
        dz = c->pos.vz - other->pos.vz;
        dist = SquareRoot0(dist * dist + dz * dz);
        if (dist < 150) {
            if (other->finished) {
                other->speed = c->speed;
                c->speed = 10;
            }
            if (!other->speed || !c->speed) {
                continue;
            }
            dir.vx = c->pos.vx - other->pos.vx;
            dir.vy = 0;
            dir.vz = c->pos.vz - other->pos.vz;
            // Divisors of the push: the faster a racer is, the farther it pushes the other one.
            push = 0x80000 / other->speed;
            VectorNormal(&dir, &dir);
            pushOther = 0x80000 / c->speed;
            angle = ChocoboCalcAngle(dir.vx, dir.vz);
            if (c->mountModel == 0 && c->cryDelay < 0) {
                c->cryDelay = 30;
                g_AkaoCmd.params[0] = AKAO_VOL_MAX - (g_ChocoboRacerDepth[id] >> 5);
                g_AkaoCmd.opcode = AKAO_SET_VOL_BALANCE_SLOT3;
                AkaoExec();
                g_AkaoCmd.opcode = AKAO_PLAY_SLOT3;
                g_AkaoCmd.params[0] = c->laneWeight / 2;               // Mirrored: the left side gives AKAO_PAN_RIGHT.
                g_AkaoCmd.params[1] = (rand() & 1) + SFX_CHOCOBO_KWEH; // One of two cries
                AkaoExec();
            }
            if (push) {
                c->pos.vx += rsin(angle) / push;
                c->pos.vz += -rcos(angle) / push;
                c->speed -= c->speed / 8;
                if (c->speed < 100) {
                    c->speed = 100;
                }
            }
            if (pushOther) {
                other->pos.vx -= rsin(angle) / pushOther;
                other->pos.vz -= -rcos(angle) / pushOther;
            }
        }
        if (c->personality == PERSONALITY_WILD && dist < 170) {
            rand(); // The result is not used.
        }
    }

    gte_ldv0(&c->pos);
    gte_rtps();
    g_ChocoboRacerVisible[id] = 0;
    gte_stflg(&flag);
    if (flag < 0) {
        return;
    }
    gte_stsxy(&screen);
    gte_stszotz(&depth);
    if (depth < 2200 && screen.vx > -20 && screen.vx < 350 && screen.vy > 0 && screen.vy < 300) {
        MODEL(c->riderModel).rotationY = MODEL(c->mountModel).rotationY = -(c->heading.vy >> 4);
        MODEL(c->riderModel).translationX = MODEL(c->mountModel).translationX = c->pos.vx;
        MODEL(c->riderModel).translationY = MODEL(c->mountModel).translationY = c->pos.vy;
        MODEL(c->riderModel).translationZ = MODEL(c->mountModel).translationZ = c->pos.vz;
        g_ChocoboRacerVisible[id] = -1;
        g_ChocoboRacerDepth[id] = depth;
    }
}

#undef MODEL

// The instructions copy the value first, as an inline function does with its parameter; a macro gives longer code.
static inline s32 Abs(s32 x) {
    if (x < 0) {
        return -x;
    }
    return x;
}

// All three speed checks use the same cap, including AI follow mode.
#define MAX_TARGET_SPEED(racer) ((racer)->runSpeed * 5 / 4)
#define SPURT_LANE_WEIGHT(racer) (((racer)->laneWeight * 7 + (racer)->spurtLane) / 8)
#define MIN_LANE_WEIGHT 48
#define MAX_LANE_WEIGHT 216
#define TIRED_STAMINA 6
#define DASH_STAMINA_DIVISOR 300
#define SPURT_DURATION 50

// Drives one racer along the course: next segment, lane, speed, place at the finish and new position.
void ChocoboMoveRacer(s16 id) {
    VECTOR edge;
    VECTOR rel;
    VECTOR normal;
    VECTOR dir;
    VECTOR ahead;
    Chocobo* c;
    ChocoboTrackSegment* seg;
    s32 i;
    // j, k and value each serve several purposes. The original keeps every value in the saved register that only the
    // one use across a call of rand needs; a variable for each purpose gets other registers.
    s32 j;
    s32 k;
    s32 value;
    s32 laneChange;
    s32 place;
    s32 otherLane;
    s32 speed;

    c = &g_ChocoboRacers[id];
    if (c->finished) {
        c->speed -= (c->finishPlace + 1) * 80 + c->speed / 64;
        if (c->speed < 100) {
            c->speed = 0;
        } else {
            c->animation = CHOCOBO_ANIM_RUN;
            c->dashTime = 0;
            if (c->personality == PERSONALITY_WILD) {
                c->animationTime = 0;
                c->animation = CHOCOBO_ANIM_DASH;
                c->speed -= 50;
            }
        }
    }
    speed = c->speed;

    // Did the racer cross the front edge of its segment?
    seg = &g_ChocoboSegments[c->nextSegment];
    TEST_SEGMENT_EDGE(edge, rel, seg, c);
    if (edge.vy >= 0) {
        s16 next;

        c->stuckTime = 0;
        k = c->segment + 20;
        for (i = c->segment - 5; i < k; i++) {
            j = (i + g_ChocoboSegCount) % g_ChocoboSegCount;
            seg = &g_ChocoboSegments[j];
            TEST_SEGMENT_EDGE(edge, rel, seg, c);
            if (edge.vy < 0) {
                break;
            }
        }
        next = j + g_ChocoboSegCount;
        next %= g_ChocoboSegCount;
        c->segment = c->nextSegment;
        c->nextSegment = next;

        if (id != 0 || !g_ChocoboPlayerRacing || c->autoControl) {
            // About one of seven times.
            if (rand() < 5000) {
                switch (c->raceStyle) {
                case RACE_STYLE_SPURT:
                    if (c->spurtSegment < c->segment) {
                        c->laneWeight = SPURT_LANE_WEIGHT(c);
                    }
                    // fall through
                case RACE_STYLE_FOLLOW:
                    for (i = 0; i < NUM_CHOCOBO; i++) {
                        if (g_ChocoboRacers[i].rank == 0) {
                            break;
                        }
                    }
                    if (i != id) {
                        // Never true: these are the ranks 0 to 5, a distance in segments was meant.
                        if (g_ChocoboRacers[i].rank - c->rank > 30) {
                            c->speedChange = 10;
                        } else if (c->targetSpeed > MAX_TARGET_SPEED(c)) {
                            c->speedChange = -5;
                        } else if (c->targetSpeed < c->runSpeed) {
                            c->speedChange = 3;
                        } else {
                            c->speedChange = 0;
                        }
                    }
                    break;
                case RACE_STYLE_LAST:
                    if (g_ChocoboLastRacerId == id) {
                        if (!c->dashTime) {
                            c->dashTime = rand() & 40; // bit mask gives 0, 8, 32 or 40
                        }
                    } else if (c->targetSpeed > MAX_TARGET_SPEED(c)) {
                        c->speedChange = -5;
                    } else if (c->targetSpeed < c->runSpeed * 9 / 10) {
                        c->speedChange = 3;
                    } else {
                        c->speedChange = 0;
                    }
                    break;
                case RACE_STYLE_LEAD:
                    if (c->stamina > c->maxStamina / 3) {
                        c->speedChange = 20;
                        if (c->spurtSegment > c->segment && c->canSpurt) {
                            c->dashTime = 10;
                        }
                    } else if (c->targetSpeed > c->runSpeed * 10 / 9) {
                        c->speedChange = -10;
                    } else {
                        c->speedChange = 2;
                    }
                    break;
                }
                if (c->spurtSegment < c->segment && c->raceStyle != RACE_STYLE_LEAD) {
                    if (c->canSpurt) {
                        c->dashTime = SPURT_DURATION;
                    }
                    if (c->dashTime) {
                        g_ChocoboFinalSpurt = -1;
                    }
                    c->laneWeight = SPURT_LANE_WEIGHT(c);
                }
            }
            c->smoothLane = (c->smoothLane + c->laneWeight) / 2;
        } else {
            if (c->spurtSegment < c->segment && c->dashTime) {
                g_ChocoboFinalSpurt = -1;
            }
            if (c->stamina > 0 && !c->finished) {
                if (g_ChocoboButtons & PAD_SQUARE) {
                    c->speedChange = 2;
                }
                if (g_ChocoboButtons & PAD_CROSS) {
                    c->speedChange = -2;
                }
                if ((g_ChocoboButtons & PAD_CIRCLE) && c->stamina > 0) {
                    c->dashTime = 2;
                }
            }
        }

        // Consume the cooperation roll even during a dash. Speed orders
        // decay only when the racer follows them.
        if ((rand() & 0x3F) < c->cooperation && !c->dashTime) {
            c->targetSpeed += c->targetSpeed * c->speedChange / 100;
            value = MAX_TARGET_SPEED(c);
            if (value < c->targetSpeed) {
                c->targetSpeed = value;
            }
            if (c->stamina < 0) {
                c->targetSpeed = c->runSpeed;
            }
            if (c->targetSpeed > c->runSpeed) {
                c->stamina -= (c->targetSpeed - c->runSpeed) / 128;
            }
            if (c->speedChange > 0) {
                c->speedChange--;
            } else if (c->speedChange < 0) {
                c->speedChange++;
            }
        }
        if (c->dashTime) {
            // Charge the last tick as well. If it exhausts the racer,
            // the animation changes before this segment's pace is set.
            if (--c->dashTime < 0) {
                c->dashTime = 0;
            }
            c->stamina -= c->maxStamina / DASH_STAMINA_DIVISOR;
            if (c->stamina <= 0) {
                c->dashTime = 0;
                c->stamina = 0;
            }
            if (!c->dashTime) {
                c->animation = CHOCOBO_ANIM_RUN;
            } else {
                c->animation = CHOCOBO_ANIM_DASH;
            }
            if (c->fastStart && g_ChocoboRaceTime < 150) {
                c->paceSpeed = 5500;
            } else {
                c->paceSpeed = c->topSpeed;
            }
        } else if (c->steadySpeed) {
            c->paceSpeed = c->runSpeed;
        } else {
            c->paceSpeed += (c->targetSpeed - c->paceSpeed) * c->acceleration / 100;
        }
        if (c->rank > 1 && c->personality == PERSONALITY_LAZY) {
            c->paceSpeed = c->paceSpeed * 9 / 10;
        }

        if (!c->autoControl && g_ChocoboPlayerRacing) {
            if ((rand() & 0x3F) < c->cooperation) {
                if (g_ChocoboButtons & PAD_LEFT) {
                    c->laneWeight += c->laneStep + c->cooperation / 32;
                }
                if (g_ChocoboButtons & PAD_RIGHT) {
                    c->laneWeight -= c->laneStep + c->cooperation / 32;
                }
            }
            if ((u16)g_ChocoboButtons && c->cooperation < (rand() & 0x1F)) {
                value = 25 - c->cooperation / 2;
                c->laneWeight += ((rand() & 3) - 1) * value;
                if (c->stamina > 0 && !(rand() & 7)) {
                    c->stamina -= c->maxStamina / 500;
                    if (c->personality == PERSONALITY_WILD) {
                        c->dashTime = 10;
                    } else {
                        c->speed -= c->speed / 4;
                    }
                }
            }
        } else {
            laneChange = TRACK_PART(ChocoboRacingLines, racingLines)[c->segment].lane[c->racingLine];
            laneChange -= c->laneWeight;
            if (laneChange < 0) {
                if (-laneChange > c->laneStep) {
                    laneChange = c->laneBias - c->laneStep;
                }
            } else if (laneChange > c->laneStep) {
                laneChange = c->laneStep + c->laneBias;
            }
            for (k = 0; k < NUM_CHOCOBO; k++) {
                Chocobo* other;

                if (k == id) {
                    continue;
                }
                j = c->segment - g_ChocoboRacers[k].segment;
                other = &g_ChocoboRacers[k];
                if (Abs(j) < 20) {
                    j = c->laneWeight - other->laneWeight;
                    if ((Abs(j) < 16 && !(rand() & 0x1F)) || c->finished) {
                        laneChange += ((rand() & 7) - 3) * 16;
                    }
                }
            }
            c->laneWeight += laneChange;
        }

        if (!c->finished) {
            c->speed =
                c->paceSpeed + TRACK_PART(ChocoboRacingLines, racingLines)[c->segment].speed[c->racingLine] * c->paceSpeed / 1024;
            if (c->stamina < TIRED_STAMINA) {
                c->speed -= c->speed / 4;
                c->animation = CHOCOBO_ANIM_TIRED;
            } else if (g_ChocoboLastRacerId == id) {
                c->speed += c->speed / 8;
            }
        }
        if (!c->dashTime && c->rank < 3) {
            if (c->raceStyle != RACE_STYLE_LEAD) {
                if (c->segment < c->spurtSegment) {
                    c->speed -= c->speed / (c->rank + 7);
                }
            } else {
                if (c->segment < c->spurtSegment) {
                    c->speed -= c->speed / (c->rank + 8);
                }
            }
        }
        value = c->slowSurfaces & g_ChocoboSegments[c->segment].surface;
        if (value) {
            c->speed -= c->speed * value / 4;
        }
        if (c->laneWeight > MAX_LANE_WEIGHT) {
            c->laneWeight = MAX_LANE_WEIGHT;
        } else if (c->laneWeight < MIN_LANE_WEIGHT) {
            c->laneWeight = MIN_LANE_WEIGHT;
        }

        FindWayPoints(c, &ahead);
        SET_DIRECTION(dir, ahead, c);
        c->targetHeading.vy = ChocoboCalcAngle(dir.vx, dir.vz);
        if (g_ChocoboSegments[c->segment].event) {
            ChocoboQueueEvent(g_ChocoboSegments[c->segment].event, id);
            g_ChocoboSegments[c->segment - 1].event = 0;
            g_ChocoboSegments[c->segment].event = 0;
            g_ChocoboSegments[c->segment + 1].event = 0;
        }
        if (g_ChocoboSegments[c->segment].p1.pad) {
            ChocoboStartProp(g_ChocoboSegments[c->segment].p1.pad);
        }
    } else {
        c->stuckTime++;
        otherLane = LANE_SCALE - c->laneWeight;
        if (c->stuckTime >= 16 && g_ChocoboRaceStarted && !c->finished) {
            c->segment += 2;
            c->nextSegment += 2;
            SET_LANE_POINT(c->pos, c->segment, otherLane);
            SET_LANE_POINT(c->next, c->nextSegment, otherLane);
            c->stuckTime = 0;
            c->speed = c->paceSpeed = c->targetSpeed = c->runSpeed;
            SET_DIRECTION(dir, c->next, c);
            c->heading.vy = c->targetHeading.vy = ChocoboCalcAngle(dir.vx, dir.vz);
        }
    }

    if (c->segment > g_ChocoboSegCount - 10 && !c->finished) {
        c->finished = -1;
        c->next.vx = c->startPos.vx;
        c->next.vy = c->startPos.vy;
        c->next.vz = c->startPos.vz;
        place = 1;
        for (j = 0; j < NUM_CHOCOBO; j++) {
            if (g_ChocoboRacers[j].finishPlace >= place) {
                place = g_ChocoboRacers[j].finishPlace + 1;
            }
        }
        c->finishPlace = place;
        if (place == 1) {
            g_ChocoboFinishCameraRacer = id;
            if (!g_ChocoboPlayerRacing) {
                g_AkaoCmd.opcode = AKAO_PLAY_MUSIC;
                g_AkaoCmd.params[0] = (uintptr_t)CHOCOBO_MUSIC_WON;
                AkaoExec();
            }
        }
        if (place == 2) {
            g_ChocoboCanSkip = -1;
        }
        if (g_ChocoboPlayerRacing && id == 0) {
            if (g_ChocoboRacers[0].finishPlace == 1) {
                g_AkaoCmd.params[0] = (uintptr_t)CHOCOBO_MUSIC_WON;
            } else {
                g_AkaoCmd.params[0] = (uintptr_t)CHOCOBO_MUSIC_LOST;
            }
            g_AkaoCmd.opcode = AKAO_PLAY_MUSIC;
            AkaoExec();
        }
    }

    // Turn the racer a quarter of the way and move it in the new direction.
    TURN_RACER(c, 4);
    if (speed) {
        MOVE_RACER(c, speed);
    }

    // The height of the plane of the segment under the racer.
    GET_SEGMENT_NORMAL(normal, edge, rel, c);
    if (normal.vy) {
        value = CHOCOBO_PLANE_HEIGHT(c, c->segment, normal);
    } else {
        value = c->pos.vy;
    }
    c->pos.vy = (c->smoothPos.vy + value) / 2;
    c->smoothPos.vy = c->pos.vy;
}

// Puts the camera anchor next to a racer, unless it follows that one already.
void ChocoboFollowRacer(s32 id) {
    VECTOR dir;
    Chocobo* c;
    s32 w;

    if (g_ChocoboAnchorRacer != id) {
        g_ChocoboAnchorRacer = id;
        c = &g_ChocoboRacers[NUM_CHOCOBO];
        *c = g_ChocoboRacers[id];
        c->laneWeight = MIDDLE_LANE;
        w = LANE_SCALE - MIDDLE_LANE;
        SET_LANE_POINT(c->pos, c->segment, w);
        SET_LANE_POINT(c->next, c->nextSegment, w);
        SET_DIRECTION(dir, c->next, c);
        c->targetHeading.vy = ChocoboCalcAngle(dir.vx, dir.vz);
    }
}

// Puts the camera anchor at the start of a segment, with the given speed along the course.
void ChocoboFollowRacerFrom(s32 id, s32 speed, s32 seg) {
    VECTOR dir;
    Chocobo* c;
    s32 next;
    s32 w;

    g_ChocoboAnchorRacer = id;
    c = &g_ChocoboRacers[NUM_CHOCOBO];
    *c = g_ChocoboRacers[id];
    next = (seg + 1 + g_ChocoboSegCount) % g_ChocoboSegCount;
    c->laneWeight = MIDDLE_LANE;
    w = LANE_SCALE - MIDDLE_LANE;
    c->segment = seg;
    c->speed = speed;
    c->nextSegment = next;
    SET_LANE_POINT(c->pos, seg, w);
    SET_LANE_POINT(c->next, next, w);
    SET_DIRECTION(dir, c->next, c);
    c->targetHeading.vy = ChocoboCalcAngle(dir.vx, dir.vz);
}
