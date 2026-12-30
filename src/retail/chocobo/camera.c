//! PSYQ=4.0 CC1=2.7.2 UNROLL=true FORCE_ADDR=true
//! JP: PSYQ=3.3 CC1=2.7.2 UNROLL=true FORCE_ADDR=true

#include <game.h>
#include <libgte.h>
#include <inline_c.h>
#include "chocobo_retail.h"

static inline void SmoothGround(s32 y) { g_ChocoboCameraGround = (g_ChocoboCameraGround * 7 + y) / 8; }

// Moves the camera anchor, the seventh racer, along the course behind the focus racer. It starts the
// animations of the props and the sounds of the course that it passes.
void ChocoboUpdateCameraAnchor(s32 followSpeed) {
    VECTOR edge;
    VECTOR rel;
    VECTOR normal;
    VECTOR dir;
    VECTOR next;
    Chocobo* c = &g_ChocoboRacers[NUM_CHOCOBO];
    ChocoboTrackSegment* seg;
    // The registers show one variable each for the index and the height, and for the segment and the distance.
    s32 i;
    s32 last;
    s32 id;
    s32 trigger;
    s16 nextId;

    seg = &g_ChocoboSegments[c->nextSegment];
    TEST_SEGMENT_EDGE(edge, rel, seg, c);
    if (edge.vy >= 0) {
        c->stuckTime = 0;
        last = c->segment + 60;
        for (i = c->segment; i < last; i++) {
            id = (i + g_ChocoboSegCount) % g_ChocoboSegCount;
            seg = &g_ChocoboSegments[id];
            TEST_SEGMENT_EDGE(edge, rel, seg, c);
            if (edge.vy < 0) {
                break;
            }
        }
        nextId = id + g_ChocoboSegCount;
        nextId %= g_ChocoboSegCount;
        c->segment = c->nextSegment;
        c->nextSegment = nextId;
        FindWayPoints(c, &next);
        SET_DIRECTION(dir, next, c);
        c->targetHeading.vy = ChocoboCalcAngle(dir.vx, dir.vz);
        trigger = g_ChocoboSegments[c->segment].p1.pad;
        if (trigger) {
            ChocoboStartProp(trigger);
        }
        if (g_ChocoboPlayerRacing && (trigger = g_ChocoboSegments[c->segment].p0.pad)) {
            trigger--;
            g_AkaoCmd.opcode = TRACK_PART(ChocoboTrackSound, sounds)[trigger].opcode;
            g_AkaoCmd.params[0] = TRACK_PART(ChocoboTrackSound, sounds)[trigger].params[0];
            g_AkaoCmd.params[1] = TRACK_PART(ChocoboTrackSound, sounds)[trigger].params[1];
            g_AkaoCmd.params[2] = TRACK_PART(ChocoboTrackSound, sounds)[trigger].params[2];
            g_AkaoCmd.params[3] = TRACK_PART(ChocoboTrackSound, sounds)[trigger].params[3];
            g_AkaoCmd.params[4] = TRACK_PART(ChocoboTrackSound, sounds)[trigger].params[4];
            g_AkaoCmd.params[5] = TRACK_PART(ChocoboTrackSound, sounds)[trigger].params[5];
            AkaoExec();
        }
    }
    TURN_RACER(c, 8);
    MOVE_RACER(c, c->speed);
    GET_SEGMENT_NORMAL(normal, edge, rel, c);
    if (normal.vy) {
        i = CHOCOBO_PLANE_HEIGHT(c, g_ChocoboRacers[g_ChocoboFocusRacer].segment, normal);
        SmoothGround(i);
        i = CHOCOBO_PLANE_HEIGHT(c, c->segment, normal);
    } else {
        i = c->pos.vy;
    }
    c->pos.vy = (c->smoothPos.vy + i) / 2;
    c->smoothPos.vy = c->pos.vy;
    if (followSpeed && g_ChocoboRaceStarted) {
        id = g_ChocoboRacers[g_ChocoboFocusRacer].segment - c->segment;
        c->speed = g_ChocoboRacers[g_ChocoboFocusRacer].speed;
        if (!g_ChocoboRacers[g_ChocoboFocusRacer].finished) {
            if (id <= 0) {
                c->speed = 0;
            } else if (id > 2) {
                c->speed += id * 150;
            }
        }
    }
}

// Starts a placed camera. A racing player always has the camera behind his bird, the event is only noted.
void ChocoboQueueEvent(s16 id, s16 racer) {
    if (g_ChocoboPlayerRacing == -1) {
        g_ChocoboEvent.type = CAMERA_CHASE;
        g_ChocoboQueuedRacer = racer;
        g_ChocoboQueuedEvent = id;
        return;
    }
    g_ChocoboEventPending = -1;
    if (id != -1) {
        g_ChocoboFocusRacer = racer;
        g_ChocoboEventRacer = racer;
        g_ChocoboEvent = TRACK_PART(ChocoboTrackEvent, events)[id - 1];
    }
}

const VECTOR g_ChocoboCameraUp = {0, 0x1000, 0, 0};

// The matrix of a camera at the eye that looks at the point. The vector up ends as the y axis of the screen,
// which points down.
void ChocoboLookAt(MATRIX* m, SVECTOR* eye, SVECTOR* at) {
    VECTOR dir;
    VECTOR side;
    VECTOR fwd;
    VECTOR up = g_ChocoboCameraUp;

    dir.vx = at->vx - eye->vx;
    dir.vy = at->vy - eye->vy;
    dir.vz = at->vz - eye->vz;
    VectorNormal(&dir, &fwd);
    OuterProduct12(&fwd, &up, &dir);
    VectorNormal(&dir, &side);
    OuterProduct12(&fwd, &side, &dir);
    VectorNormal(&dir, &up);
    m->m[0][0] = side.vx;
    m->m[0][1] = side.vy;
    m->m[0][2] = side.vz;
    m->m[1][0] = up.vx;
    m->m[1][1] = up.vy;
    m->m[1][2] = up.vz;
    m->m[2][0] = fwd.vx;
    m->m[2][1] = fwd.vy;
    m->m[2][2] = fwd.vz;
    ApplyMatrix(m, eye, &dir);
    m->t[0] = -dir.vx;
    m->t[1] = -dir.vy;
    m->t[2] = -dir.vz;
}

// Puts the anchor at the start of a new ride or at a new focus racer, and turns to the winner at the finish.
void ChocoboUpdateEvent(void) {
    s32 speed;

    if (g_ChocoboEvent.type == CAMERA_RIDE) {
        switch (g_ChocoboEvent.speedMode) {
        case CAMERA_SPEED_0:
            speed = 0;
            break;
        case CAMERA_SPEED_HALF:
            speed = g_ChocoboRacers[g_ChocoboFocusRacer].speed / 2;
            break;
        case CAMERA_SPEED_SAME:
            speed = g_ChocoboRacers[g_ChocoboFocusRacer].speed;
            break;
        case CAMERA_SPEED_DOUBLE:
            speed = g_ChocoboRacers[g_ChocoboFocusRacer].speed * 2;
            break;
        }
        if (g_ChocoboEventPending) {
            ChocoboFollowRacerFrom(g_ChocoboFocusRacer, speed, g_ChocoboEvent.eye.pad);
            g_ChocoboEventPending = 0;
        }
    } else {
        ChocoboFollowRacer(g_ChocoboFocusRacer);
    }
    if ((g_ChocoboFinishTime && !g_ChocoboPlayerRacing) || (g_ChocoboPlayerRacing && g_ChocoboRacers[0].finished)) {
        g_ChocoboEvent.type = CAMERA_FINISH;
#ifndef RETAIL_JP
        g_ChocoboSnapCamera = -1;
#endif
        g_ChocoboFocusRacer = g_ChocoboFinishCameraRacer;
    }
}

// The seventh racer carries the camera.
#define ANCHOR g_ChocoboRacers[NUM_CHOCOBO]
#define FOCUS g_ChocoboRacers[g_ChocoboFocusRacer]
#define CHASE g_ChocoboChaseCameras[g_ChocoboChaseCamera]

#define COPY_POSITION(to, from)                                                                                        \
    {                                                                                                                  \
        SVECTOR* d = &(to);                                                                                            \
        SVECTOR* s = &(from);                                                                                          \
        d->vx = s->vx;                                                                                                 \
        d->vy = s->vy;                                                                                                 \
        d->vz = s->vz;                                                                                                 \
    }

// Chooses the eye and the target of the camera, and the part of the course to draw.
void ChocoboUpdateCameraAndEvents(void) {
    ChocoboUpdateEvent();
    switch (g_ChocoboEvent.type) {
    case CAMERA_CHASE:
    case CAMERA_CHASE_2:
    default: {
        s32 n = g_ChocoboSegCount - 10;

        g_ChocoboFirstVisibleSegment = (ANCHOR.segment + n) % g_ChocoboSegCount;
        g_ChocoboLastVisibleSegment =
            (g_ChocoboFirstVisibleSegment + g_ChocoboSegments[ANCHOR.segment].visibleCount) % g_ChocoboSegCount;
        g_ChocoboEyeGoal.vy = CHASE.eyeHeight + g_ChocoboCameraGround;
        g_ChocoboEyeGoal.vx =
            (g_ChocoboEyeGoal.vx + ANCHOR.pos.vx - (rsin(ANCHOR.heading.vy) >> CHASE.distanceShift)) / 2;
        g_ChocoboEyeGoal.vz =
            (g_ChocoboEyeGoal.vz + ANCHOR.pos.vz - (-rcos(ANCHOR.heading.vy) >> CHASE.distanceShift)) / 2;
        g_ChocoboTargetGoal.vy = (g_ChocoboTargetGoal.vy * 3 + FOCUS.pos.vy + CHASE.targetHeight) / 4;
        g_ChocoboTargetGoal.vx = (FOCUS.pos.vx * 7 + ANCHOR.pos.vx) / 8;
        g_ChocoboTargetGoal.vz = (FOCUS.pos.vz * 7 + ANCHOR.pos.vz) / 8;
        break;
    }
    case CAMERA_FIXED:
        g_ChocoboEyeGoal = g_ChocoboEvent.eye;
        if (g_ChocoboEvent.speedMode) {
            s32 n = g_ChocoboSegCount - 60;

            g_ChocoboFirstVisibleSegment = (FOCUS.segment + n) % g_ChocoboSegCount;
            g_ChocoboLastVisibleSegment = (g_ChocoboFirstVisibleSegment + 120) % g_ChocoboSegCount;
            COPY_POSITION(g_ChocoboTargetGoal, FOCUS.pos);
        } else {
            g_ChocoboTargetGoal = g_ChocoboEvent.target;
            g_ChocoboFirstVisibleSegment = g_ChocoboEvent.eye.pad;
            g_ChocoboLastVisibleSegment = g_ChocoboEvent.target.pad;
        }
        break;
    case CAMERA_RIDE: {
        s32 segment = ANCHOR.segment;

        if (FOCUS.segment < segment) {
            s32 n = g_ChocoboSegCount - 100;

            g_ChocoboFirstVisibleSegment = (FOCUS.segment + n) % g_ChocoboSegCount;
            g_ChocoboLastVisibleSegment = segment + 10;
        } else {
            s32 n = g_ChocoboSegCount + 100;

            g_ChocoboFirstVisibleSegment = segment - 15;
            g_ChocoboLastVisibleSegment = (FOCUS.segment + n) % g_ChocoboSegCount;
        }
        g_ChocoboEyeGoal.vy = ANCHOR.pos.vy + g_ChocoboEvent.height;
        g_ChocoboEyeGoal.vx = ANCHOR.pos.vx - (rsin(ANCHOR.heading.vy) >> CHASE.distanceShift);
        g_ChocoboEyeGoal.vz = ANCHOR.pos.vz - (-rcos(ANCHOR.heading.vy) >> CHASE.distanceShift);
        g_ChocoboTargetGoal.vx = (FOCUS.pos.vx + ANCHOR.pos.vx) / 2;
        g_ChocoboTargetGoal.vy = (FOCUS.pos.vy + ANCHOR.pos.vy) / 2 + 200;
        g_ChocoboTargetGoal.vz = (FOCUS.pos.vz + ANCHOR.pos.vz) / 2;
        break;
    }
    case CAMERA_ORBIT: {
        s32 n = g_ChocoboSegCount - 60;

        g_ChocoboFirstVisibleSegment = (FOCUS.segment + n) % g_ChocoboSegCount;
        g_ChocoboLastVisibleSegment = (g_ChocoboFirstVisibleSegment + 120) % g_ChocoboSegCount;
        COPY_POSITION(g_ChocoboEyeGoal, FOCUS.pos);
        // eye.vy is the height offset. eye.vx divides the up and down movement, eye.vz and eye.pad the circle.
        g_ChocoboEyeGoal.vy += g_ChocoboEvent.eye.vy + rcos(g_ChocoboFrame * 16) / g_ChocoboEvent.eye.vx;
        g_ChocoboEyeGoal.vx -= rcos(g_ChocoboFrame * 16) / g_ChocoboEvent.eye.vz;
        g_ChocoboEyeGoal.vz -= rsin(g_ChocoboFrame * 16) / g_ChocoboEvent.eye.pad;
        COPY_POSITION(g_ChocoboTargetGoal, FOCUS.pos);
        break;
    }
    case CAMERA_FINISH: {
        // The original loads the address of the first position before that of g_ChocoboFocusRacer. FOCUS.pos has the
        // same instructions with the two registers exchanged, in every order of the statements and with inline helpers.
        Chocobo* racers = (Chocobo*)&g_ChocoboRacers[0].pos;

        g_ChocoboLastVisibleSegment = 70;
        COPY_POSITION(g_ChocoboEyeGoal, *(SVECTOR*)&racers[g_ChocoboFocusRacer]);
        g_ChocoboFirstVisibleSegment = g_ChocoboSegCount - 20;
        g_ChocoboEyeGoal.vy += 800;
        g_ChocoboEyeGoal.vx -= rcos(g_ChocoboFrame * 16) / 6;
        g_ChocoboEyeGoal.vz -= rsin(g_ChocoboFrame * 16) / 6;
        COPY_POSITION(g_ChocoboTargetGoal, *(SVECTOR*)&racers[g_ChocoboFocusRacer]);
        g_ChocoboTargetGoal.vy += 200;
        break;
    }
    }
    ChocoboUpdateCamera();
}

const VECTOR g_ChocoboCameraOrigin = {0, 0, 0, 0};
const SVECTOR g_ChocoboCameraRotation = {0, 0, 0, 0};

// Sets the matrices for the eye and the target; later releases move them smoothly.
void ChocoboUpdateCamera(void) {
    VECTOR pos = g_ChocoboCameraOrigin;
    MATRIX m;
    SVECTOR rot = g_ChocoboCameraRotation;
    s32 flag;
#ifdef RETAIL_JP
    ChocoboLookAt(&m, &g_ChocoboEyeGoal, &g_ChocoboTargetGoal);
#else

    if (g_ChocoboSnapCamera) {
        g_ChocoboEye = g_ChocoboEyeGoal;
        g_ChocoboTarget = g_ChocoboTargetGoal;
        g_ChocoboSnapCamera = 0;
    }
    g_ChocoboTarget.vx = (g_ChocoboTarget.vx * 3 + g_ChocoboTargetGoal.vx) / 4;
    g_ChocoboTarget.vy = (g_ChocoboTarget.vy * 7 + g_ChocoboTargetGoal.vy) / 8;
    g_ChocoboTarget.vz = (g_ChocoboTarget.vz * 3 + g_ChocoboTargetGoal.vz) / 4;
    g_ChocoboEye.vx = (g_ChocoboEye.vx * 3 + g_ChocoboEyeGoal.vx) / 4;
    g_ChocoboEye.vy = (g_ChocoboEye.vy * 7 + g_ChocoboEyeGoal.vy) / 8;
    g_ChocoboEye.vz = (g_ChocoboEye.vz * 3 + g_ChocoboEyeGoal.vz) / 4;
    ChocoboLookAt(&m, &g_ChocoboEye, &g_ChocoboTarget);
#endif
    RotMatrixYXZ(&rot, &g_ChocoboWorldMatrix);
    TransMatrix(&g_ChocoboWorldMatrix, &pos);
    MulMatrix2(&m, &g_ChocoboWorldMatrix);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    // The cast reads a wrong vector, but the origin is all zeros.
    RotTrans((SVECTOR*)&pos, (VECTOR*)g_ChocoboWorldMatrix.t, &flag);
    SetRotMatrix(&g_ChocoboWorldMatrix);
    SetTransMatrix(&g_ChocoboWorldMatrix);
}

// Added to the number of a prop whose animation runs backwards.
#define PROP_BACKWARDS 0x80

// Starts the animation of a prop. Unlike the member prop of a segment, this number is counted from 0.
void ChocoboStartProp(s16 prop) {
    if (prop > PROP_BACKWARDS) {
        TRACK_PART(ChocoboTrackProp, props)[prop - PROP_BACKWARDS].step = -1;
    } else {
        TRACK_PART(ChocoboTrackProp, props)[prop].step = 1;
    }
}

// The direction of a unit vector; x and y are in 4096ths.
inline s16 ChocoboCalcAngle(s16 x, s16 y) {
    u16 i;

    if (x >= 0x1000) {
        return 0x400;
    }
    if (x <= -0x1000) {
        return 0xC00;
    }
    i = (x + 0x1000) & 0x1FFF;
    if (y > 0) {
        return (g_ChocoboRacerData.acos[i] + 0x400) & 0xFFF;
    }
    return (g_ChocoboRacerData.acos[0x2000 - i] + 0xC00) & 0xFFF;
}

s16 ChocoboCalcAngleToPoint(SVECTOR* from, SVECTOR* to) {
    VECTOR dir;

    dir.vx = to->vx - from->vx;
    dir.vy = to->vy - from->vy;
    dir.vz = to->vz - from->vz;
    VectorNormal(&dir, &dir);
    return ChocoboCalcAngle(dir.vx, dir.vz);
}
