//! PSYQ=3.3 CC1=2.7.2 COMM=true FORCE_ADDR=true

#include "submar.h"

#define SUB_HIT_DIST 32 // from the middle of the target

// Frees all torpedoes and gives them the speed of their side.
void SubInitTorpedoes(void) {
    u32 i;

    for (i = 0; i < SUB_TORPEDOES; i++) {
        setVector(&g_SubTorpedoes[i].pos, 0, 0, 0);
        setVector(&g_SubTorpedoes[i].targetPos, 0, 0, 0);
        setVector(&g_SubTorpedoes[i].rot, 0, 0, 0);
        setVector(&g_SubTorpedoes[i].dir, 0, 0, SUB_ONE);
        setVector(&g_SubTorpedoes[i].targetRot, 0, 0, 0);
        setVector(&g_SubTorpedoes[i].targetDir, 0, 0, SUB_ONE);
        g_SubTorpedoes[i].targetDist = 0;
        g_SubTorpedoes[i].aim = SUB_ONE;
        g_SubTorpedoes[i].speed = 0;
        g_SubTorpedoes[i].life = 0;
        g_SubTorpedoes[i].hitDist = SUB_HIT_DIST;
        g_SubTorpedoes[i].flags = SUB_TORPEDO_FREE;
        g_SubTorpedoes[i].cell = 0;
        g_SubTorpedoes[i].target = NULL;
    }
    for (i = 0; i < SUB_PLAYER_TORPEDOES; i++) {
        g_SubTorpedoes[i].maxSpeed = g_SubPlayerSpec.speed;
    }
    for (i = SUB_PLAYER_TORPEDOES; i < SUB_TORPEDOES; i++) {
        g_SubTorpedoes[i].maxSpeed = g_SubEnemySpec.speed;
    }
    g_SubMisses = 0;
}

// Fires a torpedo at the enemy that the lock is on.
void SubFireTorpedo(void) {
    s32 i;
    s32 tube;
    SubEnemy* enemy;
    SubTorpedo* torpedo;
    s32 x;
    s32 y;
    s32 z;
    s32 speed;
    SVECTOR* points;
    s32 xy;
    s32 zw;

    i = 0;
    while (g_SubPlayer.tubes[i] != SUB_TUBE_READY) {
        i++;
        if (i >= SUB_TUBES) {
            break;
        }
    }
    if (i >= SUB_TUBES) {
        return;
    }
    tube = i;
    i = 0;
    while (g_SubTorpedoes[i].flags != SUB_TORPEDO_FREE) {
        i++;
        if (i >= SUB_PLAYER_TORPEDOES) {
            break;
        }
    }
    if (i >= SUB_PLAYER_TORPEDOES) {
        return;
    }
    enemy = g_SubEnemies;
    do {
        if (enemy->lockState & SUB_LOCK_ON) {
            x = g_SubPlayer.right.vx * g_SubTubeSide;
            y = g_SubPlayer.right.vy * g_SubTubeSide;
            z = g_SubPlayer.right.vz * g_SubTubeSide;
            if (tube & 1) { // on the left side
                x = -x;
                y = -y;
                z = -z;
            }
            x += g_SubPlayer.up.vx * g_SubTubeUp;
            y += g_SubPlayer.up.vy * g_SubTubeUp;
            z += g_SubPlayer.up.vz * g_SubTubeUp;
            x += g_SubPlayer.pos.vx;
            y += g_SubPlayer.pos.vy;
            z += g_SubPlayer.pos.vz;
            torpedo = &g_SubTorpedoes[i];
            torpedo->pos.vx = x;
            torpedo->pos.vy = y;
            torpedo->pos.vz = z;
            torpedo->trailPoints[0].vx = x >> 12;
            torpedo->trailPoints[0].vy = y >> 12;
            torpedo->trailPoints[0].vz = z >> 12;
            torpedo->targetPos.vx = enemy->pos.vx;
            torpedo->targetPos.vy = enemy->pos.vy;
            torpedo->targetPos.vz = enemy->pos.vz;
            torpedo->rot.vx = g_SubPlayer.rot.vx;
            torpedo->rot.vy = g_SubPlayer.rot.vy;
            torpedo->rot.vz = g_SubPlayer.rot.vz;
            speed = g_SubPlayer.speed;
            if (g_SubPlayerSpec.speed / 2 >= speed) {
                speed = g_SubPlayerSpec.speed / 2;
            }
            torpedo->speed = speed;
            torpedo->life = g_SubPlayerSpec.life;
            torpedo->flags = SUB_TORPEDO_RUNS;
            torpedo->target = enemy;
            g_SubPlayer.tubes[tube] = 0;
            torpedo->trailTimer = g_SubTrailTime;
            points = g_SubTorpedoes[i].trailPoints;
            torpedo->trail[0] = &points[0];
            torpedo->trail[1] = &points[1];
            torpedo->trail[2] = &points[2];
            torpedo->trail[3] = &points[3];
            torpedo->trail[4] = &points[4];
            xy = WORD(points[0].vx);
            zw = WORD(g_SubTorpedoes[i].trailPoints[0].vz);
            WORD(g_SubTorpedoes[i].trailPoints[1].vx) = xy;
            WORD(g_SubTorpedoes[i].trailPoints[1].vz) = zw;
            WORD(g_SubTorpedoes[i].trailPoints[2].vx) = xy;
            WORD(g_SubTorpedoes[i].trailPoints[2].vz) = zw;
            WORD(g_SubTorpedoes[i].trailPoints[3].vx) = xy;
            WORD(g_SubTorpedoes[i].trailPoints[3].vz) = zw;
            WORD(g_SubTorpedoes[i].trailPoints[4].vx) = xy;
            WORD(g_SubTorpedoes[i].trailPoints[4].vz) = zw;
            g_AkaoCmd.opcode = AKAO_PLAY_SLOT3;
            g_AkaoCmd.params[0] = AKAO_PAN_CENTER;
            g_AkaoCmd.params[1] = SUB_SOUND_FIRE;
            AkaoExec();
            break;
        }
        enemy++;
    } while (enemy < &g_SubEnemies[SUB_ENEMIES]);
}
