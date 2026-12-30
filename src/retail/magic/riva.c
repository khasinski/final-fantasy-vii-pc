//! PSYQ=3.3 CC1=2.6.3

#include "riva.h"
#include "summon_camera.h"

#define DROPLET_FRAMES (GATHER_LENGTH - DROPLET_LIFETIME) // the last ones reach the sphere when it bursts
#define RISE_PART 30                                      // RISE_LENGTH comes in two parts

// A droplet that flies into the sphere on an arc, wobbling.
void MagicDrawDroplet(void) {
    SVECTOR pos;
    VECTOR dir;
    VECTOR axis;
    VECTOR side;
    MagicRivaEffect* effect = CURRENT_EFFECT;
    s32 x, y, z;

    if (!g_BattlePaused) {
        if (++effect->frame >= DROPLET_LIFETIME) {
            effect->startFrame = EFFECT_DONE;
            return;
        }
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
    }
    dir.vx = effect->velocity.vx;
    dir.vy = effect->velocity.vy;
    dir.vz = effect->velocity.vz;
    axis.vx = 0;
    axis.vy = 0;
    axis.vz = 0x1000;
    OuterProduct0(&dir, &axis, &side);
    x = side.vx;
    y = side.vy;
    z = side.vz;
    while ((abs(x) > 0x4000) | (abs(y) > 0x4000) | (abs(z) > 0x4000)) { // TOO_LONG_TO_NORMALIZE does not match
        side.vx = x / 2;
        side.vy = y / 2;
        side.vz = z / 2;
        x = side.vx;
        y = side.vy;
        z = side.vz;
    }
    VectorNormal(&side, &side);
    pos.vx = effect->pos.vx + ((rsin(effect->frame * 0x88) * side.vx) >> 14);
    pos.vy = effect->pos.vy + ((rsin(effect->frame * 0x88) * side.vy) >> 14);
    pos.vz = effect->pos.vz + ((rsin(effect->frame * 0x88) * side.vz) >> 14);
    g_MagicDroplet.r = g_MagicDroplet.g = g_MagicDroplet.b = effect->frame < 7 ? effect->frame * 18 : 128;
    g_MagicDropletMatrix.m[0][0] = rsin((effect->frame * 500) & 0xFFC) / 16 + 0x800;
    g_MagicDropletMatrix.m[1][1] = rcos((effect->frame * 500) & 0xFFC) / 16 + 0x800;
    MagicSetMatrixPosition(&pos, 0, &g_MagicDropletMatrix);
    SetRotMatrix(&g_MagicDropletMatrix);
    SetTransMatrix(&g_MagicDropletMatrix);
    g_MagicPrimBuffer = BattleEffectSpriteAdd(&g_MagicDroplet, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
}

// A drop of the burst sphere; it falls until it reaches the ground. A bug of the original: the speed also changes while
// the battle is paused. The frame is never set: what the texture left there gives each drop its own shape.
void MagicUpdateSplash(MagicSplash* splash) {
    if (!g_BattlePaused) {
        splash->pos.vx += splash->velocity.vx;
        splash->pos.vy += splash->velocity.vy;
        splash->pos.vz += splash->velocity.vz;
        if (splash->pos.vy >= 0) {
            splash->startFrame = EFFECT_DONE;
            return;
        }
    }
    splash->velocity.vy += 12;
    splash->velocity.vx -= splash->velocity.vx >> 3;
    splash->velocity.vz -= splash->velocity.vz >> 3;
    g_MagicSplashMatrix.m[0][0] = rsin((splash->frame * 500) & 0xFFC) / 16 + 0x600;
    g_MagicSplashMatrix.m[1][1] = rcos((splash->frame * 500) & 0xFFC) / 16 + 0x600;
    MagicSetMatrixPosition(&splash->pos, 0, &g_MagicSplashMatrix);
    SetRotMatrix(&g_MagicSplashMatrix);
    SetTransMatrix(&g_MagicSplashMatrix);
    g_MagicPrimBuffer = BattleEffectSpriteAdd(&g_MagicSplash, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
}

void MagicUpdateSplashes(void) {
    s32 count = 0;
    s32 i;
    MagicRivaEffect* effect = CURRENT_EFFECT;

    for (i = 0; i < SPLASH_COUNT; i++) {
        if (g_MagicSplashes[i].startFrame != EFFECT_DONE) {
            MagicUpdateSplash(&g_MagicSplashes[i]);
            count++;
        }
    }
    if (count == 0) {
        effect->startFrame = EFFECT_DONE;
    }
}

// The water plane under Leviathan whose scale gently pulses. From SEA_FRONT_FRAMES on it is drawn behind everything
// else.
void MagicDrawSea(void) {
    MATRIX matrix;
    MagicRivaEffect* effect = CURRENT_EFFECT;

    g_MagicSeaMatrix.m[0][0] = g_MagicSeaMatrix.m[1][1] = g_MagicSeaMatrix.m[2][2] =
        (rsin((effect->frame * 64) & 0xFC0) >> 5) + 0x1000;
    CompMatrix(&g_MagicView, &g_MagicSeaMatrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    if (effect->frame - SEA_FRONT_FRAMES < 0) {
        g_MagicSea.flags = 0;
        g_MagicSea.color = 128;
        g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicSea, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    } else {
        if (effect->frame - SEA_LIFETIME < 0) {
            g_MagicSea.flags = 0;
            g_MagicSea.color = 128;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
        g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicSea, OT_BACK, 0, g_MagicPrimBuffer);
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// In the scratchpad
typedef struct {
    MATRIX local;
    MATRIX matrix;
} MagicWaveWork;

#define WAVE_WORK ((MagicWaveWork*)PSX_SCRATCHPAD(0x000))

// The wave that rises behind the summon and moves over it towards the camera: an ellipsoid that rolls. g_MagicWaveBack,
// the upper back quarter of the same shape, does not roll and lies over it.
void MagicDrawWave(void) {
    MagicRivaEffect* effect = CURRENT_EFFECT;
    MATRIX* local = &WAVE_WORK->local;
    MATRIX* matrix = &WAVE_WORK->matrix;
    s32 p;
    s32 depth;

    SetRotMatrix(&g_MagicView);
    SetTransMatrix(&g_MagicView);
    RotMatrixYXZ(&g_MagicWaveRotation1, local);
    local->t[0] = effect->pos.vx;
    local->t[1] = 0x1000 - effect->frame * 93;
    local->t[2] = effect->pos.vz;
    CompMatrix(&g_MagicView, local, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    depth = RotTransPers(&g_MagicWaveOrigin, &p, &p, &p) >> 2;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicWave, &g_CurrentDb->ot[depth + 1], 0, g_MagicPrimBuffer);
    RotMatrixYXZ(&g_MagicWaveRotation2, local);
    local->t[1] -= effect->frame * 100 / RISE_LENGTH;
    CompMatrix(&g_MagicView, local, matrix);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicWaveBack, &g_CurrentDb->ot[depth], 0, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        g_MagicWaveRotation1.vx -= 0x40;
        effect->pos.vz += effect->velocity.vz;
        if (++effect->frame >= RISE_LENGTH) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// step[i] = (to[i] - from[i]) / frames
void MagicStartMorph(SVECTOR* from, SVECTOR* to, SVECTOR* step, s32 frames, s32 count) {
    s32 i;

    for (i = 0; i < count; i++, step++) {
        step->vx = (to->vx - from->vx) / frames;
        step->vy = (to->vy - from->vy) / frames;
        step->vz = (to->vz - from->vz) / frames;
        from++;
        to++;
    }
}

void MagicStepMorph(SVECTOR* verts, SVECTOR* step, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        verts->vx += step->vx;
        verts->vy += step->vy;
        verts->vz += step->vz;
        verts++;
        step++;
    }
}

// Takes one shape after the other while it comes, then keeps the last and fades out at the end.
void MagicDrawTidalWave(void) {
    MATRIX local;
    MATRIX matrix;
    MagicRivaEffect* effect = CURRENT_EFFECT;

    if (!g_BattlePaused && effect->frame < TIDAL_LENGTH) {
        if (effect->frame % TIDAL_MORPH_FRAMES == 0) {
            MagicStartMorph(g_MagicTidalVertices, g_MagicTidalShapes[effect->frame / TIDAL_MORPH_FRAMES],
                            g_MagicTidalSteps, TIDAL_MORPH_FRAMES, TIDAL_VERTEX_COUNT);
        }
        MagicStepMorph(g_MagicTidalVertices, g_MagicTidalSteps, TIDAL_VERTEX_COUNT);
    }
    RotMatrixYXZ(&g_MagicTidalRotation, &local);
    local.t[0] = effect->pos.vx;
    local.t[1] = effect->pos.vy;
    local.t[2] = effect->pos.vz;
    CompMatrix(&g_MagicView, &local, &matrix);
    if (effect->frame >= TIDAL_FADE_FRAME) {
        SetFarColor(0, 0, 0);
        g_MagicTidalWave.flags = MODEL_DEPTH_CUE | MODEL_PRIM_TPAGE | MODEL_SEMI_TRANS;
        g_MagicTidalWave.color = ((effect->frame - TIDAL_FADE_FRAME) * 0x1000) / (TIDAL_LIFETIME - TIDAL_FADE_FRAME);
    } else {
        g_MagicTidalWave.flags = MODEL_DEPTH_CUE | MODEL_PRIM_TPAGE;
        g_MagicTidalWave.color = 0;
    }
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicTidalWave, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vz += effect->velocity.vz;
        effect->frame++;
        if (effect->frame >= TIDAL_LIFETIME) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawSpray(void) {
    MagicRivaEffect* effect = CURRENT_EFFECT;

    g_MagicSpray.frameIndex = effect->frame;
    BattleSetBillboardMatrix(&effect->pos, 0x2000, -500);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSpray, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame >= g_MagicSprayFrames) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicUpdateRiva(void) {
    MATRIX matrix;
    SVECTOR offset;
    MagicRivaEffect* effect = CURRENT_EFFECT;
    MagicRivaEffect* child;
    BattleEvent* event;
    s32 frame;
    s32 i;
    s32 angle;
    s32 rnd;

    CompMatrix(&g_BattleWorldView.m, &g_MagicScene, &g_MagicView);
    if (!g_BattlePaused) {
        frame = effect->frame;
        if (frame < GATHER_LENGTH) {
            if (frame == 0) {
                BattleAkaoCommand(AKAO_PLAY_SLOT0, AKAO_PAN_CENTER, SFX_LEVIATHAN_APPEAR);
            }
            if (effect->frame == GATHER_LENGTH - SPHERE_GROW_FRAMES) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSphere)];
                child->pos = effect->pos;
            }
            if (effect->frame < DROPLET_FRAMES) {
                for (i = 0; i < 2; i++) {
                    child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawDroplet)];
                    g_MagicDropletRotation.vx += 0x456;
                    g_MagicDropletRotation.vy += 0x567;
                    g_MagicDropletRotation.vz += 0x678;
                    RotMatrixYXZ(&g_MagicDropletRotation, &matrix);
                    g_MagicDropletOffset.vx = ((frame * 0x1800 / DROPLET_FRAMES + 0x600) * 1000 >> 12) + 3000;
                    ApplyMatrixSV(&matrix, &g_MagicDropletOffset, &offset);
                    child->pos.vx = effect->pos.vx + offset.vx;
                    child->pos.vy = effect->pos.vy + offset.vy;
                    child->pos.vz = effect->pos.vz + offset.vz;
                    child->velocity.vx = -offset.vx / DROPLET_LIFETIME;
                    child->velocity.vy = -offset.vy / DROPLET_LIFETIME;
                    child->velocity.vz = -offset.vz / DROPLET_LIFETIME;
                }
            }
        } else if ((frame -= GATHER_LENGTH) < BURST_LENGTH) {
            if (frame == 0) {
                for (i = 0; i < SPLASH_COUNT; i++) {
                    g_MagicSplashes[i].startFrame = 0;
                    g_MagicDropletRotation.vx += 0x456;
                    g_MagicDropletRotation.vy += 0x567;
                    g_MagicDropletRotation.vz += 0x678;
                    RotMatrixYXZ(&g_MagicDropletRotation, &matrix);
                    g_MagicDropletOffset.vx = 1500;
                    ApplyMatrixSV(&matrix, &g_MagicDropletOffset, &offset);
                    g_MagicSplashes[i].pos.vx = effect->pos.vx + offset.vx;
                    g_MagicSplashes[i].pos.vy = effect->pos.vy + offset.vy;
                    g_MagicSplashes[i].pos.vz = effect->pos.vz + offset.vz;
                    g_MagicSplashes[i].velocity.vx = offset.vx >> 2;
                    g_MagicSplashes[i].velocity.vy = offset.vy >> 2;
                    g_MagicSplashes[i].velocity.vz = offset.vz >> 2;
                }
                BattleEffectRegister(MagicUpdateSplashes);
                g_MagicSeaEffect = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSea)];
                event = BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_START);
                event->pos.vx = 0;
                event->pos.vy = 0;
                event->pos.vz = g_MagicScene.t[2];
                event->u.rotY = g_MagicSceneRotation.vy + 0x800;
            }
        } else if ((frame -= BURST_LENGTH) < APPEAR_LENGTH) {
            // the summon, seen from close by in front
        } else if ((frame -= APPEAR_LENGTH) < TURN_LENGTH) {
            // the camera shows it from another side
        } else if ((frame -= TURN_LENGTH) < ROAR_LENGTH) {
            if (frame == 0) {
                BattleAkaoCommand(AKAO_PLAY_SLOT2, AKAO_PAN_CENTER, SFX_LEVIATHAN_WAVE);
                BattleAkaoCommand(AKAO_PLAY_SLOT1, AKAO_PAN_CENTER, SFX_LEVIATHAN_ROAR);
            }
        } else if ((frame -= ROAR_LENGTH) < PAUSE_LENGTH) {
            // wait
        } else if ((frame -= PAUSE_LENGTH) < RISE_PART) {
            if (frame == 0) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawWave)];
                child->pos.vx = 0;
                child->pos.vy = 0;
                child->pos.vz = -5000;
                child->velocity.vx = 0;
                child->velocity.vz = 80;
                g_MagicWaveEffect = child;
                child->actor = effect->actor;
                child->caster = effect->caster;
            }
        } else if ((frame -= RISE_PART) < RISE_LENGTH - RISE_PART) {
            if (frame == 13) {
                BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_END);
            }
        } else if ((frame -= RISE_LENGTH - RISE_PART) < TIDAL_LENGTH) {
            if (frame == 0) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawTidalWave)];
                child->pos.vx = 0;
                child->pos.vy = -200;
                child->pos.vz = -15000;
                child->velocity.vx = 0;
                child->velocity.vy = 0;
                child->velocity.vz = 500;
            }
        } else if ((frame -= TIDAL_LENGTH) < SPRAY_LENGTH) {
            if (frame == 0) {
                HIT_TARGETS();
            }
            if (frame < 20) {
                for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                    if ((g_MagicTargets >> i) & 1) {
                        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSpray)];
                        BattleGetPartPosition(i, FIRST_BONE(i), &child->pos);
                        rnd = (rand() & 0x3FF) + 0x600;
                        angle = g_MagicCasterModel->rootRot.vy;
                        angle += rnd;
                        angle &= 0xFFF;
                        child->pos.vx += rsin(angle) * g_BattleModels[i].collisionRadius >> 12;
                        child->pos.vy = -800;
                        child->pos.vz -= rcos(angle) * g_BattleModels[i].collisionRadius >> 12;
                    }
                }
            }
        } else {
            g_BattleStageHideFlags = 0;
            effect->startFrame = EFFECT_DONE;
        }
        effect->frame++;
    }
}

void MagicStart(s32 targetMask, s32 caster) {
    SVECTOR center;
    MagicRivaEffect* effect;
    s16 actor;

    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    g_MagicScene.t[0] = 0;
    g_MagicScene.t[1] = 0;
    g_MagicTargets = targetMask;
    BattleEntityGetCenter(g_MagicTargets, &center);
    if (center.vz > g_BattleModels[caster].rootTrans.vz) {
        g_MagicScene.t[2] = center.vz - 5000;
    } else {
        g_MagicSceneRotation.vy = 0x800;
        g_MagicScene.t[2] = center.vz + 5000;
    }
    RotMatrixYXZ(&g_MagicSceneRotation, &g_MagicScene);
    g_MagicTargets = targetMask;
    actor = caster;
    g_MagicCaster = actor;
    g_MagicCasterModel = &g_BattleModels[actor];
    g_MagicSummon = EFFECT_MODEL_SLOT;
    g_MagicSummonModel = &g_BattleModels[EFFECT_MODEL_SLOT];
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateRiva)];
    effect->pos.vx = 0;
    effect->pos.vy = -2000;
    effect->pos.vz = 0;
    effect->caster = actor;
    effect->actor = g_BattleHitActor;
    if (rand() & 0x100) {
        MagicSpawnCamera(g_MagicCameraScript2, &g_MagicScene, caster);
    } else {
        MagicSpawnCamera(g_MagicCameraScript1, &g_MagicScene, caster);
    }
    g_BattleStageHideFlags |= STAGE_HIDE_RAIN;
}
