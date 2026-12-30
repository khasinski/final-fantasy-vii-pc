//! PSYQ=3.3 CC1=2.7.2 COMM=true FORCE_ADDR=true

#include "submar.h"
#include "gte.h"

// Makes the oldest point of the trail the newest one, at the place of the torpedo. SubUpdateTorpedoes has a copy of it.
inline void SubPushTrail(SubTorpedo* torpedo) {
    SVECTOR* last;
    s32 x, y, z;

    x = torpedo->pos.vx;
    last = torpedo->trail[4];
    y = torpedo->pos.vy;
    last->vx = x >> 12;
    z = torpedo->pos.vz;
    last->vy = y >> 12;
    last->vz = z >> 12;

    torpedo->trail[4] = torpedo->trail[3];
    torpedo->trail[3] = torpedo->trail[2];
    torpedo->trail[2] = torpedo->trail[1];
    torpedo->trail[1] = torpedo->trail[0];
    torpedo->trail[0] = last;
}

#define SUB_BURST_TIME 12    // frames
#define SUB_STRAIGHT_TIME 32 // that a torpedo without a target still goes on, at most
#define SUB_MIN_AIM 0x800    // the cosine of 60 degrees: beyond that a torpedo loses its target

// Moves the torpedoes and lets them hit their target, a mine or the sea floor.
void SubUpdateTorpedoes(void) {
    SubTorpedo* torpedo;
    SubMapCell* cell;
    s32 x;
    s32 y;
    s32 z;

    SubAimTorpedoes();
    torpedo = g_SubTorpedoes;
    do {
        if (torpedo->flags & SUB_TORPEDO_RUNS) {
            SubSteerTorpedo(torpedo);
        }
        x = torpedo->pos.vx;
        y = torpedo->pos.vy;
        z = torpedo->pos.vz;
        if (torpedo->flags & SUB_TORPEDO_MOVES) {
            x += torpedo->dir.vx * torpedo->speed >> 12;
            y += torpedo->dir.vy * torpedo->speed >> 12;
            z += torpedo->dir.vz * torpedo->speed >> 12;
        }
        if (SUB_IS_BEYOND(x) || SUB_IS_BEYOND(z) || (u32)y > SUB_SEA_DEPTH << 12) {
            torpedo->flags = SUB_TORPEDO_FREE;
            torpedo->life = 0;
            torpedo->target = NULL;
        } else {
            torpedo->pos.vx = x;
            torpedo->pos.vy = y;
            torpedo->pos.vz = z;
        }
        if (torpedo->flags & SUB_TORPEDO_MOVES) {
            torpedo->trailTimer--;
            if (torpedo->trailTimer <= 0) {
                SubPushTrail(torpedo);
                torpedo->trailTimer = g_SubTrailTime;
            }
        }
        if (torpedo->flags & SUB_TORPEDO_MOVES) {
            SubLocateTorpedo(torpedo);
        }
        if (torpedo->flags & SUB_TORPEDO_MOVES) {
            cell = &g_SubMapCells[torpedo->cell];
            if (cell->flags & SUB_CELL_MINE) {
                if (!(cell->flags & SUB_CELL_EXPLODING) && SUB_AT_MINE(torpedo->pos.vy >> 12, cell)) {
                    torpedo->flags = SUB_TORPEDO_GROUNDED;
                    torpedo->life = SUB_BURST_TIME;
                    torpedo->target = NULL;
                    g_SubMapCells[torpedo->cell].flags |= SUB_CELL_EXPLODING | SUB_CELL_BURST_TIME;
                    g_AkaoCmd.opcode = AKAO_PLAY_SLOT3;
                    g_AkaoCmd.params[0] = AKAO_PAN_CENTER;
                    g_AkaoCmd.params[1] = SUB_SOUND_MINE;
                    AkaoExec();
                }
            }
            if (g_SubMapCells[torpedo->cell].floorY - (torpedo->pos.vy >> 12) < 0) {
                torpedo->flags = SUB_TORPEDO_GROUNDED;
                torpedo->life = SUB_BURST_TIME;
                torpedo->target = NULL;
            }
        }
        switch (torpedo->flags) {
        case SUB_TORPEDO_RUNS:
            if (torpedo->life > 0) {
                if (torpedo->targetDist < torpedo->hitDist) {
                    if (torpedo->target != NULL) {
                        g_AkaoCmd.opcode = AKAO_PLAY_SLOT3;
                        g_AkaoCmd.params[0] = AKAO_PAN_CENTER;
                        g_AkaoCmd.params[1] = SUB_SOUND_HIT;
                        AkaoExec();
                        if (torpedo->target == &g_SubPlayer) {
                            g_SubShake.size += g_SubShake.startSize;
                        }
                        ((SubTarget*)torpedo->target)->hp -= SUB_TORPEDO_DAMAGE;
                        torpedo->target = NULL;
                    }
                    torpedo->flags = SUB_TORPEDO_HIT;
                    torpedo->life = SUB_BURST_TIME;
                } else if (torpedo->aim < SUB_MIN_AIM ||
                           (torpedo->target != NULL && ((SubTarget*)torpedo->target)->hp <= 0)) {
                    torpedo->flags = SUB_TORPEDO_STRAIGHT;
                    torpedo->target = NULL;
                    if (torpedo->life >= SUB_STRAIGHT_TIME) {
                        torpedo->life = SUB_STRAIGHT_TIME;
                    }
                    if (torpedo < &g_SubTorpedoes[SUB_PLAYER_TORPEDOES]) {
                        g_SubMisses++;
                    }
                } else {
                    torpedo->targetPos.vx = ((SubTarget*)torpedo->target)->pos.vx;
                    torpedo->targetPos.vy = ((SubTarget*)torpedo->target)->pos.vy;
                    torpedo->targetPos.vz = ((SubTarget*)torpedo->target)->pos.vz;
                }
                torpedo->life--;
            } else {
                torpedo->flags = SUB_TORPEDO_SPENT;
                torpedo->target = NULL;
                torpedo->life = SUB_BURST_TIME;
                if (torpedo < &g_SubTorpedoes[SUB_PLAYER_TORPEDOES]) {
                    g_SubMisses++;
                }
            }
            break;
        case SUB_TORPEDO_STRAIGHT:
            if (torpedo->life > 0) {
                if (torpedo->targetDist < torpedo->hitDist) {
                    torpedo->flags = SUB_TORPEDO_SPENT;
                    torpedo->life = SUB_BURST_TIME;
                }
                torpedo->life--;
            } else {
                torpedo->flags = SUB_TORPEDO_SPENT;
                torpedo->life = SUB_BURST_TIME;
            }
            break;
        case SUB_TORPEDO_GROUNDED:
        case SUB_TORPEDO_SPENT:
        case SUB_TORPEDO_HIT:
            torpedo->life--;
            if (torpedo->life <= 0) {
                torpedo->flags = SUB_TORPEDO_FREE;
                torpedo->life = 0;
                torpedo->target = NULL;
            }
            break;
        }
        torpedo++;
    } while (torpedo < &g_SubTorpedoes[SUB_TORPEDOES]);
    gte_SetRotMatrix(&g_SubViewMatrix);
    gte_SetTransMatrix(&g_SubViewMatrix);
}
