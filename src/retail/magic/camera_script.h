#ifndef RETAIL_MAGIC_CAMERA_SCRIPT_H
#define RETAIL_MAGIC_CAMERA_SCRIPT_H

// The commands that no script of the demo uses; its interpreter knows them up to EASE_TO. As in script.c,
// CAM_FIXED_EASE and CAM_NO_PROJECTION choose the variant of the interpreter. A duration may be CAM_VAR(n).
#include <magic/magic_private.h>

#define CAM_DOLLY_TO(path, frames, x, y, z) (path) | CAM_OP_DOLLY_TO, frames, x, y, z
#define CAM_ACCEL_TO(path, frames, x, y, z) (path) | CAM_OP_ACCEL_TO, frames, x, y, z
#ifdef CAM_FIXED_EASE
#define CAM_EASE_TO(path, frames, x, y, z) (path) | CAM_OP_EASE_TO, frames, x, y, z
#else
#define CAM_EASE_TO(path, frames, ease, x, y, z) (path) | CAM_OP_EASE_TO, frames, ease, x, y, z
#endif
#ifdef CAM_NO_PROJECTION
#define CAM_OP_RELEASE 8
#else
#define CAM_OP_PROJECTION 8
#define CAM_OP_RELEASE 9
#define CAM_PROJECTION(path, distance) (path) | CAM_OP_PROJECTION, distance
#endif
#define CAM_RELEASE(path, frames) (path) | CAM_OP_RELEASE, frames

#endif
