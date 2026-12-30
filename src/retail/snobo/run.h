#ifndef RETAIL_SNOW_RUN_H
#define RETAIL_SNOW_RUN_H

#include "camera.h"
#include "draw.h"
#include <libgpu.h>

// What the states of both games call to move and draw a run. The work areas are in the scratchpad.

// Icicle Inn always uses snow. The first Gold Saucer game passes the trial flag to draw every time trial on
// a checkerboard. Later versions read the player's choice inside SnowDrawCourse.
#ifndef SNOW_SECOND_COURSE
#define SNOW_DRAW_COURSE(behind, count) SnowDrawCourse(0, behind, count)
#elif defined(RETAIL_JP)
#define SNOW_DRAW_COURSE(behind, count) SnowDrawCourse(g_SnowTimeTrial, behind, count)
#else
#define SNOW_DRAW_COURSE SnowDrawCourse
#endif

#ifndef SNOW_SECOND_COURSE
s16 g_SnowTechScore;
s16 g_SnowTimeScore;

void SnowSaveCourseLocation(void);
void SnowScoreBeforeFork(void);
void SnowStepRun(s32 move, s32 draw);
#endif

void SnowCalcSurfaceNormal(s32 segment, s32 poly, SVECTOR* normal, SnowWork* work);
void SnowDrawFadeToWhite(u32 level, OT_TYPE* ot);
void SnowDrawRider(SVECTOR* position, SnowWork* work, s32 update, s32 shadow);
void SnowDrawWake(SnowRider* rider, MATRIX* camera, SnowWork* work, s32 moving);
void SnowUpdateRiderPhysics(SnowRider* rider, SnowWork* work);
void SnowCalcRunScore(void);

// The states of the main loop, in their order.
void SnowMainFadeIn(void);
void SnowMainTitle(void);
void SnowMainRun(void);
void SnowMainGoal(void);
void SnowMainFinish(void);

// Where the rider is drawn: whole world units from g_SnowViewOrigin. An inline function would get the address in a
// register, which the original does not use.
#define SNOW_PLACE_RIDER(view)                                                                                         \
    (view).vx = (g_SnowRider.position.vx >> 12) - g_SnowViewOrigin.x;                                                  \
    (view).vy = (g_SnowRider.position.vy >> 12) - g_SnowViewOrigin.y;                                                  \
    (view).vz = (g_SnowRider.position.vz >> 12) - g_SnowViewOrigin.z

extern RECT g_SnowScreens; // both frame buffers
SVECTOR g_SnowTitleView;
SVECTOR g_SnowRunView;

// The slope of the ground, or level in the air. Only the shadow takes it, and loses it: see SnowDrawPlayerShadow.
static inline void SnowUpdateTargetTilt(s32 airborneTicks) {
    if (airborneTicks > 8) {
        g_SnowRider.targetTilt.vz = 0;
        g_SnowRider.targetTilt.vx = 0;
    } else {
        SnowNormalToAngles(&g_SnowRider.normal, &g_SnowRider.targetTilt);
    }
}

#endif
