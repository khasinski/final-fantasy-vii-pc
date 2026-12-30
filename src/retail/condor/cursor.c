//! PSYQ=3.3
#include "condor.h"

// The last place of the camera, the upper left corner of what the screen shows of the map.
#define CONDOR_CAM_MAX_X (CONDOR_MAP_WIDTH - CONDOR_SCREEN_WIDTH)
#define CONDOR_CAM_MAX_Y (CONDOR_MAP_HEIGHT - 220) // only 220 lines of the screen are drawn

// The last place of a point on the screen.
#define CONDOR_SCREEN_MAX_X CONDOR_SCREEN_WIDTH
#define CONDOR_SCREEN_MAX_Y 204

// Moves the goal while the player picks it and on the way back from it, otherwise the cursor.
void CondorMoveCursor(s32 pad) {
    CondorPoint* point = &g_CondorCursor;

    if (g_CondorNotice == 0) {
        point = &g_CondorGoal;
    }
    if (g_CondorUiState != CONDOR_UI_GOAL && g_CondorSubMode == CONDOR_MODE_BATTLE) {
        point = &g_CondorCursor;
    }
    CondorMovePoint(pad, point);
}

// Moves a point by a pixel. In the middle of the screen the camera moves instead, until it is at the edge of the map.
// The place of the camera has no sign, so more than 0x8000 is less than 0.
void CondorMovePoint(u32 pad, CondorPoint* point) {
    DVECTOR screen;
    s32 stands; // the camera

    screen.vx = point->x - g_CondorCamX;
    screen.vy = point->y - g_CondorCamY;
    if (pad & PADLup) {
        stands = 0;
        if (screen.vy > CONDOR_SCREEN_MIDDLE_Y) {
            stands = 1;
        } else {
            g_CondorCamY--;
            if (g_CondorCamY > 0x8000) {
                g_CondorCamY = 0;
                stands = 1;
            } else {
                g_CondorBgTrans.vy++;
            }
        }
        if (stands) {
            screen.vy--;
            if (screen.vy < 0) {
                screen.vy = 0;
            }
        }
    }
    if (pad & PADLdown) {
        stands = 0;
        if (screen.vy < CONDOR_SCREEN_MIDDLE_Y) {
            stands = 1;
        } else {
            g_CondorCamY++;
            if (g_CondorCamY > CONDOR_CAM_MAX_Y) {
                g_CondorCamY = CONDOR_CAM_MAX_Y;
                stands = 1;
            } else {
                g_CondorBgTrans.vy--;
            }
        }
        if (stands) {
            screen.vy++;
            if (screen.vy >= CONDOR_SCREEN_MAX_Y) {
                screen.vy = CONDOR_SCREEN_MAX_Y;
            }
        }
    }
    if (pad & PADLleft) {
        stands = 0;
        if (screen.vx > CONDOR_SCREEN_MIDDLE_X) {
            stands = 1;
        } else {
            g_CondorCamX--;
            if (g_CondorCamX > 0x8000) {
                stands = 1;
                g_CondorCamX = 0;
                g_CondorBgTrans.vx &= ~7;
            } else {
                g_CondorBgTrans.vx++;
            }
        }
        if (stands) {
            screen.vx--;
            if (screen.vx < 0) {
                screen.vx = 0;
            }
        }
    }
    if (pad & PADLright) {
        stands = 0;
        if (screen.vx < CONDOR_SCREEN_MIDDLE_X) {
            stands = 1;
        } else {
            g_CondorCamX++;
            if (g_CondorCamX > CONDOR_CAM_MAX_X) {
                stands = 1;
                g_CondorCamX = CONDOR_CAM_MAX_X;
                g_CondorBgTrans.vx &= ~7;
            } else {
                g_CondorBgTrans.vx--;
            }
        }
        if (stands) {
            screen.vx++;
            if (screen.vx >= CONDOR_SCREEN_MAX_X) {
                screen.vx = CONDOR_SCREEN_MAX_X;
            }
        }
    }
    point->x = screen.vx + g_CondorCamX;
    point->y = screen.vy + g_CondorCamY;
}

// Moves the camera alone.
void CondorScroll(u32 pad) {
    if (pad & PADLup) {
        g_CondorCamY--;
        if (g_CondorCamY > 0x8000) {
            g_CondorCamY = 0;
        } else {
            g_CondorBgTrans.vy++;
        }
    }
    if (pad & PADLdown) {
        g_CondorCamY++;
        if (g_CondorCamY > CONDOR_CAM_MAX_Y) {
            g_CondorCamY = CONDOR_CAM_MAX_Y;
        } else {
            g_CondorBgTrans.vy--;
        }
    }
    if (pad & PADLleft) {
        g_CondorCamX--;
        if (g_CondorCamX > 0x8000) {
            g_CondorCamX = 0;
            g_CondorBgTrans.vx &= ~7;
        } else {
            g_CondorBgTrans.vx++;
        }
    }
    if (pad & PADLright) {
        g_CondorCamX++;
        if (g_CondorCamX > CONDOR_CAM_MAX_X) {
            g_CondorCamX = CONDOR_CAM_MAX_X;
            g_CondorBgTrans.vx &= ~7;
        } else {
            g_CondorBgTrans.vx--;
        }
    }
}
