//! PSYQ=3.6 CC1=2.6.3 COMM=true
#include "camera.h"
#include "course_layout.h"
#include "yaw.h"

#if defined(SNOW_SECOND_COURSE) && !defined(RETAIL_JP)
#define SNOW_CRASH_CAMERA SNOW_CAMERA_ALONG_COURSE
#else
#define SNOW_CRASH_CAMERA SNOW_CAMERA_BEHIND_RIDER
#endif
// By the state of the rider.
u8 g_SnowCameraTurns[SNOW_STATE_COUNT] = {
    [SNOW_STATE_IDLE] = SNOW_CAMERA_BEHIND_RIDER,
    [SNOW_STATE_PUSH] = SNOW_CAMERA_BEHIND_RIDER,
    [SNOW_STATE_JUMP] = SNOW_CAMERA_BEHIND_RIDER,
    [SNOW_STATE_JUMP_RIGHT] = SNOW_CAMERA_BEHIND_RIDER,
    [SNOW_STATE_JUMP_LEFT] = SNOW_CAMERA_BEHIND_RIDER,
    [SNOW_STATE_TRICK] = SNOW_CAMERA_BEHIND_RIDER,
    [SNOW_STATE_LANDED] = SNOW_CAMERA_BEHIND_RIDER,
    [SNOW_STATE_TUMBLE_LEFT] = SNOW_CAMERA_BEHIND_RIDER,
    [SNOW_STATE_TUMBLE_RIGHT] = SNOW_CAMERA_BEHIND_RIDER,
    [SNOW_STATE_CRASH] = SNOW_CRASH_CAMERA,
    [SNOW_STATE_FALL] = SNOW_CAMERA_ALONG_COURSE,
#ifndef RETAIL_JP
    [SNOW_STATE_CRASH_BACK] = SNOW_CAMERA_ALONG_COURSE,
    [SNOW_STATE_CRASH_SPIN] = SNOW_CAMERA_ALONG_COURSE,
#endif
    [SNOW_STATE_TURN_LEFT] = SNOW_CAMERA_BEHIND_RIDER,
    [SNOW_STATE_TURN_RIGHT] = SNOW_CAMERA_BEHIND_RIDER,
    [SNOW_STATE_CROUCH] = SNOW_CAMERA_BEHIND_RIDER,
    [SNOW_STATE_SPIN_LEFT] = SNOW_CAMERA_ALONG_COURSE,
    [SNOW_STATE_SPIN_RIGHT] = SNOW_CAMERA_ALONG_COURSE,
};

#ifndef SNOW_SECOND_COURSE
// For every column of a tile the vertex of its last row on the side towards the middle.
s16 g_SnowGoalVerts[6] = {43, 44, 45, 45, 46, 47};
#endif

// Sets the point around which the camera turns: the rider, but at the height of the course, or 64 below a rider who is
// higher up. A point in the middle of the course is worked out as well, which nothing uses.
void SnowCalcCameraTarget(SVECTOR* localPos, SnowTile* tile, SnowWork* work) {
    s16 seg;
    s32 curve;
    s32 baseY;
    SVECTOR* verts;
    s32 startY;
    s32 endY; // in the end the limit below the rider
    s32 angle;
    s32 targetY;

    seg = g_SnowSegment;
    curve = tile->curve;
    baseY = g_SnowCourse->points[seg].y;
    verts = g_SnowTiles[g_SnowCourse->tiles[seg]].verts;

    startY = ((baseY + (baseY + verts[SNOW_ROW - 1].vy)) >> 1) - g_SnowViewOrigin.y;
    {
        s32 lastY = baseY + verts[SNOW_TILE_VERTS - 1].vy;
        s32 firstY = baseY + verts[SNOW_TILE_VERTS - SNOW_ROW].vy;
        endY = ((firstY + lastY) >> 1) - g_SnowViewOrigin.y;
    }

    if (curve != 0) {
        MATRIX* mat = &work->matrix;
        s32 rotAngle = g_SnowCurveAngle;

        work->local.vy = 0;
        work->local.vz = 0;

        SnowYawMatrix(rotAngle, mat);

        if (curve > 0) {
            work->local.vx = curve + tile->verts[SNOW_ROW / 2].vx;
            ApplyMatrixSV(mat, &work->local, &work->local);
            work->local.vx -= curve;
        } else {
            curve = tile->verts[SNOW_ROW / 2].vx - curve;
            work->local.vx = -curve;
            ApplyMatrixSV(mat, &work->local, &work->local);
            work->local.vx += curve + tile->verts[SNOW_ROW / 2].vx;
        }

        angle = g_SnowCurveAngle < 0 ? -g_SnowCurveAngle : g_SnowCurveAngle;
        startY += ((endY - startY) * angle) / tile->curveAngle;
    } else {
        work->local.vx = tile->verts[SNOW_ROW / 2].vx;
        work->local.vz = localPos->vz;
        startY += ((endY - startY) * localPos->vz) / tile->verts[5].pad;
    }

    targetY = startY;
    endY = (g_SnowRider.position.vy >> 12) - g_SnowViewOrigin.y + 64;
    if (targetY > endY) {
        targetY = endY;
    }
    g_SnowCamRig.offset.vy = targetY;
    g_SnowCamRig.offset.vx = (g_SnowRider.position.vx >> 12) - g_SnowViewOrigin.x;
    g_SnowCamRig.offset.vz = (g_SnowRider.position.vz >> 12) - g_SnowViewOrigin.z;
}

// Turns the camera in steps until it is behind the rider, at most 45 degrees off the course. The place and the angles
// are those of g_SnowDefaultCamPreset.
void SnowTurnCamera(SnowWork* work) {
    s32 value;
    s32 offset;
    s16 step;
    s16 speed;
    s32 current;
    SVECTOR* rot;

    if (g_SnowSegment < 0) {
        return;
    }
    rot = &g_SnowCamRig.rot;
    switch (g_SnowCameraTurns[g_SnowRider.state.bytes[0]]) {
    case SNOW_CAMERA_BEHIND_RIDER:
        if (g_SnowRider.speed > 0x80) {
            value = ratan2(-g_SnowRider.velocity.vx, -g_SnowRider.velocity.vz) & 0xFFF;
        } else {
        case SNOW_CAMERA_ALONG_COURSE:
            value = g_SnowTrackYaw;
        }
        offset = (value - g_SnowTrackYaw) & 0xFFF;
        if (offset > 0x400 && offset < 0xC00) {
            value = (value + 0x800) & 0xFFF;
        }
        offset = (value - g_SnowTrackYaw) & 0xFFF;
        if (offset > 0x200 && offset < 0x800) {
            value = g_SnowTrackYaw + 0x200;
        } else if (offset > 0x800 && offset < 0xE00) {
            value = g_SnowTrackYaw - 0x200;
        }
        speed = g_SnowRider.speed >> 4;
        step = (0x800 - value) & 0xFFF;
        // The original most probably sets the offset from the speed twice, and a first limit is lost: the two shifts
        // that widen the speed stay apart only when a branch in between changes the offset (not with an empty branch,
        // dead code, an inline function or nested macros). The bytes do not show the lost limit (an upper one of 0x40
        // matches too), so the known one stands here twice.
        offset = speed < 4 ? 4 : speed;
        offset = speed < 4 ? 4 : speed;
        rot->vy = SnowStepAngle(step, rot->vy, offset);
    }
    if (g_SnowCourse->flags[g_SnowSegment] & SNOW_SEGMENT_FIXED_PITCH) {
        value = SNOW_FIXED_PITCH;
    } else if (g_SnowRider.airborneTicks > 8) {
        value = 0x80;
    } else {
        value = g_SnowTiles[g_SnowCourse->tiles[g_SnowSegment]].slope * 3;
    }
    value += 0x40;
    current = rot->vx;
    value -= current;
    if (value != 0) {
        if (value > 0) {
            rot->vx = current + 4;
        } else {
            rot->vx = current - 4;
        }
    }
    rot->vz = 0;
    RotMatrix(&g_SnowCamRig.rot, &g_SnowCamMat);
    ApplyMatrixSV(&g_SnowCamMat, &g_SnowCamRig.offset, &work->local);
    g_SnowCamMat.t[0] = -work->local.vx;
    g_SnowCamMat.t[1] = 0x80 - work->local.vy;
    g_SnowCamMat.t[2] = 0x140 - work->local.vz;

    work->local.vx = (g_SnowRider.position.vx >> 12) - g_SnowViewOrigin.x;
    work->local.vy = (g_SnowRider.position.vy >> 12) - g_SnowViewOrigin.y;
    work->local.vz = (g_SnowRider.position.vz >> 12) - g_SnowViewOrigin.z;
    SetGeomOffset(0, 0);
    SetGeomScreen(0xA0);
    SetRotMatrix(&g_SnowCamMat);
    SetTransMatrix(&g_SnowCamMat);
    gte_ldv0(&work->local);
    gte_rtps();
    gte_stsxy(&work->words[0].screen);
    // Pull the rider back between the middle of the screen and 64 lines below it.
    value = work->words[0].screen.vy;
    if (value < 0) {
        value = -value;
    } else if (value > 0x40) {
        value = (0x40 - value) * 2;
    } else {
        value = 0;
    }
    g_SnowCamMat.t[1] += value;
}

// The same with the place and the angles of g_SnowCamPreset, for the modes that nothing uses.
void SnowFollowCamera(SnowWork* work, s32 mode) {
    s16 yaw;
    s16 value;
    s16 pitch;
    s16 current;
    s32 angle;
    s32 shift;
    SVECTOR* rot;
    SnowCamRig* preset;

    if (g_SnowSegment < 0) {
        return;
    }
    rot = &g_SnowCamRig.rot;
    preset = &g_SnowCamPreset;
    if (mode == 1) {
        g_SnowCamRig.rot.vy =
            SnowStepAngle((s16)((-g_SnowTrackYaw + g_SnowCamPreset.rot.vy) & 0xFFF), g_SnowCamRig.rot.vy, 0x40);
    } else {
        switch (g_SnowCameraTurns[g_SnowRider.state.bytes[0]]) {
        case SNOW_CAMERA_BEHIND_RIDER:
            if (g_SnowRider.speed > 0x80) {
                yaw = ratan2(-g_SnowRider.velocity.vx, -g_SnowRider.velocity.vz) & 0xFFF;
            } else {
            case SNOW_CAMERA_ALONG_COURSE:
                yaw = g_SnowTrackYaw;
            }
            value = (yaw - g_SnowTrackYaw) & 0xFFF;
            if (value > 0x400 && value < 0xC00) {
                yaw = (yaw + 0x800) & 0xFFF;
            }
            value = (yaw - g_SnowTrackYaw) & 0xFFF;
            if (value > 0x200 && value < 0x800) {
                yaw = g_SnowTrackYaw + 0x200;
            } else if (value > 0x800 && value < 0xE00) {
                yaw = g_SnowTrackYaw - 0x200;
            }
            value = g_SnowRider.speed >> 4;
            if (value < 4) {
                value = 4;
            }
            yaw = (0x800 - yaw) & 0xFFF;
            rot->vy = SnowStepAngle(yaw, rot->vy, value);
        }
    }
    if (g_SnowCourse->flags[g_SnowSegment] & SNOW_SEGMENT_FIXED_PITCH) {
        pitch = SNOW_FIXED_PITCH;
    } else if (g_SnowRider.airborneTicks > 8) {
        pitch = 0x80;
    } else {
        pitch = g_SnowTiles[g_SnowCourse->tiles[g_SnowSegment]].slope * 3;
    }
    pitch += preset->rot.vx;
    if (mode == 1 && (g_SnowButtons & SNOW_PAD_L2)) {
        rot->vx = pitch;
    } else {
        current = rot->vx;
        pitch -= current;
        if (pitch != 0) {
            angle = current;
            if (pitch > 0) {
                angle += 4;
            } else {
                angle -= 4;
            }
            rot->vx = angle;
        }
    }
    rot->vz = preset->rot.vz;
    RotMatrix(&g_SnowCamRig.rot, &work->matrix);
    ApplyMatrixSV(&work->matrix, &g_SnowCamRig.offset, &work->local);
    work->matrix.t[0] = preset->offset.vx - work->local.vx;
    work->matrix.t[1] = preset->offset.vy - work->local.vy;
    work->matrix.t[2] = preset->offset.vz - work->local.vz;

    work->local.vx = (g_SnowRider.position.vx >> 12) - g_SnowViewOrigin.x;
    work->local.vy = (g_SnowRider.position.vy >> 12) - g_SnowViewOrigin.y;
    work->local.vz = (g_SnowRider.position.vz >> 12) - g_SnowViewOrigin.z;
    SetGeomOffset(0, 0);
    SetGeomScreen(0xA0);
    SetRotMatrix(&work->matrix);
    SetTransMatrix(&work->matrix);
    gte_ldv0(&work->local);
    gte_rtps();
    gte_stsxy(&work->words[0].screen);
    // Pull the rider back between the middle of the screen and 64 lines below it.
    shift = work->words[0].screen.vy;
    if ((s16)shift < 0) {
        shift = -shift;
    } else if ((s16)shift > 0x40) {
        shift = (0x40 - shift) * 2;
    } else {
        shift = 0;
    }
    work->matrix.t[1] += (s16)shift;
    g_SnowCamMat = work->matrix;
}

#ifndef SNOW_SECOND_COURSE
// Puts the camera behind the goal, in the column of the course in which the rider is.
void SnowPlaceGoalCamera(SnowWork* work) {
    s16 section = g_SnowCourseGoalSec[g_SnowCourseId];
    s16 column;
    SnowTile* tile;
    SVECTOR* vert;
    s32 yaw = g_SnowSegYaw;
    SnowPoint* origin;

    SnowYawMatrixAt(g_SnowSinCos[yaw & 0xFFF], &work->matrix);
    column = g_SnowPolyIdx >> 1;
    column %= 6;
    column = g_SnowGoalVerts[column];
    tile = &g_SnowTiles[g_SnowSectionTiles[section]];
    vert = &tile->verts[column];
    work->local.vx = vert->vx;
    work->local.vy = vert->vy;
    work->local.vz = vert->vz - 0x80;
    ApplyMatrix(&work->matrix, &work->local, &work->vector);
    origin = &g_SnowSectionOrigins[section];
    g_SnowViewOrigin.x = work->vector.vx + origin->x;
    g_SnowViewOrigin.y = work->vector.vy + origin->y;
    g_SnowViewOrigin.z = work->vector.vz + origin->z;
}
#endif

// Puts the camera at once where the preset says, with the angle from the direction of the segment.
void SnowCalcCameraFixed(SnowWork* work) {
    u16 yaw = g_SnowSegYaw;

    g_SnowCamRig.offset.vx = (g_SnowRider.position.vx >> 12) - g_SnowViewOrigin.x;
    g_SnowCamRig.offset.vy = (g_SnowRider.position.vy >> 12) - g_SnowViewOrigin.y;
    g_SnowCamRig.offset.vz = (g_SnowRider.position.vz >> 12) - g_SnowViewOrigin.z;

    g_SnowCamRig.rot.vx = g_SnowCamPreset.rot.vx;
    g_SnowCamRig.rot.vy = (g_SnowCamPreset.rot.vy - yaw) & 0xFFF;
    g_SnowCamRig.rot.vz = g_SnowCamPreset.rot.vz;

    RotMatrix(&g_SnowCamRig.rot, &work->matrix);
    ApplyMatrixSV(&work->matrix, &g_SnowCamRig.offset, &work->local);

    work->matrix.t[0] = g_SnowCamPreset.offset.vx - work->local.vx;
    work->matrix.t[1] = g_SnowCamPreset.offset.vy - work->local.vy;
    work->matrix.t[2] = g_SnowCamPreset.offset.vz - work->local.vz;

    g_SnowCamMat = work->matrix;
}

#ifdef SNOW_SECOND_COURSE
// Turns the camera around the rider who has reached the goal, closer and lower.
void SnowCalcFinishCamera(SnowWork* work) {
    s16 speed = g_SnowCamPreset.rot.pad; // kept in the spare halfword of the angles

    if (g_SnowCamPreset.rot.pad < 0x40) {
        speed++;
        g_SnowCamPreset.rot.pad = speed;
    }
    g_SnowCamPreset.rot.vy -= speed >> 4;
    if (g_SnowCamPreset.offset.vy > 0x30) {
        g_SnowCamPreset.offset.vy--;
    }
    if (g_SnowCamPreset.offset.vz > 0x100) {
        g_SnowCamPreset.offset.vz--;
    }
    SnowCalcCameraFixed(work);
}
#else
// Turns the camera, which stays where it is, to the rider.
void SnowUpdateCamLookAt(SnowWork* work) {
    s32 dx;
    s32 dz;
    s32 dist;

    dx = (g_SnowRider.position.vx >> 12) - g_SnowViewOrigin.x;
    dz = (g_SnowRider.position.vz >> 12) - g_SnowViewOrigin.z;
    dist = SquareRoot0(dx * dx + dz * dz);

    work->local.vx = ratan2((g_SnowRider.position.vy >> 12) - g_SnowViewOrigin.y, dist);
    work->local.vy = -ratan2(dx, dz);
    work->local.vz = 0;

    RotMatrix(&work->local, &work->matrix);
    work->matrix.t[0] = 0;
    work->matrix.t[1] = 0x60;
    work->matrix.t[2] = 0;
    g_SnowCamMat = work->matrix;
}
#endif
