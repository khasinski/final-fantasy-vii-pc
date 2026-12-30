//! PSYQ=3.3 CC1=2.6.3
#include "world_actor.h"
#include "world_camera.h"
#include "world_light.h"
#include "world_math.h"
#include "world_model.h"
#include "world_movement.h"
#include "world_render.h"
#include "world_script.h"
#include "world_sound.h"
#include "world_state.h"
#include "world_stream.h"
#include "world_terrain.h"
#include "world_ui.h"

#define NO_DIRECTION -1

#define IS_NEW(button) ((buttons & (button)) && !(g_WorldLastButtons & (button)))

#define MODELS_WITH_MENU (CHARACTER_MASK | 1 << MODEL_BUGGY)

// The reason must be the same one for which the controls were turned off, unless it was INPUT_OFF_CHOCOBO
void WorldSetInputOn(s32 on, s32 reason) {
    VECTOR position;

    if (on) {
        if (reason == g_WorldInputReason || g_WorldInputReason == INPUT_OFF_CHOCOBO) {
            g_WorldInputOn = 1;
            WorldGetPosFromPcEntity(&position);
            WorldCameraFollow(&position, reason != INPUT_OFF_SCRIPT || g_WorldInputReason == INPUT_OFF_CHOCOBO);
        }
    } else {
        g_WorldInputOn = 0;
        g_WorldInputReason = reason;
    }
}

s32 WorldIsInputOn(void) { return g_WorldInputOn; }

// Moves the player, turns the camera and opens the menu as the buttons say
void WorldHandleButtons(void) {
    MATRIX m;
    SVECTOR move;
    SVECTOR angle;
    VECTOR moved;
    VECTOR position;
    s32 flag;
    s32 moveX;
    s32 moveZ;
    u32 buttons;
    s32 speed;
    s32 model;
    s32 strafe;
    s32 roll;
    s32 pitch;
    s32 turn;
    s32 slow;
    s32 slowMap;
    s32 amount;
    s32 thrust;
    s32 shoulder;
    s32 moving;
    s32 shift;

    moveX = moveZ = 0;
    WorldSetPcEntityAsActiveEntity();
    model = WorldGetModelIdFromPcEntity();
    if (g_WorldInputOn) {
        if (g_WorldInputDelay <= 0 && WorldPlayerIsReady()) {
            buttons = InputReadPads();
            if (g_WorldCameraView != VIEW_BEHIND && g_WorldCameraView != VIEW_AIRSHIP &&
                g_WorldMapId != WORLD_MAP_SNOW && (buttons & (PAD_L1 | PAD_R1))) {
                WorldSetCamView(VIEW_BEHIND);
            }
            if (model == MODEL_TINY_BRONCO && (buttons & PAD_CROSS)) {
                buttons &= ~PAD_ARROWS;
            }
            if (WorldIsPcEntityModelInMask(MODEL_SUBMARINE_MASK) && g_WorldCameraView == VIEW_BEHIND &&
                g_WorldMapId != WORLD_MAP_UNDERWATER && (buttons & PAD_CIRCLE)) {
                buttons &= ~PAD_DOWN;
            }
            if (WorldIsPlayerOnChocobo()) {
                speed = g_WorldFrameSteps * 60;
            } else {
                switch (model) {
                case MODEL_HIGHWIND:
                    speed = g_WorldFrameSteps * 120;
                    break;
                case MODEL_TINY_BRONCO:
                    speed = g_WorldFrameSteps * 60;
                    break;
                case MODEL_BUGGY:
                    speed = g_WorldFrameSteps * 45;
                    break;
                default:
                    speed = g_WorldFrameSteps * 30;
                    break;
                }
            }
            if ((IS_NEW(PAD_L2) || IS_NEW(PAD_R2)) && g_WorldCameraView != VIEW_AIRSHIP &&
                !g_WorldCameraTransitionPitch && g_WorldMapId != WORLD_MAP_UNDERWATER &&
                g_WorldMapId != WORLD_MAP_SNOW) {
                WorldSetCamView(g_WorldCameraView == VIEW_HIGH ? VIEW_BEHIND : VIEW_HIGH);
                g_WorldScreenTargetShift = g_WorldCameraView == VIEW_HIGH ? 120 : 160;
            }
            if (WorldIsPcEntityModelInMask(MODEL_SUBMARINE_MASK) && g_WorldCameraView == VIEW_BEHIND &&
                g_WorldMapId != WORLD_MAP_UNDERWATER && (buttons & PAD_CIRCLE)) {
                buttons |= PAD_UP;
            }
            g_WorldDirection = NO_DIRECTION;
            if (buttons & PAD_LEFT) {
                moveX = -speed;
                g_WorldDirection = -FULL_TURN / 4;
            }
            if (buttons & PAD_RIGHT) {
                moveX = speed;
                g_WorldDirection = FULL_TURN / 4;
            }
            if (buttons & PAD_UP) {
                if (g_WorldDirection == NO_DIRECTION) {
                    moveZ = -speed;
                    g_WorldDirection = HALF_TURN;
                } else {
                    moveZ = -(speed * 3) >> 2;
                    g_WorldDirection += g_WorldDirection >> 1;
                    moveX = (moveX * 3) >> 2;
                }
            }
            if (buttons & PAD_DOWN) {
                if (g_WorldDirection == NO_DIRECTION) {
                    moveZ = speed;
                    g_WorldDirection = 0;
                } else {
                    moveZ = (speed * 3) >> 2;
                    g_WorldDirection -= g_WorldDirection >> 1;
                    moveX = (moveX * 3) >> 2;
                }
            }
            strafe = 0;
            if (g_WorldCameraView == VIEW_BEHIND || g_WorldCameraView == VIEW_AIRSHIP ||
                g_WorldMapId == WORLD_MAP_SNOW) {
                if (g_WorldCameraView == VIEW_AIRSHIP) {
                    strafe = 0;
                    if (buttons & PAD_SQUARE) {
                        strafe = 1;
                    }
                }
                if (g_WorldMapId == WORLD_MAP_SNOW) {
                    g_WorldCameraTargetAngle += WorldSnowUpdate(buttons & PAD_ARROWS, IS_NEW(PAD_CIRCLE));
                } else if (!strafe) {
                    // The bits of PAD_L1 and PAD_LEFT, then of PAD_R1 and PAD_RIGHT. Left and right change places
                    // on the way back
                    shoulder = buttons >> 2;
                    shoulder &= 1;
                    turn = (g_WorldCameraView == VIEW_BEHIND && g_WorldMapId != WORLD_MAP_UNDERWATER &&
                                    (buttons & PAD_DOWN)
                                ? buttons >> 13
                                : buttons >> 15);
                    turn &= 1;
                    turn += shoulder;
                    if (turn) {
                        amount = (g_WorldFrameSteps << 3) * turn;
                        slow = 0;
                        slowMap = WORLD_MAP_UNDERWATER;
                        if (g_WorldMapId == slowMap && !(buttons & PAD_L1)) {
                            slow = 1;
                        }
                        if (buttons & (PAD_UP | PAD_DOWN)) {
                            g_WorldCameraTargetAngle -= amount >> slow;
                        } else {
                            g_WorldCameraTargetAngle -= (amount * 2) >> slow;
                        }
                    }
                    shoulder = buttons >> 3;
                    shoulder &= 1;
                    turn = (g_WorldCameraView == VIEW_BEHIND && g_WorldMapId != WORLD_MAP_UNDERWATER &&
                                    (buttons & PAD_DOWN)
                                ? buttons >> 15
                                : buttons >> 13);
                    turn &= 1;
                    turn += shoulder;
                    if (turn) {
                        amount = (g_WorldFrameSteps << 3) * turn;
                        slow = 0;
                        slowMap = WORLD_MAP_UNDERWATER;
                        if (g_WorldMapId == slowMap && !(buttons & PAD_R1)) {
                            slow = 1;
                        }
                        if (buttons & (PAD_UP | PAD_DOWN)) {
                            g_WorldCameraTargetAngle += amount >> slow;
                        } else {
                            g_WorldCameraTargetAngle += (amount * 2) >> slow;
                        }
                    }
                }
                if (g_WorldCameraTargetAngle < 0) {
                    g_WorldCameraTargetAngle += FULL_TURN;
                } else if (g_WorldCameraTargetAngle >= FULL_TURN) {
                    g_WorldCameraTargetAngle -= FULL_TURN;
                }
                roll = 0;
                if (buttons & PAD_LEFT) {
                    roll = 0x80;
                } else if (buttons & PAD_RIGHT) {
                    roll = -0x80;
                }
                if (g_WorldCameraView == VIEW_AIRSHIP || g_WorldMapId == WORLD_MAP_UNDERWATER) {
                    thrust = (strafe ? buttons & PAD_ARROWS : buttons & PAD_CIRCLE) ? speed : 0;
                    g_WorldFlightSpeed =
                        g_WorldMapId == WORLD_MAP_UNDERWATER ? thrust : (g_WorldFlightSpeed * 3 + thrust) >> 2;
                    if (strafe) {
                        if (buttons & PAD_LEFT) {
                            moveX = -g_WorldFlightSpeed;
                        } else if (buttons & PAD_RIGHT) {
                            moveX = g_WorldFlightSpeed;
                        } else {
                            moveX = 0;
                        }
                        if (buttons & PAD_UP) {
                            moveZ = -g_WorldFlightSpeed;
                        } else if (buttons & PAD_DOWN) {
                            moveZ = g_WorldFlightSpeed;
                        } else {
                            moveZ = 0;
                        }
                    } else {
                        moveX = 0;
                        moveZ = -g_WorldFlightSpeed;
                    }
                    if (!(buttons & PAD_CIRCLE)) {
                        roll = 0;
                    }
                } else if (g_WorldDirection != NO_DIRECTION) {
                    WorldSetActiveEntityDirection(g_WorldDirection - g_WorldCameraTargetAngle);
                }
                move.vx = moveX;
                move.vy = 0;
                move.vz = moveZ;
                angle.vx = angle.vz = 0;
                angle.vy = -g_WorldCameraTargetAngle;
                RotMatrix(&angle, &m);
                position.vx = position.vy = position.vz = 0;
                TransMatrix(&m, &position);
                SetRotMatrix(&m);
                SetTransMatrix(&m);
                RotTrans(&move, &moved, &flag);
                moveX = moved.vx;
                moveZ = moved.vz;
                pitch = 0;
                if (g_WorldCameraView == VIEW_AIRSHIP && !strafe) {
                    WorldGetPosFromPcEntity(&position);
                    if (((buttons & PAD_UP) && position.vy > 500 && g_WorldCanRise &&
                         WorldGetPcEntityTerrainId() != TERRAIN_CRATER) ||
                        position.vy > g_WorldFlightCeiling) {
                        pitch = 10;
                        WorldAddToActiveEntityY(-(g_WorldFrameSteps * 50));
                    } else if ((buttons & PAD_DOWN) && position.vy < g_WorldFlightCeiling - g_WorldFrameSteps * 50) {
                        WorldAddToActiveEntityY(g_WorldFrameSteps * 50);
                        pitch = -10;
                    }
                }
                if (g_WorldMapId == WORLD_MAP_UNDERWATER) {
                    WorldGetPosFromPcEntity(&position);
                    if ((buttons & PAD_UP) && position.vy > -5000 && g_WorldCanRise) {
                        pitch = 10;
                        WorldAddToActiveEntityY(-(g_WorldFrameSteps * 30));
                    }
                    if ((buttons & PAD_DOWN) && position.vy < SEA_LEVEL) {
                        pitch = -10;
                        WorldAddToActiveEntityY(g_WorldFrameSteps * 30);
                    }
                }
                if (g_WorldCameraView == VIEW_AIRSHIP) {
                    moving = 0;
                    if ((WorldActorIsMoving() && ABS(g_WorldCameraRoll) >= 16) || roll != 0) {
                        moving = 1;
                    }
                    shift = (moving << 1 | (g_WorldFrameSteps == 1 ? 1 : 0)) + 3;
                    g_WorldPitch = (g_WorldPitch * 3 + pitch) >> 2;
                    g_WorldCameraRoll = (((1 << shift) - 1) * g_WorldCameraRoll + roll + (1 << (shift - 1))) >> shift;
                    WorldPlayerSetTilt(g_WorldPitch + 4, g_WorldCameraRoll << 2, (-g_WorldCameraRoll) << 1);
                }
                if (roll == 0 && ABS(g_WorldCameraRoll) < 5) {
                    g_WorldCameraRoll = 0;
                }
                if (g_WorldMapId != WORLD_MAP_SNOW) {
                    if (g_WorldDirection != NO_DIRECTION) {
                        g_WorldDirection += HALF_TURN;
                        if (g_WorldDirection > HALF_TURN) {
                            g_WorldDirection -= FULL_TURN;
                        }
                        if (!(buttons & PAD_DOWN)) {
                            g_WorldDirection >>= 1;
                        }
                        g_WorldPlayerDirection = g_WorldDirection;
                    } else {
                        g_WorldDirection = g_WorldPlayerDirection;
                    }
                    WorldSetActiveEntityDirection(
                        HALF_TURN - g_WorldCameraTargetAngle +
                        (g_WorldCameraView == VIEW_BEHIND && g_WorldMapId != WORLD_MAP_UNDERWATER ? g_WorldDirection
                                                                                                  : 0));
                }
            } else {
                g_WorldCameraRoll >>= 1;
                if (g_WorldDirection != NO_DIRECTION) {
                    WorldSetActiveEntityDirection(g_WorldDirection);
                }
            }
            if (model == MODEL_BUGGY) {
                if (buttons & PAD_ARROWS) {
                    if (!(g_WorldLastButtons & PAD_ARROWS)) {
                        WorldSlideSoundPitch(8, 0x20);
                    }
                } else if (g_WorldLastButtons & PAD_ARROWS) {
                    WorldSlideSoundPitch(8, 0);
                }
            }
            if (WorldIsPcEntityModelInMask(MODEL_SUBMARINE_MASK) && IS_NEW(PAD_CROSS)) {
                if (g_WorldMapId == WORLD_MAP_UNDERWATER && WorldGetPcEntityTerrainId() == TERRAIN_SEA) {
                    WorldSubmarineFloatToPlanet();
                } else if (WorldGetPcEntityTerrainId() == TERRAIN_SEA) {
                    WorldSubmarineSubmergeUnderwater();
                }
            }
            if (IS_NEW(PAD_START) || IS_NEW(PAD_SELECT)) {
                if (g_WorldMapId == WORLD_MAP_OVERWORLD) {
                    WorldUiMapSetMode((WorldUiMapGetMode() + 1) % (UI_MAP_OFF + 1));
                } else {
                    WorldUiMapSetMode(WorldUiMapGetMode() == UI_MAP_SMALL ? UI_MAP_OFF : UI_MAP_SMALL);
                }
            }
            if (IS_NEW(PAD_TRIANGLE) && g_WorldState == WORLD_STATE_RUNNING) {
                if (model == MODEL_HIGHWIND) {
                    WorldStartEvent(EVENT_HIGHWIND_INSIDE);
                } else if (WorldIsPcEntityModelInMask(MODELS_WITH_MENU) &&
                           WorldGetPcEntityTerrainId() != TERRAIN_ROPE_BRIDGE) {
                    WorldSetFadeOut(16, FADE_BLACK);
                    WorldSetInputOn(0, INPUT_OFF_MENU);
                    g_WorldState = WORLD_STATE_MENU;
                }
            }
            if (buttons & (PAD_LEFT | PAD_RIGHT | PAD_L1 | PAD_R1)) {
                WorldRandom();
            }
            g_WorldLastButtons = buttons;
            if (WorldGetPcEntityTerrainId() == TERRAIN_ROPE_BRIDGE) {
                WorldBridgePush(&moveX, &moveZ);
            }
            if (model == MODEL_TINY_BRONCO) {
                ToggleAmbientSound(moveX | moveZ ? SOUND_TINY_BRONCO : -SOUND_TINY_BRONCO);
            }
            WorldMoveActiveEntity(moveX, moveZ);
            WorldActorCollide();
        }
    }
    if (!g_WorldInputOn && WorldGetPcEntityTerrainId() == TERRAIN_ROPE_BRIDGE) {
        WorldBridgePush(&moveX, &moveZ);
        WorldMoveActiveEntity(moveX, moveZ);
        WorldActorCollide();
    }
    if (g_WorldCameraView != VIEW_AIRSHIP) {
        g_WorldScreenShift = (g_WorldScreenShift * 3 + g_WorldScreenTargetShift) >> 2;
    }
    if (g_WorldCameraAngle < g_WorldCameraTargetAngle - HALF_TURN) {
        g_WorldCameraAngle += FULL_TURN;
    } else if (g_WorldCameraAngle > g_WorldCameraTargetAngle + HALF_TURN) {
        g_WorldCameraAngle -= FULL_TURN;
    }
    if (g_WorldFrameSteps == 1) {
        g_WorldCameraAngle = (g_WorldCameraAngle * 31 + g_WorldCameraTargetAngle) >> 5;
    } else {
        g_WorldCameraAngle = (g_WorldCameraAngle * 15 + g_WorldCameraTargetAngle) >> 4;
    }
}
