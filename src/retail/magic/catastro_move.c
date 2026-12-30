//! PSYQ=3.3 CC1=2.6.3
#include "catastro.h"
#include "summon_camera.h"

#define NO_TARGET -1

extern s32 g_MagicBeamStarted;
extern s32 g_MagicMoveTarget;
extern s32 g_MagicNextTarget;
s32 g_MagicMoveLeft;
s32 g_MagicMoveSpeed;
s32 g_MagicNextSpeed;
VECTOR g_MagicMoveDirection;
VECTOR g_MagicNextDirection;

// Moves the end of the beam straight to a target in g_MagicReachTime frames, then bends its way towards the next one
// for g_MagicBendTime. After the last one it goes straight on.
s32 MagicMoveBeam(SVECTOR* pos) {
    SVECTOR target;
    s32 ease;

    if (g_MagicBeamStarted == 0) {
        while (!((g_MagicHitTargets >> g_MagicNextTarget) & 1)) {
            g_MagicNextTarget++;
        }
        BattleGetPartPosition(g_MagicNextTarget, FIRST_BONE(g_MagicNextTarget), &target);
        pos->vx = target.vx + (rand() % 2000 - 1000);
        pos->vy = 0;
        pos->vz = target.vz + (rand() % 2000 - 1000);
        g_MagicMoveLeft = 0;
        g_MagicBeamStarted++;
    }
    if (g_MagicMoveLeft == 0) {
        g_MagicMoveTarget = g_MagicNextTarget++;
        if (g_MagicHitTargets < (1 << g_MagicNextTarget)) {
            g_MagicNextTarget = NO_TARGET;
        } else {
            while (!((g_MagicHitTargets >> g_MagicNextTarget) & 1)) {
                g_MagicNextTarget++;
            }
        }
        BattleGetPartPosition(g_MagicMoveTarget, FIRST_BONE(g_MagicMoveTarget), &target);
        g_MagicMoveDirection.vx = target.vx - pos->vx;
        g_MagicMoveDirection.vy = 0;
        g_MagicMoveDirection.vz = target.vz - pos->vz;
        g_MagicMoveSpeed = SquareRoot0(VectorNormal(&g_MagicMoveDirection, &g_MagicMoveDirection)) / g_MagicReachTime;
        g_MagicMoveLeft = g_MagicMoveTime;
    }
    if (g_MagicMoveLeft > g_MagicBendTime) {
        pos->vx += g_MagicMoveDirection.vx * g_MagicMoveSpeed >> 12;
        pos->vz += g_MagicMoveDirection.vz * g_MagicMoveSpeed >> 12;
    } else if (g_MagicNextTarget != NO_TARGET) {
        BattleGetPartPosition(g_MagicNextTarget, FIRST_BONE(g_MagicNextTarget), &target);
        g_MagicNextDirection.vx = target.vx - pos->vx;
        g_MagicNextDirection.vy = 0;
        g_MagicNextDirection.vz = target.vz - pos->vz;
        g_MagicNextSpeed = SquareRoot0(VectorNormal(&g_MagicNextDirection, &g_MagicNextDirection)) / g_MagicBendTime;
        ease = MagicEaseCamera((g_MagicMoveLeft << 12) / g_MagicBendTime, 0x130);
        pos->vx += ((g_MagicMoveDirection.vx * ease + g_MagicNextDirection.vx * (FP12_ONE - ease)) >> 12) *
                       ((g_MagicMoveSpeed * ease + g_MagicNextSpeed * (FP12_ONE - ease)) >> 12) >>
                   12;
        pos->vz += ((g_MagicMoveDirection.vz * ease + g_MagicNextDirection.vz * (FP12_ONE - ease)) >> 12) *
                       ((g_MagicMoveSpeed * ease + g_MagicNextSpeed * (FP12_ONE - ease)) >> 12) >>
                   12;
    } else {
        pos->vx += g_MagicMoveDirection.vx * g_MagicMoveSpeed >> 12;
        pos->vz += g_MagicMoveDirection.vz * g_MagicMoveSpeed >> 12;
        g_MagicMoveLeft++;
    }
    g_MagicMoveLeft--;
    return 0;
}
