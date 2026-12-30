//! PSYQ=3.3 CC1=2.7.2 COMM=true FORCE_ADDR=true

#include "submar.h"
#include "gte.h"

#ifdef RETAIL_JP
#define SUB_RUNNING g_SubRunning // the later versions leave the loop with break
#else
#define SUB_RUNNING 1
#endif

// Frames of the screen from the end of the battle until the module is left.
#define SUB_FINALE_STORY (15 * 60)
#define SUB_FINALE_ARCADE (20 * 60)
// What is left of them when the next messages come.
#define SUB_FINALE_TARGET 600 // how many enemies were sunk
#define SUB_FINALE_LAST 450   // the score; in the story that the mission failed

// Seconds from the start. Until SUB_ALERT_START the enemies do not fire, and the alert music stays at volume 1.
#define SUB_STORY_MUSIC_END 16
#define SUB_ALERT_START 17

#define SUB_TINT_MAX 80 // the red that is added to the picture at the end

#define SUB_LAYER_DELAY 16 // frames between two instruments that appear

// Lays the mines of the level, lists their places and makes all torpedoes free.
static inline void SubInitMines(void) {
    if (g_SubMineCount > SUB_MINES) {
        g_SubMineCount = SUB_MINES;
    }
    SubPlaceMines(g_SubMineCount);
    SubInitTorpedoes();
    SubListMines(g_SubMineCount);
}

// The battle of the submarines from the loading to the result: 1 when it was won.
u16 SubMain(u8 mission) {
    s32 now;
    s32 delta;
    s32 end;

    SetDispMask(0);
    if (mission >= SUB_MISSIONS) {
        g_SubMission = SUB_MISSIONS - 1;
    } else {
        g_SubMission = mission;
    }
    g_SubResult = 0;
    g_SubPause = 0;
#ifdef RETAIL_JP
    g_SubRunning = 1;
#endif
    SubLoadTextures();
    SubLoadMusic(g_SubMission);
    if (g_SubMission == 0) {
        g_AkaoCmd.opcode = AKAO_VOL_SLIDE_BETWEEN_TARGETS;
        g_AkaoCmd.params[0] = 0x3FC; // steps, 17 seconds
        g_AkaoCmd.params[1] = 0x7E;
        g_AkaoCmd.params[2] = 1;
        AkaoExec();
        g_AkaoCmd.opcode = AKAO_PLAY_MUSIC;
        g_AkaoCmd.params[0] = (uintptr_t)g_SubStoryMusic;
        AkaoExec();
    } else {
        g_AkaoCmd.opcode = AKAO_PLAY_MUSIC;
        g_AkaoCmd.params[0] = (uintptr_t)g_SubAlertMusic;
        AkaoExec();
    }

    // Loads the level, puts everything in its place and starts the clock, before the first picture.
    // Runs once: in the Japanese version only the end of a loop keeps the first load of g_SubRunning behind the store
    // of endLeft. Without it 9 lines differ. Inline functions, other forms of the main loop, volatile, a pointer to the
    // clock and a loop around the clock alone all differ as well.
    do {
        SubInitDraw();
        SubLoadLevel(g_SubMission);
        SubStartPlayer(&g_SubPlayerStart);
        SubInitHud();
        g_SubBuffer = 0;
        SubInitMapCells();
        SubInitMines();
        PutDispEnv(&g_SubDispEnvs[g_SubBuffer]);
        PutDrawEnv(&g_SubDrawEnvs[g_SubBuffer]);
        ClearOTagR(g_SubOt[g_SubBuffer], SUB_OT_LENGTH);
        SubMovePlayer();
#ifndef RETAIL_JP
        SubProbePlayer();
#endif
        SubUpdateView();
        SubAimEnemies();
        SubUpdateEnemies();
        g_SubMarkerPrims[g_SubBuffer][0].tag = SUB_LIST_END;
        SubUpdateHud();
        g_SubEnemiesFire = 0;
        g_SubTimer.last = g_SubTimer.start = VSync(-1);
        g_SubTimer.limit = g_SubTimeLimit;
        g_SubTimer.endLeft = g_SubMission != 0 ? SUB_FINALE_ARCADE : SUB_FINALE_STORY;
    } while (0);

    while (SUB_RUNNING) {
        DrawOTag(&g_SubOt[g_SubBuffer][g_SubOtFar]);
        DrawOTag((OT_TYPE*)g_SubMarkerPrims[g_SubBuffer]);
        DrawOTag(g_SubAlertOt);
        DrawOTag(g_SubHudOt);
        g_SubBuffer = (g_SubBuffer ^ 1) & 1;
        ClearOTagR(g_SubOt[g_SubBuffer], SUB_OT_LENGTH);
        SubReadPads();
#ifndef RETAIL_JP
        if (g_SubPause & SUB_FINISHED) {
            g_SubPadLast = 0;
            g_SubPadRepeated = 0;
            g_SubPadHeld = 0;
            g_SubPadPressed = 0;
        }
#endif
        if (!(g_SubPause & SUB_FINISHED)) {
            s32 ping;

            ping = 0;
            if (!(g_SubPause & SUB_PAUSED)) {
                ping = g_SubSonarOn == 0;
            }
            if (!g_SubSonarAuto && !(g_SubPadHeld & PADRright)) {
                ping = 0;
            }
            if (ping) {
                g_SubSonarOn = 1;
                g_AkaoCmd.opcode = AKAO_PLAY_SLOT2;
                g_AkaoCmd.params[0] = AKAO_PAN_CENTER;
                g_AkaoCmd.params[1] = SUB_SOUND_SONAR;
                AkaoExec();
                g_SubWaveFrame = 16;
            }
#ifdef RETAIL_JP
        }
        if (!(g_SubPause & SUB_FINISHED)) {
#endif
            if (g_SubPadPressed & PADstart) {
                s32 command;
                s32 message;
                s32 paused;

                message = SUB_MESSAGE_PAUSE;
                command = AKAO_PAUSE_ALL; // everything is silent in the pause
                g_SubPause ^= SUB_PAUSED;
                paused = g_SubPause & SUB_PAUSED;
                if (!paused) {
                    command = AKAO_RESUME_ALL;
                    message = SUB_MESSAGE_NONE;
                }
                SubSetHudLayer(SUB_LAYER_HELP, paused);
                SubShowMessage(message);
                g_AkaoCmd.opcode = command;
                AkaoExec();
                g_SubPause &= ~(SUB_ASK_QUIT | SUB_QUIT_YES);
            }
        }

        // SELECT in the pause asks whether to give up, but not in the story.
        if (g_SubMission != 0 && (g_SubPause & SUB_PAUSED) && (g_SubPadPressed & PADselect)) {
            s32 showHelp;
            s32 message;

            showHelp = 0;
            g_SubPause = (g_SubPause ^ SUB_ASK_QUIT) & ~SUB_QUIT_YES;
            SubMarkQuitChoice(0);
            message = SUB_MESSAGE_QUIT;
            if (!(g_SubPause & SUB_ASK_QUIT)) {
                showHelp = 1;
                message = SUB_MESSAGE_PAUSE;
            }
            SubSetHudLayer(SUB_LAYER_HELP, showHelp);
            SubShowMessage(message);
        }
        if ((g_SubPause & (SUB_PAUSED | SUB_ASK_QUIT)) == (SUB_PAUSED | SUB_ASK_QUIT) &&
            (g_SubPadPressed & (PADLleft | PADLright | PADRright))) {
            g_AkaoCmd.opcode = AKAO_PLAY_MENU_SOUND;
            g_AkaoCmd.params[0] = 1;
            AkaoExec();
            if (g_SubPadPressed & PADLleft) {
                g_SubPause |= SUB_QUIT_YES;
            } else if (g_SubPadPressed & PADLright) {
                g_SubPause &= ~SUB_QUIT_YES;
            } else if (g_SubPadPressed & PADRright) {
                if (g_SubPause & SUB_QUIT_YES) {
                    g_SubEnd = SUB_END_QUIT;
#ifdef RETAIL_JP
                    g_SubRunning = 0;
#endif
                    break;
                }
                g_SubPause &= ~(SUB_ASK_QUIT | SUB_QUIT_YES);
                SubSetHudLayer(SUB_LAYER_HELP, 1);
                SubShowMessage(SUB_MESSAGE_PAUSE);
            }
            SubMarkQuitChoice(g_SubPause & SUB_QUIT_YES);
        }

        if (!(g_SubPause & SUB_PAUSED)) {
            SubControlPlayer();
        }
        SubUpdateView();
        gte_SetGeomScreen(g_SubFov);
        SubDrawPlayerDepth();
        g_SubDrawPos.vx = g_SubPlayer.pos.vx >> 12;
        g_SubDrawPos.vy = g_SubPlayer.pos.vy >> 12;
        g_SubDrawPos.vz = g_SubPlayer.pos.vz >> 12;
        g_SubDrawRot.vx = g_SubPlayer.rot.vx;
        g_SubDrawRot.vy = g_SubPlayer.rot.vy;
        g_SubDrawRot.vz = g_SubPlayer.rot.vz;
        SubDrawModel(g_SubPlayerPrims[g_SubBuffer], g_SubPlayer.model);
        if (!(g_SubPause & (SUB_PAUSED | SUB_FINISHED))) {
            SubMovePlayer();
#ifndef RETAIL_JP
            SubProbePlayer();
#endif
        }
        gte_SetRotMatrix(&g_SubViewMatrix);
        gte_SetTransMatrix(&g_SubViewMatrix);
        if (!(g_SubPause & SUB_PAUSED)) {
            SubUpdateColumns();
        }
        SubDrawColumns();
        SubDrawMines();
        SubAimEnemies();
        gte_SetRotMatrix(&g_SubViewMatrix);
        gte_SetTransMatrix(&g_SubViewMatrix);
        if (!(g_SubPause & (SUB_PAUSED | SUB_FINISHED))) {
            SubUpdateEnemies();
        }
        SubUpdateLock();
        SubDrawDepthLines();
        SubDrawEnemies();
        g_SubMarkerPrims[g_SubBuffer][0].tag = SUB_LIST_END;
        if (!(g_SubPause & SUB_FINISHED)) {
            SubDrawMarkers();
        }
        if (!(g_SubPause & (SUB_PAUSED | SUB_FINISHED))) {
            SubUpdateTorpedoes();
        }
        SubDrawTrails();
        SubDrawSeaFloor();
        SubTrimOt();
        if (!(g_SubPause & SUB_PAUSED)) {
            SubUpdateShake();
        }
        g_SubScreen.shakeX = g_SubShake.x;
        g_SubScreen.shakeY = g_SubShake.y;
        g_SubDrawEnvs[g_SubBuffer].ofs[0] = g_SubScreen.x[g_SubBuffer] + g_SubScreen.shakeX;
        g_SubDrawEnvs[g_SubBuffer].ofs[1] = g_SubScreen.y[g_SubBuffer] + g_SubScreen.shakeY;
        if (!(g_SubPause & SUB_PAUSED)) {
            if (!(g_SubPause & SUB_FINISHED)) {
                SubUpdateTorpedoSound();
                SubUpdateEnemySound();
            }
            SubUpdateHud();
        }
        ClearOTag(g_SubAlertOt, SUB_ALERT_LAYERS);
        if (!(g_SubPause & SUB_FINISHED)) {
            SubUpdateAlertPrims();
        }

        // The music of the story gets quieter from the start, and what is left of it goes after 16 seconds. A second
        // later the alert music starts, and from the next second on its volume follows the warnings.
        // Each command is sent again in every pass of its second. The driver does not start music that already plays.
        if (g_SubMission == 0) {
            if (g_SubTimer.seconds == SUB_STORY_MUSIC_END) {
                g_AkaoCmd.opcode = AKAO_VOL_SLIDE_FROM_CURR;
                g_AkaoCmd.params[0] = 30;
                g_AkaoCmd.params[1] = 1;
                AkaoExec();
            }
            if (g_SubTimer.seconds == SUB_ALERT_START) {
                g_AkaoCmd.opcode = AKAO_PLAY_MUSIC;
                g_AkaoCmd.params[0] = (uintptr_t)g_SubAlertMusic;
                AkaoExec();
            }
        }
        if (!(g_SubPause & SUB_FINISHED) && g_SubTimer.seconds > SUB_ALERT_START) {
            g_AkaoCmd.opcode = AKAO_VOL_SLIDE_FROM_CURR;
            g_AkaoCmd.params[0] = 8;
            g_AkaoCmd.params[1] = g_SubAlertVolume;
            AkaoExec();
        }
        if (g_SubTimer.seconds == SUB_ALERT_START) {
            g_SubEnemiesFire = 1;
        }
        // The instruments appear one after another.
        if ((u32)g_SubTimer.elapsed < (SUB_LAYER_INSTRUMENTS + 1) * SUB_LAYER_DELAY) {
            u32 layer = g_SubTimer.elapsed / SUB_LAYER_DELAY;

            if (layer < SUB_LAYER_INSTRUMENTS) {
                SubSetHudLayer(layer, 1);
            }
        }

        if (DrawSync(1) != 0) {
            DrawSync(0);
        }
        VSync(2);
        PutDispEnv(&g_SubDispEnvs[g_SubBuffer]);
        PutDrawEnv(&g_SubDrawEnvs[g_SubBuffer]);
        SetDispMask(1);

        delta = VSync(-1);
        now = delta;
        g_SubTimer.now = delta;
        delta -= g_SubTimer.last;
        if (g_SubPause & SUB_PAUSED) {
            delta = 0;
        }
        g_SubTimer.delta = delta;
        g_SubTimer.elapsed += delta;
#ifndef RETAIL_JP
        if (!(g_SubPause & SUB_FINISHED))
#endif
        {
            g_SubTimer.left = g_SubTimer.limit - g_SubTimer.elapsed;
        }
        g_SubTimer.last = now;
        g_SubTimer.seconds = g_SubTimer.elapsed / 60;
        g_SubTimer.minutes = g_SubTimer.elapsed / 3600;

        if (!(g_SubPause & SUB_FINISHED)) {
            end = 0;
            if (g_SubMission == 0) {
                if (g_SubPlayer.hp <= 0) {
                    end = SUB_END_DEAD;
                }
                if (g_SubTimer.limit < g_SubTimer.elapsed) {
                    end = SUB_END_TIME;
                }
                if (!(g_SubEnemies[0].flags & SUB_ENEMY_PRESENT)) {
                    end = SUB_END_WON;
                }
                if (g_SubEnemySunk + g_SubEnemySinking >= g_SubEnemyTotal) {
                    end = SUB_END_WON;
                }
                if (g_SubEnemySunk >= g_SubEnemyTotal) {
                    end = SUB_END_WON;
                }
            } else {
                if (g_SubPlayer.hp <= 0) {
                    end = SUB_END_DEAD;
                }
                if (g_SubTimer.limit < g_SubTimer.elapsed) {
                    end = SUB_END_TIME;
                }
                if (g_SubEnemySunk + g_SubEnemySinking >= g_SubEnemyTotal) {
                    end = SUB_END_WON;
                }
            }
            g_SubEnd = end;
            if (end == SUB_END_WON) {
                g_SubTimeBonus = g_SubTimer.left;
            } else {
                g_SubTimeBonus = 0;
            }
            switch (end) {
            case SUB_END_DEAD:
                g_SubShake.sizeStep = -16;
                g_SubShake.size += g_SubShake.startSize * 2;
                // fallthrough
            case SUB_END_TIME:
                g_SubRedTint.tile.r0 = 0;
                SubSetHudLayer(SUB_LAYER_TINT, 1);
                // fallthrough
            case SUB_END_WON:
                SubShowMessage(end);
                SubStartEndCamera();
                g_SubEnemiesFire = 0;
                g_SubSeaBlend = 1;
                g_AkaoCmd.opcode = AKAO_SLIDE_ALL_VOL_BALANCE;
                g_AkaoCmd.params[0] = 300;
                g_AkaoCmd.params[1] = 0;
                AkaoExec();
                g_AkaoCmd.opcode = AKAO_VOL_SLIDE_FROM_CURR;
                g_AkaoCmd.params[0] = 300;
                g_AkaoCmd.params[1] = 0;
                AkaoExec();
                g_SubPause |= SUB_FINISHED;
                break;
            }
        } else {
            s32 shade;

            g_SubTimer.endLeft -= delta;
#ifdef RETAIL_JP
            if (g_SubTimer.endLeft <= 0) {
                g_SubRunning = 0;
            }
#endif
            // The messages change: first the sunk enemies, then the score. The red shows only in a lost battle.
            // The story has only the message that the mission failed, after the one about the time.
            if (g_SubMission == 0) {
                if (g_SubEnd == SUB_END_TIME && g_SubTimer.endLeft <= SUB_FINALE_LAST) {
                    SubShowMessage(SUB_MESSAGE_INCOMPLETE);
                }
            } else {
                if (g_SubTimer.endLeft <= SUB_FINALE_TARGET) {
                    SubSetSunkCount();
                    SubShowMessage(SUB_MESSAGE_TARGET);
                }
                if (g_SubTimer.endLeft <= SUB_FINALE_LAST) {
                    SubUpdateScoreHud();
                    SubShowSecondMessage(SUB_MESSAGE_SCORE);
                }
            }
            if (g_SubMission != 0) {
                shade = SUB_FINALE_ARCADE - g_SubTimer.endLeft;
                shade /= SUB_FINALE_ARCADE / SUB_TINT_MAX;
#ifdef RETAIL_JP
                g_SubRedTint.tile.r0 = shade;
#endif
            } else {
                shade = SUB_FINALE_STORY - g_SubTimer.endLeft;
                shade = shade * SUB_TINT_MAX / SUB_FINALE_STORY;
#ifdef RETAIL_JP // both branches set the red, the later versions do it once behind them
                g_SubRedTint.tile.r0 = shade;
#endif
            }
#ifndef RETAIL_JP
            g_SubRedTint.tile.r0 = shade;
#endif
            g_SubRedTint.tile.x0 = -SUB_CENTER_X - g_SubScreen.shakeX;
            g_SubRedTint.tile.y0 = -SUB_CENTER_Y - g_SubScreen.shakeY;
#ifndef RETAIL_JP
            if (g_SubTimer.endLeft <= 0) {
                break;
            }
#endif
        }
    }

    SetDispMask(0);
    if (g_SubEnd == SUB_END_QUIT) {
        VSync(30);
        g_AkaoCmd.opcode = AKAO_SET_ALL_VOL_BALANCE;
        g_AkaoCmd.params[0] = 0;
        AkaoExec();
        g_AkaoCmd.opcode = AKAO_VOLUME_SET;
        g_AkaoCmd.params[0] = 0;
        AkaoExec();
        g_AkaoCmd.opcode = AKAO_RESUME_ALL;
        AkaoExec();
        VSync(30);
    }
    g_AkaoCmd.opcode = AKAO_STOP_ALL_SOUNDS;
    AkaoExec();
    g_AkaoCmd.opcode = AKAO_STOP_MUSIC;
    AkaoExec();
    g_AkaoCmd.opcode = AKAO_SET_ALL_VOL_BALANCE;
    g_AkaoCmd.params[0] = AKAO_VOL_MAX;
    AkaoExec();
    g_AkaoCmd.opcode = AKAO_SET_ALL_PAN;
    g_AkaoCmd.params[0] = AKAO_PAN_CENTER;
    AkaoExec();
    g_AkaoCmd.opcode = AKAO_VOLUME_SET;
    g_AkaoCmd.params[0] = AKAO_VOL_MAX;
    AkaoExec();
    VSync(15);
    // The story and the levels have the same result, but with one test for both the code differs.
    if (g_SubMission == 0) {
        if (g_SubEnd == SUB_END_WON) {
            g_SubResult = 1;
        } else {
            g_SubResult = 0;
        }
    } else {
        if (g_SubEnd == SUB_END_WON) {
            g_SubResult = 1;
        } else {
            g_SubResult = 0;
        }
    }
    return g_SubResult;
}

// Moves the camera far away and once around the submarine when the battle is over.
void SubStartEndCamera(void) {
    s32 src;
    s32 dst;

    src = g_SubPlayer.camRot.vx;
    g_SubCamInterp.srcRot.vx = src;
    g_SubCamInterp.dstRot.vx = dst = -0x200;
    g_SubCamInterp.diffRot.vx = dst - src;
    src = g_SubPlayer.camRot.vy;
    g_SubCamInterp.srcRot.vy = src;
    g_SubCamInterp.dstRot.vy = src;
    g_SubCamInterp.diffRot.vy = SUB_CIRCLE;
    src = g_SubPlayer.camRot.vz;
    g_SubCamInterp.srcRot.vz = src;
    g_SubCamInterp.dstRot.vz = src;
    g_SubCamInterp.diffRot.vz = 0;
    src = g_SubPlayer.camDist;
    g_SubCamInterp.srcDist = src;
    dst = 0x2800;
    g_SubCamInterp.dstDist = dst;
    g_SubCamInterp.diffDist = dst - src;
    src = g_SubFov;
    g_SubCamInterp.srcFov = src;
    dst = 0x200;
    g_SubCamInterp.dstFov = dst;
    g_SubCamInterp.diffFov = dst - src;
    g_SubCamInterp.interpT = 0;
    g_SubCamInterp.interpStep = SUB_ONE / 256; // frames
    g_SubCamInterp.active = 1;
}

// Looks for the used part of the ordering table, so that the empty ends need not be drawn.
void SubTrimOt(void) {
    s16 i;
    s16 far;
    s16 near;
    OT_TYPE* entry;
    OT_TYPE* last;

    far = 0;
    i = SUB_OT_LENGTH - 1;
    entry = &g_SubOt[g_SubBuffer][SUB_OT_LENGTH - 1];
    last = &g_SubOt[g_SubBuffer][0];
    while (entry > last) {
        if (nextPrim(entry) != entry - 1) {
            far = i;
            break;
        }
        entry--;
        i--;
    }

    near = 0;
    entry = &g_SubOt[g_SubBuffer][1];
    if (nextPrim(entry) == last) {
        i = 2;
        last = &g_SubOt[g_SubBuffer][SUB_OT_LENGTH - 1];
        entry++;
        while (entry < last) {
            if (nextPrim(entry) != entry - 1) {
                near = i;
                setaddr(&entry[-1], &g_SubOt[g_SubBuffer][0]);
                break;
            }
            entry++;
            i++;
        }
    }
    g_SubOtNear = near;
    g_SubOtFar = far;
}
