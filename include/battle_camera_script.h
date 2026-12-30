#ifndef BATTLE_CAMERA_SCRIPT_H
#define BATTLE_CAMERA_SCRIPT_H

// Bytecode for the battle camera. Both interpreters read signed coordinates low byte first.
// A move schedules a callback. HOLD keeps the script at WAIT while the callback advances.
#define CAM_S16(value) ((value) & 0xFF), (((value) >> 8) & 0xFF)
#define CAM_XYZ(x, y, z) CAM_S16(x), CAM_S16(y), CAM_S16(z)
#define CAM_POS_HOLD(frames) CAM_POS_SET_WAIT, (frames), CAM_POS_WAIT
#define CAM_TARGET_HOLD(frames) CAM_TARGET_SET_WAIT, (frames), CAM_TARGET_WAIT

#endif
