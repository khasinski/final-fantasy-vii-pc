//! PSYQ=3.3 CC1=2.6.3
#include "odin2.h"
#include "geometry.h"

// The two ends of the sword; scratchpad work area
typedef struct {
    SVECTOR last[2];
    SVECTOR middle[2];
    SVECTOR stretch;
    VECTOR now[2];
    MATRIX matrix;
    s32 flag;
} MagicSwordWork;

typedef struct {
    SVECTOR vector;
    s32 pad8[4];
    MATRIX matrix;
} MagicRideWork;

#define EDGES_PER_FRAME 4
// The trail is counted in edges, also its time
#define TRAIL_EDGES (SWING_LENGTH * EDGES_PER_FRAME)
#define STROKE_EDGES (STROKE_LENGTH * EDGES_PER_FRAME)
#define SWORD_PULSE_FRAMES 5

#define RUN_SWING_FRAME (RUN_LENGTH - STROKE_LENGTH) // he strikes in the last part of the run
#define LEAVE_JUMP_FRAME 8                           // he takes off and fades

extern MagicSwordWork* g_MagicSwordWork;
extern MagicRideWork* g_MagicRideWork; // in the scratchpad

// A strip of the sword's trail, between one edge and the one before. The trail fades towards its end. When the
// sword has stopped, it keeps its shades until the stroke is over, and is gone at once.
void MagicDrawEdge(void) {
    MagicOdinEffect* effect = CURRENT_EFFECT;
    POLY_G4* prim;
    s32 frame = effect->frame;
    s32 total = frame + effect->startFrame;
    s32 fadeFrom;
    s32 fadeTo;
    s32 otz;
    s32 p;
    s32 flag;
    u32 color; // not a CVECTOR: needed by the compiler

    if (total < TRAIL_EDGES && frame < TRAIL_EDGES) {
        fadeFrom = ((frame + 1) << 12) / TRAIL_EDGES;
        fadeTo = (frame << 12) / TRAIL_EDGES;
    } else if (total >= TRAIL_EDGES && (total -= TRAIL_EDGES) < STROKE_EDGES - TRAIL_EDGES) {
        fadeFrom = ((frame - total + 1) << 12) / TRAIL_EDGES;
        fadeTo = ((frame - total) << 12) / TRAIL_EDGES;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    SetRotMatrix(&g_MagicView);
    SetTransMatrix(&g_MagicView);
    prim = g_BattlePrim;
    otz = RotAverage4(&effect->edge[-2], &effect->edge[-1], &effect->edge[0], &effect->edge[1], (s32*)&prim->x0,
                      (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &p, &flag);
    if (!(flag & GTE_CLIP_FLAGS)) {
        setlen(prim, 8);
        DpqColor(&g_MagicEdgeColor, fadeFrom, (CVECTOR*)&color);
        PRIM_WORD(prim->r0) = PRIM_WORD(prim->r1) = color | G4_CODE_TRANS;
        DpqColor(&g_MagicEdgeColor, fadeTo, (CVECTOR*)&color);
        PRIM_WORD(prim->r2) = PRIM_WORD(prim->r3) = color;
        AddPrim(&g_CurrentDb->ot[otz >> 2], prim);
        g_BattlePrim = prim + 1;
    }
    if (!g_BattlePaused) {
        effect->frame += EDGES_PER_FRAME;
    }
}

// Adds four edges to the trail: where the sword is, and three steps between that and the last edge. The steps would be
// shorter than the blade, so each is stretched to its length (g_MagicSwordEnds).
void MagicUpdateSword(void) {
    MagicOdinEffect* effect = CURRENT_EFFECT;
    MagicOdinEffect* child;
    s32 part;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    BattleComputeRelativeMatrix(&g_MagicView, &g_BattleModels[EFFECT_MODEL_SLOT].bones[ODIN_SWORD_BONE].m,
                                &g_MagicSwordWork->matrix);
    SetRotMatrix(&g_MagicSwordWork->matrix);
    SetTransMatrix(&g_MagicSwordWork->matrix);
    RotTrans(&g_MagicSwordEnds[0], &g_MagicSwordWork->now[0], &g_MagicSwordWork->flag);
    RotTrans(&g_MagicSwordEnds[1], &g_MagicSwordWork->now[1], &g_MagicSwordWork->flag);
    if (effect->startFrame != 0) {
        g_MagicSwordWork->last[0] = g_MagicEdges[effect->startFrame - 1][0];
        g_MagicSwordWork->last[1] = g_MagicEdges[effect->startFrame - 1][1];
        for (i = 1; i <= EDGES_PER_FRAME; i++) {
            part = (i << 12) / EDGES_PER_FRAME;
            g_MagicSwordWork->middle[0].vx =
                (part * g_MagicSwordWork->now[0].vx + g_MagicSwordWork->last[0].vx * (FP12_ONE - part)) >> 12;
            g_MagicSwordWork->middle[0].vy =
                (part * g_MagicSwordWork->now[0].vy + g_MagicSwordWork->last[0].vy * (FP12_ONE - part)) >> 12;
            g_MagicSwordWork->middle[0].vz =
                (part * g_MagicSwordWork->now[0].vz + g_MagicSwordWork->last[0].vz * (FP12_ONE - part)) >> 12;
            g_MagicSwordWork->middle[1].vx =
                (part * g_MagicSwordWork->now[1].vx + g_MagicSwordWork->last[1].vx * (FP12_ONE - part)) >> 12;
            g_MagicSwordWork->middle[1].vy =
                (part * g_MagicSwordWork->now[1].vy + g_MagicSwordWork->last[1].vy * (FP12_ONE - part)) >> 12;
            g_MagicSwordWork->middle[1].vz =
                (part * g_MagicSwordWork->now[1].vz + g_MagicSwordWork->last[1].vz * (FP12_ONE - part)) >> 12;
            MagicExtendLine(&g_MagicSwordWork->middle[0], &g_MagicSwordWork->middle[1], 1400,
                            &g_MagicSwordWork->stretch);
            g_MagicEdges[effect->startFrame][0].vx = g_MagicSwordWork->middle[0].vx + g_MagicSwordWork->stretch.vx;
            g_MagicEdges[effect->startFrame][0].vy = g_MagicSwordWork->middle[0].vy + g_MagicSwordWork->stretch.vy;
            g_MagicEdges[effect->startFrame][0].vz = g_MagicSwordWork->middle[0].vz + g_MagicSwordWork->stretch.vz;
            g_MagicEdges[effect->startFrame][1].vx = g_MagicSwordWork->middle[1].vx + g_MagicSwordWork->stretch.vx * 2;
            g_MagicEdges[effect->startFrame][1].vy = g_MagicSwordWork->middle[1].vy + g_MagicSwordWork->stretch.vy * 2;
            g_MagicEdges[effect->startFrame][1].vz = g_MagicSwordWork->middle[1].vz + g_MagicSwordWork->stretch.vz * 2;
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawEdge)];
            child->startFrame = effect->frame * EDGES_PER_FRAME + i - 1;
            child->frame = EDGES_PER_FRAME - i;
            child->edge = g_MagicEdges[effect->startFrame];
            effect->startFrame++;
        }
    } else {
        g_MagicEdges[effect->startFrame][0].vx = g_MagicSwordWork->now[0].vx;
        g_MagicEdges[effect->startFrame][0].vy = g_MagicSwordWork->now[0].vy;
        g_MagicEdges[effect->startFrame][0].vz = g_MagicSwordWork->now[0].vz;
        g_MagicEdges[effect->startFrame][1].vx = g_MagicSwordWork->now[1].vx;
        g_MagicEdges[effect->startFrame][1].vy = g_MagicSwordWork->now[1].vy;
        g_MagicEdges[effect->startFrame][1].vz = g_MagicSwordWork->now[1].vz;
        effect->startFrame++;
    }
    if (++effect->frame >= SWING_LENGTH) {
        effect->startFrame = EFFECT_DONE;
    }
}

// Stops the animations of the targets, or lets them go on.
void MagicToggleTargets(void) {
    s32 i;

    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        if ((g_MagicTargets >> i) & 1) {
            g_BattleActorStates[i].flags ^= ACTOR_FROZEN;
        }
    }
}

// Odin on his horse: rises through the sky, comes down, strikes once as he runs and twice more, leaves.
void MagicUpdateRide(void) {
    MagicOdinEffect* effect = CURRENT_EFFECT;
    BattleEvent* event;
    MagicOdinEffect* child;
    s32 frame;
    s32 i;
    SVECTOR unused; // the original reserves this space

    if (g_MagicSwordGlows) {
        frame = g_MagicSwordPulse % SWORD_PULSE_FRAMES;
        g_MagicSword.color = ((rsin((frame << 12) / SWORD_PULSE_FRAMES) << 10) >> 12) + 0x400;
        SetRotMatrix(&g_BattleModels[EFFECT_MODEL_SLOT].bones[ODIN_SWORD_BONE].m);
        SetTransMatrix(&g_BattleModels[EFFECT_MODEL_SLOT].bones[ODIN_SWORD_BONE].m);
        SetFarColor(0, 0, 0);
        g_BattlePrim = MagicAddGlowPrims(&g_MagicSword, g_CurrentDb->ot, 12, g_BattlePrim);
    }
    if (g_BattlePaused) {
        return;
    }
    frame = effect->frame;
    if (frame < SKY_LENGTH) {
        // nothing to do yet
    } else if ((frame -= SKY_LENGTH) < LOAD_LENGTH) {
        if (frame == 0) {
            event = BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_START);
            event->pos.vx = 0;
            event->pos.vy = -30000;
            event->pos.vz = 0;
            event->u.rotY = g_MagicStageRotation.vy + 0x800;
            g_MagicRider->colorR = 0;
            g_MagicRider->colorG = 0;
            g_MagicRider->colorB = 0;
            g_MagicSwordGlows = 1;
            g_MagicRider->blendAlpha = 0x1000;
            g_MagicRider->scale = 0x200;
        }
    } else if ((frame -= LOAD_LENGTH) < WAIT_LENGTH) {
        if (frame == 0) {
            g_MagicRider->scale = 0x1000;
            g_MagicRider->blendAlpha = 0;
            g_MagicRiderPos.vy = -5000;
            g_MagicRiderPos.vz = -4500;
        }
        g_MagicSwordPulse++;
    } else if ((frame -= WAIT_LENGTH) < RISE_LENGTH) {
        if (frame == 0) {
            effect->speed = -150;
        }
        if (frame < 15) {
            MagicSpawnGlints(3);
        }
        g_MagicRiderPos.vy += effect->speed;
        g_MagicRiderPos.vz += 100;
        g_MagicSwordPulse++;
        effect->speed += 5;
    } else if ((frame -= RISE_LENGTH) < RUN_LENGTH) {
        if (frame == 0) {
            g_MagicRiderPos.vy = -300;
            g_MagicRiderPos.vz = -3000;
        }
        if (frame < RUN_SWING_FRAME + SWING_LENGTH) {
            if (g_MagicRiderPos.vy < 0) {
                g_MagicRiderPos.vy += 15;
                g_MagicRiderPos.vz += 300;
            }
            g_MagicSwordPulse++;
        }
        if (frame == RUN_SWING_FRAME) {
            BattleEffectRegister(MagicSpawnGhosts);
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSword)];
            child->startFrame = 0;
        }
    } else if ((frame -= RUN_LENGTH) < STROKE_LENGTH || (frame -= STROKE_LENGTH) < STROKE_LENGTH) {
        // the same stroke twice
        if (frame == 0) {
            g_MagicRiderPos.vy = -150;
            g_MagicRiderPos.vz = 0;
        }
        if (frame < SWING_LENGTH) {
            if (g_MagicRiderPos.vy < 0) {
                g_MagicRiderPos.vy += 15;
                g_MagicRiderPos.vz += 300;
            }
            g_MagicSwordPulse++;
        }
        if (frame == 0) {
            BattleEffectRegister(MagicSpawnGhosts);
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSword)];
            child->startFrame = 0;
        }
    } else if ((frame -= STROKE_LENGTH) < g_MagicCutLength) {
        if (frame == 0) {
            g_MagicRider->specialFlags |= BATTLE_MODEL_INACTIVE;
            g_MagicSwordGlows = 0;
        }
        effect->frame++;
        return;
    } else if ((frame -= g_MagicCutLength) < LEAVE_LENGTH) {
        if (frame == 0) {
            g_MagicRider->specialFlags &= ~(BATTLE_MODEL_INACTIVE | BATTLE_MODEL_NO_CURSOR);
            g_MagicSwordGlows = 1;
            g_MagicRiderPos.vy = -1600;
            g_MagicRiderPos.vz = 0;
        }
        if (frame < LEAVE_JUMP_FRAME) {
            g_MagicRiderPos.vy += 200;
        } else if (frame == LEAVE_JUMP_FRAME) {
            effect->speed = -500;
            g_MagicRider->colorR = g_MagicRider->colorG = g_MagicRider->colorB = 0;
            g_MagicRider->blendAlpha = 0;
            for (i = 0; i < g_MagicRider->numBones; i++) {
                g_MagicRider->boneFlags[i] = MODEL_SEMI_TRANS;
            }
        } else {
            g_MagicRider->blendAlpha = ((frame - LEAVE_JUMP_FRAME) << 12) / (LEAVE_LENGTH - LEAVE_JUMP_FRAME);
            g_MagicRiderPos.vy += effect->speed;
            effect->speed += 50;
        }
        g_MagicRiderPos.vz += 500;
        if (frame != 0) {
            g_MagicShadowMatrix.t[0] = g_MagicRiderPos.vx;
            g_MagicShadowMatrix.t[1] = 0;
            g_MagicShadowMatrix.t[2] = g_MagicRiderPos.vz - 1000;
            CompMatrix(&g_MagicView, &g_MagicShadowMatrix, &g_MagicRideWork->matrix);
            SetRotMatrix(&g_MagicRideWork->matrix);
            SetTransMatrix(&g_MagicRideWork->matrix);
            g_BattlePrim = BattleModelAddPrims(&g_MagicShadow, g_CurrentDb->otShadow, 0, g_BattlePrim);
        }
        if (frame == LEAVE_LENGTH - 1) {
            BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_END);
        }
        g_MagicSwordPulse++;
    } else {
        effect->startFrame = EFFECT_DONE;
    }
    ApplyMatrixSV(&g_MagicStageMatrix, &g_MagicRiderPos, &g_MagicRideWork->vector);
    g_MagicRider->rootTrans.vx = g_MagicStageMatrix.t[0] + g_MagicRideWork->vector.vx;
    g_MagicRider->rootTrans.vy = g_MagicStageMatrix.t[1] + g_MagicRideWork->vector.vy;
    g_MagicRider->rootTrans.vz = g_MagicStageMatrix.t[2] + g_MagicRideWork->vector.vz;
    effect->frame++;
}
