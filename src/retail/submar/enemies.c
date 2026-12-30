//! PSYQ=3.3 CC1=2.7.2 COMM=true FORCE_ADDR=true

#include "aim.h"

static s32 SubAtan2(s32 y, s32 x);
static s32 SubNormalize(VECTOR* v);

// Finds the angles that lead every enemy to the next point of its way. SubUpdateEnemies turns it.
void SubAimEnemies(void) {
    SubEnemy* enemy;
    AimWork* work;
    s32 x;
    s32 yz;

    work = AIM_WORK;
    enemy = g_SubEnemies;
    do {
        if (enemy->flags & SUB_ENEMY_PRESENT) {
            work->dir.vx = (enemy->waypoint->pos.vx - enemy->pos.vx) >> 12;
            work->dir.vy = (enemy->waypoint->pos.vy - enemy->pos.vy) >> 12;
            work->dir.vz = (enemy->waypoint->pos.vz - enemy->pos.vz) >> 12;
            SubNormalize(&work->dir);

            // The outer product of the direction and the first axis that is not parallel to it.
            x = work->dir.vx;
            yz = work->dir.vy;
            gte_ctc2(x, 0);
            gte_ctc2(yz, 2);
            yz = work->dir.vz;
            gte_ctc2(yz, 4);
            gte_ldlvl3(&g_SubUp);
            gte_op12();
            gte_stmac(&work->side);
            if (SubNormalize(&work->side) == 0) {
                gte_ldlvl3(&g_SubAxisZ);
                gte_op12();
                gte_stmac(&work->side);
                if (SubNormalize(&work->side) == 0) {
                    gte_ldlvl3(&g_SubAxisX);
                    gte_op12();
                    gte_stmac(&work->side);
                    SubNormalize(&work->side);
                }
            }

            gte_ldflat(&work->dir);
            gte_sqr0();
            enemy->targetRot.vx = -SubAtan2(work->dir.vy, SubLengthXZ());
            enemy->targetRot.vy = -SubAtan2(work->side.vz, work->side.vx);
            enemy->targetRot.vz = 0;
        }
        enemy++;
    } while (enemy < &g_SubEnemies[SUB_ENEMIES]);
}

#include "vector.inc"

#define SUB_FOUND_TIME 60 // frames until a new find is lost again
#define SUB_FIRE_RANGE 512
#define SUB_ENEMY_TUBE_TIME 96
// Angles for each frame, and how a sunk enemy goes down.
#define SUB_ENEMY_PITCH_STEP 4
#define SUB_ENEMY_YAW_STEP 8
#define SUB_SINK_SPEED 0x800
#define SUB_SINK_STEP 4
#define SUB_SINK_ANGLE 0x300

// SubCellAt in two steps, as the original counts the column and the row in the variables of the place.
#define SUB_TO_CELL(x, z)                                                                          \
    (x) = ((x) + SUB_SEA_HALF) / SUB_CELL_SIZE;                                                    \
    if ((x) < 0) {                                                                                 \
        (x) = 0;                                                                                   \
    }                                                                                              \
    if ((x) > SUB_MAP_SIDE - 1) {                                                                  \
        (x) = SUB_MAP_SIDE - 1;                                                                    \
    }                                                                                              \
    (z) = (SUB_SEA_HALF - (z)) / SUB_CELL_SIZE;                                                    \
    if ((z) < 0) {                                                                                 \
        (z) = 0;                                                                                   \
    }                                                                                              \
    if ((z) > SUB_MAP_SIDE - 1) {                                                                  \
        (z) = SUB_MAP_SIDE - 1;                                                                    \
    }

// Turns, moves and sinks the enemies, looks where they are from the player, lets them fire and loads their tubes.
// Brings the state of the lock on them up to date as the wave of the sonar passes and the time runs out.
void SubUpdateEnemies(void) {
    SubEnemy* enemy;
    s32 zeros;
    s32 value;
    s32 present;
    s32 i;

    enemy = g_SubEnemies;
    do {
        if (enemy->flags & SUB_ENEMY_PRESENT) {
            SubSinCos* angleX;
            SubSinCos* angleY;
            s32 to;
            s32 from;
            s32 turn;
            s32 side;
            s16 cosine;

            to = SUB_FULL_ANGLE(enemy->targetRot.vx);
            from = SUB_FULL_ANGLE(enemy->rot.vx);
            turn = to - from;
            SUB_WRAP_ANGLE(turn);
            if (turn > 0) {
                turn = SUB_ENEMY_PITCH_STEP;
            } else if (turn < 0) {
                turn = -SUB_ENEMY_PITCH_STEP;
            }
            from += turn;
            SUB_WRAP_ANGLE(from);
            enemy->rot.vx = from;
            to = SUB_FULL_ANGLE(enemy->targetRot.vy);
            from = SUB_FULL_ANGLE(enemy->rot.vy);
            turn = to - from;
            SUB_WRAP_ANGLE(turn);
            if (turn > 0) {
                turn = SUB_ENEMY_YAW_STEP;
            } else if (turn < 0) {
                turn = -SUB_ENEMY_YAW_STEP;
            }
            from += turn;
            SUB_WRAP_ANGLE(from);
            enemy->rot.vy = from;
            angleY = &SUB_SINCOS_PAIR(enemy->rot.vy);
            angleX = &SUB_SINCOS_PAIR(enemy->rot.vx);
            value = angleX->cosine;
            side = value * angleY->sine;
            cosine = angleY->cosine;
            enemy->dir.vy = -angleX->sine;
            enemy->dir.vx = side >> 12;
            value = value * cosine;
            enemy->dir.vz = value >> 12;
        }

        if (enemy->flags & SUB_ENEMY_ALIVE) {
            s32 speed;
            s32 x;
            s32 y;
            s32 z;
            s32 more;

            speed = enemy->speed;
            x = enemy->pos.vx + ((enemy->dir.vx * speed) >> 12);
#ifdef RETAIL_JP
            y = enemy->pos.vy + ((enemy->dir.vy * speed) >> 12);
            z = enemy->pos.vz + ((enemy->dir.vz * speed) >> 12);
#else
            z = enemy->pos.vz + ((enemy->dir.vz * speed) >> 12);
            y = enemy->pos.vy + ((enemy->dir.vy * speed) >> 12);
#endif
            if (SUB_IS_BEYOND(x) || (u32)y > SUB_SEA_DEPTH << 12 || SUB_IS_BEYOND(z)) {
                enemy->flags = (enemy->flags & ~SUB_ENEMY_ALIVE) | SUB_ENEMY_STOPPED;
                continue;
            }
            enemy->pos.vx = x;
            enemy->pos.vy = y;
            enemy->pos.vz = z;
#ifndef RETAIL_JP
            x >>= 12;
            z >>= 12;
            SUB_TO_CELL(x, z);
            enemy->cell = z * SUB_MAP_SIDE + x;
#endif
            more = enemy->targetSpeed - speed;
            if ((u32)(more + 8) > 16) {
                more /= 8;
            } else if (more > 0) {
                more = 1;
            } else if (more < 0) {
                more = -1;
            }
            speed += more;
            enemy->speed = speed;
        } else if (enemy->flags & SUB_ENEMY_SINKING) {
            if (enemy->pos.vy < g_SubMapCells[(SUB_SEA_HALF - (enemy->pos.vz >> 12)) / SUB_CELL_SIZE * SUB_MAP_SIDE +
                                              ((enemy->pos.vx >> 12) + SUB_SEA_HALF) / SUB_CELL_SIZE]
                                        .floorY
                                    << 12) {
                enemy->pos.vy += SUB_SINK_SPEED;
                if (enemy->rot.vx > -SUB_SINK_ANGLE) {
                    enemy->rot.vx -= SUB_SINK_STEP;
                }
                if (enemy->rot.vz > -SUB_SINK_ANGLE) {
                    enemy->rot.vz -= SUB_SINK_STEP;
                    enemy->pos.vx += enemy->dir.vx / 4;
                    enemy->pos.vz += enemy->dir.vz / 4;
                }
            } else {
                enemy->flags = 0;
                g_SubEnemySunk++;
                g_SubEnemySinking--;
            }
        }

        if (enemy->flags & SUB_ENEMY_ALIVE) {
            s32 x;
            s32 y;
            s32 z;
            s32 yy;
            s32 zz;
            s32 shift;

            x = (enemy->waypoint->pos.vx - enemy->pos.vx) >> 12;
            y = (enemy->waypoint->pos.vy - enemy->pos.vy) >> 12;
            z = (enemy->waypoint->pos.vz - enemy->pos.vz) >> 12;
            gte_ldir(x, y, z);
            gte_sqr0();
            gte_readmac(value, yy, zz);
            value += yy;
            value += zz;
            gte_ldlzc(value);
            gte_waitzeros(zeros);
            zeros = (zeros >> 1) << 1;
            shift = (31 - zeros) / 2;
            SUB_ROOT_PLACE(value, zeros);
            value = (g_SubSqrt[value - 64] << shift) >> 12;
            enemy->waypointDist = value;
        }

        if (enemy->flags & SUB_ENEMY_PRESENT) {
            s32 x;
            s32 y;
            s32 z;
            s32 xx;
            s32 yy;
            s32 zz;
            s32 shift;
            s32 factor;
            s32 nx;
            s32 ny;
            s32 nz;
            s32 row;
            s32 dot;

            x = enemy->pos.vx - g_SubPlayer.pos.vx;
            x >>= 12;
            y = enemy->pos.vy - g_SubPlayer.pos.vy;
            y >>= 12;
            z = enemy->pos.vz - g_SubPlayer.pos.vz;
            z >>= 12;
            gte_ldir(x, y, z);
            gte_sqr0();
            enemy->relPos.vx = x;
            enemy->relPos.vy = y;
            enemy->relPos.vz = z;
            gte_readmac(xx, yy, zz);
            xx += yy;
            xx += zz;
            gte_ldlzc(xx);
            gte_ldir(x, y, z);
            gte_readzeros(zeros);
            zeros = (zeros >> 1) << 1;
            shift = (31 - zeros) / 2;
            SUB_ROOT_PLACE(xx, zeros);
            factor = g_SubInvSqrt[xx - 64];
            gte_lddp(factor);
            xx = g_SubSqrt[xx - 64];
            gte_gpf0_b();
            enemy->dist = (xx << shift) >> 12;
            gte_readmac(nx, ny, nz);
            nx >>= shift;
            ny >>= shift;
            nz >>= shift;

            // The way from the player along its axes, and the way back along the direction of the enemy.
            row = (nx & 0xFFFF) | (ny << 16);
            gte_ctc2(row, 8);
            row = (nz & 0xFFFF) | (-nx << 16);
            gte_ctc2(row, 9);
            row = (-ny & 0xFFFF) | (-nz << 16);
            gte_ctc2(row, 10);
            gte_ldv0(&g_SubPlayer.dir);
            gte_llv0();
            gte_ldv1(&g_SubPlayer.right);
            gte_ldv2(&enemy->dir);
            gte_mfc2(dot, 25);
            gte_nop();
            gte_llv1_b();
            if (dot < g_SubAheadCos) {
                enemy->flags &= ~SUB_ENEMY_AHEAD;
            } else {
                enemy->flags |= SUB_ENEMY_AHEAD;
            }
            enemy->fwdDot = dot;
            gte_mfc2(dot, 25);
            gte_nop();
            gte_llv2_b();
            enemy->sideDot = dot;
            gte_mfc2(dot, 26);
            if (dot < g_SubAimCos) {
                enemy->flags &= ~SUB_ENEMY_AIMS;
            } else {
                enemy->flags |= SUB_ENEMY_AIMS;
            }
        }

        present = enemy->flags & SUB_ENEMY_PRESENT;
        if (present) {
            if (enemy->hp <= 0) {
                enemy->flags = SUB_ENEMY_SINKING;
                enemy->lockState = 0;
                enemy->lockTimer = 0;
                enemy->hp = 0;
                g_SubEnemySinking++;
                continue;
            }
            if (enemy->waypointDist < enemy->waypoint->radius) {
                enemy->waypoint = enemy->waypoint->next.ptr;
                enemy->targetSpeed = enemy->waypoint->speed;
            }

            if ((enemy->flags & SUB_ENEMY_AIMS) && g_SubEnemiesFire && enemy->lockState != 0) {
                s32 i;
                s32 j;

                for (i = 0; i < SUB_TUBES; i++) {
                    if (enemy->tubes[i] == SUB_TUBE_READY) {
                        for (j = SUB_PLAYER_TORPEDOES; j < SUB_TORPEDOES; j++) {
                            if (g_SubTorpedoes[j].flags == SUB_TORPEDO_FREE) {
                                if (enemy->dist < SUB_FIRE_RANGE) {
                                    s32 xy;
                                    s32 z;

                                    g_SubTorpedoes[j].pos.vx = enemy->pos.vx;
                                    g_SubTorpedoes[j].pos.vy = enemy->pos.vy;
                                    g_SubTorpedoes[j].pos.vz = enemy->pos.vz;
                                    g_SubTorpedoes[j].trailPoints[0].vx = enemy->pos.vx >> 12;
                                    g_SubTorpedoes[j].trailPoints[0].vy = enemy->pos.vy >> 12;
                                    g_SubTorpedoes[j].trailPoints[0].vz = enemy->pos.vz >> 12;
                                    g_SubTorpedoes[j].targetPos.vx = g_SubPlayer.pos.vx;
                                    g_SubTorpedoes[j].targetPos.vy = g_SubPlayer.pos.vy;
                                    g_SubTorpedoes[j].targetPos.vz = g_SubPlayer.pos.vz;
                                    g_SubTorpedoes[j].rot.vx = enemy->rot.vx;
                                    g_SubTorpedoes[j].rot.vy = enemy->rot.vy;
                                    g_SubTorpedoes[j].rot.vz = enemy->rot.vz;
                                    g_SubTorpedoes[j].speed = g_SubEnemySpec.speed / 2;
                                    g_SubTorpedoes[j].life = g_SubEnemySpec.life;
                                    g_SubTorpedoes[j].flags = SUB_TORPEDO_RUNS;
                                    g_SubTorpedoes[j].target = &g_SubPlayer;
                                    g_SubTorpedoes[j].trailTimer = g_SubTrailTime;
                                    g_SubTorpedoes[j].trail[0] = &g_SubTorpedoes[j].trailPoints[0];
                                    g_SubTorpedoes[j].trail[1] = &g_SubTorpedoes[j].trailPoints[1];
                                    g_SubTorpedoes[j].trail[2] = &g_SubTorpedoes[j].trailPoints[2];
                                    g_SubTorpedoes[j].trail[3] = &g_SubTorpedoes[j].trailPoints[3];
                                    g_SubTorpedoes[j].trail[4] = &g_SubTorpedoes[j].trailPoints[4];
                                    xy = WORD(g_SubTorpedoes[j].trailPoints[0].vx);
                                    z = WORD(g_SubTorpedoes[j].trailPoints[0].vz);
                                    WORD(g_SubTorpedoes[j].trailPoints[1].vx) = xy;
                                    WORD(g_SubTorpedoes[j].trailPoints[1].vz) = z;
                                    WORD(g_SubTorpedoes[j].trailPoints[2].vx) = xy;
                                    WORD(g_SubTorpedoes[j].trailPoints[2].vz) = z;
                                    WORD(g_SubTorpedoes[j].trailPoints[3].vx) = xy;
                                    WORD(g_SubTorpedoes[j].trailPoints[3].vz) = z;
                                    WORD(g_SubTorpedoes[j].trailPoints[4].vx) = xy;
                                    WORD(g_SubTorpedoes[j].trailPoints[4].vz) = z;
                                    enemy->tubes[i] = 0;
                                }
                                break;
                            }
                        }
                        break;
                    }
                }
            }

            if (enemy->dist <= g_SubSonarRange) {
                enemy->flags |= SUB_ENEMY_SEEN;
                if (g_SubSonarOn) {
                    s32 behind = g_SubSonarDist - enemy->dist;

                    if (behind >= 0 && behind <= g_SubSonarWidth) {
                        switch (enemy->lockState) {
                        case 0:
                            enemy->lockState = SUB_LOCK_FOUND;
                            enemy->lockTimer = SUB_FOUND_TIME;
                            break;
                        case SUB_LOCK_SEEN:
                            enemy->lockState = SUB_LOCK_READY;
                            enemy->lockTimer = SUB_LOCK_TIME;
                            break;
                        case SUB_LOCK_READY:
                            enemy->lockState = SUB_LOCK_READY;
                            enemy->lockTimer = SUB_LOCK_TIME;
                            break;
                        case SUB_LOCK_ON:
                            enemy->lockTimer = SUB_LOCK_TIME;
                            break;
                        }
                    } else {
                        switch (enemy->lockState) {
                        case 0:
                            break;
                        case SUB_LOCK_FOUND:
                            enemy->lockState = SUB_LOCK_SEEN;
                            enemy->lockTimer = SUB_LOCK_TIME;
                            break;
                        case SUB_LOCK_SEEN:
                        case SUB_LOCK_READY:
                        case SUB_LOCK_ON:
                            break;
                        }
                    }
                }
            } else {
                enemy->lockState = 0;
                enemy->lockTimer = 0;
                enemy->flags &= ~SUB_ENEMY_SEEN;
            }

            if (--enemy->lockTimer < 0) {
                switch (enemy->lockState) {
                case SUB_LOCK_ON:
                    enemy->lockState = SUB_LOCK_READY;
                    enemy->lockTimer = SUB_LOCK_TIME;
                    break;
                case SUB_LOCK_READY:
                    enemy->lockState = SUB_LOCK_SEEN;
                    enemy->lockTimer = SUB_LOCK_TIME;
                    break;
                case SUB_LOCK_SEEN:
                case SUB_LOCK_FOUND:
                    enemy->lockState = 0;
                    enemy->lockTimer = 0;
                    break;
                case 0:
                default:
                    enemy->lockTimer = 0;
                    break;
                }
            }

            for (i = 0; i < SUB_TUBES; i++) {
                s32 tube = enemy->tubes[i];

                if (tube & SUB_TUBE_LOADING) {
                    tube &= SUB_TUBE_FRAMES;
                    tube--;
                    if (tube == 0) {
                        tube = SUB_TUBE_READY;
                    } else {
                        tube = (tube & SUB_TUBE_FRAMES) | SUB_TUBE_LOADING;
                    }
                } else if (!(tube & SUB_TUBE_READY)) {
                    tube = SUB_TUBE_LOADING | SUB_ENEMY_TUBE_TIME;
                }
                enemy->tubes[i] = tube;
            }
        }
    } while (++enemy < &g_SubEnemies[SUB_ENEMIES]);
}

// Keeps the lock on an enemy as long as it is seen ahead, or goes on to the nearest one that is ready.
void SubUpdateLock(void) {
    SubEnemy* enemy;
    SubEnemy* nearest;
    s32 dist;

    enemy = g_SubEnemies;
    do {
        if (enemy->lockState & SUB_LOCK_ON) {
            if (!(enemy->flags & SUB_ENEMY_SEEN)) {
                enemy->lockState = 0;
                enemy->lockTimer = 0;
                break;
            }
            if (enemy->flags & SUB_ENEMY_AHEAD) {
                return;
            }
            enemy->lockState = SUB_LOCK_SEEN;
            enemy->lockTimer = SUB_LOCK_TIME;
            break;
        }
        enemy++;
    } while (enemy < &g_SubEnemies[SUB_ENEMIES]);

    dist = 0x7FFFFFFF;
    nearest = NULL;
    enemy = g_SubEnemies;
    do {
        if ((enemy->flags & (SUB_ENEMY_SEEN | SUB_ENEMY_AHEAD)) == (SUB_ENEMY_SEEN | SUB_ENEMY_AHEAD) &&
            (enemy->lockState & SUB_LOCK_READY)) {
            if (enemy->dist < dist) {
                dist = enemy->dist;
                nearest = enemy;
            }
        }
        enemy++;
    } while (enemy < &g_SubEnemies[SUB_ENEMIES]);
    if (nearest != NULL) {
        nearest->lockState = SUB_LOCK_ON;
        nearest->lockTimer = SUB_LOCK_TIME;
    }
}
