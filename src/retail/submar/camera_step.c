//! PSYQ=3.3 CC1=2.7.2 COMM=true FORCE_ADDR=true

#include "submar.h"
#include "gte.h"

// Moves the camera one step of the way in g_SubCamInterp, at the end to its goal.
void SubStepCamera(void) {
    s32 t = g_SubCamInterp.interpT;

    if (t < SUB_ONE) {
        s32 x;
        s32 y;
        s32 z;

        gte_lddp(t);
        gte_ldsv(&g_SubCamInterp.diffRot);
        gte_gpf12();
        gte_readir(x, y, z);
        gte_mtc2(g_SubCamInterp.diffDist, 9);
        gte_mtc2(g_SubCamInterp.diffFov, 10);
        gte_gpf12();
        g_SubPlayer.camRot.vx = g_SubCamInterp.srcRot.vx + x;
        g_SubPlayer.camRot.vy = g_SubCamInterp.srcRot.vy + y;
        g_SubPlayer.camRot.vz = g_SubCamInterp.srcRot.vz + z;
        gte_mfc2(x, 9);
        gte_mfc2(y, 10);
        g_SubPlayer.camDist = g_SubCamInterp.srcDist + x;
        g_SubFov = g_SubCamInterp.srcFov + y;
        g_SubCamInterp.interpT = t + g_SubCamInterp.interpStep;
    } else {
        g_SubCamInterp.interpT = 0;
        g_SubCamInterp.active = 0;
        g_SubPlayer.camRot.vx = g_SubCamInterp.dstRot.vx;
        g_SubPlayer.camRot.vy = g_SubCamInterp.dstRot.vy;
        g_SubPlayer.camRot.vz = g_SubCamInterp.dstRot.vz;
        g_SubPlayer.camDist = g_SubCamInterp.dstDist;
        g_SubFov = g_SubCamInterp.dstFov;
    }
}
