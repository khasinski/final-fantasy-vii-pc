//! PSYQ=3.3 CC1=2.6.3
#include "satan.h"
#include "satan_grid.h"
#include "summon_camera.h"
#include "geometry.h"

#define RISE_FRAMES 16
#define OPEN_FRAMES 16
// Heights are scales, 0x1000 is the size of the model.
#define RISE_SPEED 219
#define FULL_HEIGHT 3510 // about RISE_FRAMES * RISE_SPEED
#define GROUND_BACK 3416 // from the middle to the edge at +Z, like GRID_LEFT and GRID_FRONT

// What the ground does, one after the other. On the caster alone it breaks up right after the glow.
enum { GROUND_RISE, GROUND_GLOW, GROUND_OPEN, GROUND_SPIRITS, GROUND_BREAK, GROUND_GONE, GROUND_END };

SVECTOR g_MagicModelPos[NUM_BATTLE_ACTOR];
u8 g_MagicModelFlags[NUM_BATTLE_ACTOR];
extern s32 g_MagicSkullRestModel[];
#undef g_MagicSkullRest
#define g_MagicSkullRest ((SVECTOR*)(g_MagicSkullRestModel + 1)) // those in the model
extern s32 g_MagicSkullOpenModel[];
#undef g_MagicSkullOpen
#define g_MagicSkullOpen ((SVECTOR*)(g_MagicSkullOpenModel + 1)) // the face with its mouth open
SVECTOR g_MagicSkullDiff[SKULL_VERTICES];
extern RECT g_MagicGroundRect;
extern s16 g_MagicCameraScript[];

// Stands the models on the face that rises out of the ground; "scale" is the scale of its height.
void MagicPlaceModels(GroundWork* work, s32 scale) {
    s32 minX;
    s32 maxX;
    s32 minZ;
    s32 maxZ;
    s32 i;
    s32 lift;
    BattleModelSub* root;
    SVECTOR* pos;

    work->model = g_MagicSkullModel;
    work->flags = g_MagicSceneFlipped;
    if (g_MagicSceneFlipped) {
        minX = g_MagicGroundMatrix.t[0] - GRID_LEFT;
        maxX = g_MagicGroundMatrix.t[0] + GRID_LEFT;
        minZ = g_MagicGroundMatrix.t[2] - GROUND_BACK;
        maxZ = g_MagicGroundMatrix.t[2] + GRID_FRONT;
    } else {
        minX = g_MagicGroundMatrix.t[0] - GRID_LEFT;
        maxX = g_MagicGroundMatrix.t[0] + GRID_LEFT;
        minZ = g_MagicGroundMatrix.t[2] - GRID_FRONT;
        maxZ = g_MagicGroundMatrix.t[2] + GROUND_BACK;
    }
    g_BattleTrianglesDrawn = g_BattleTrianglesTested = 0;
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        // The root has the layout of a BattleModelSub. Reached as rootTrans of the BattleModel, it gives other code.
        root = MODEL_ROOT(g_BattleModels[i]);
        pos = &root->trans;
        if (root->trans.vx >= minX && root->trans.vx <= maxX && root->trans.vz >= minZ && root->trans.vz <= maxZ) {
            MagicFindGround(work, pos);
            if (work->found) {
                work->point.vy = g_MagicModelPos[i].vy;
                lift = FIXED_MUL(MagicVerticalDistance(&work->point, &work->corner, &work->normal), scale);
                g_BattleModels[i].rootTrans.vy = g_MagicModelPos[i].vy - lift;
                if (lift) {
                    g_BattleModels[i].specialFlags |= BATTLE_MODEL_NO_SHADOW;
                } else if (!(g_MagicModelFlags[i] & BATTLE_MODEL_NO_SHADOW)) {
                    g_BattleModels[i].specialFlags &= ~BATTLE_MODEL_NO_SHADOW;
                }
            }
        }
    }
}

#define PLAY_TARGET_SOUND(sound) BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(g_MagicTargetMask), sound)

// The ground under the targets rises as a huge face: its eyes flash, its mouth opens and lets out the spirits, and
// it breaks into shards while the models on it come down again.
void MagicUpdateGround(void) {
    SVECTOR unusedRotation; // the original reserves this space
    MATRIX m;
    VECTOR scale;
    SatanEffect* effect = CURRENT_DETACHED;
    GroundWork* work = GROUND_WORK;
    SatanEffect* added;
    s32 height;
    s32 modelHeight;
    s32 depth;
    s32 weight;

    switch (effect->phase) {
    case GROUND_RISE:
        height = effect->timer * RISE_SPEED;
        modelHeight = (effect->timer + 1) * RISE_SPEED;
        depth = effect->timer << 8;
        if (!g_BattlePaused) {
            if (effect->timer == 0) {
                PLAY_TARGET_SOUND(332);
            }
            if (effect->timer < RISE_FRAMES) {
                break;
            }
            effect->phase = GROUND_GLOW;
            effect->timer = 0;
        } else {
            break;
        }
        // fallthrough
    case GROUND_GLOW:
        height = modelHeight = FULL_HEIGHT;
        depth = 0x1000;
        if (!g_BattlePaused) {
            if (effect->timer == 4) {
                added = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawGlows)];
                added->scale = 0;
                added->path = 3657;
                PLAY_TARGET_SOUND(393);
            }
            if (effect->timer == 21) {
                g_MagicFlags |= SCENE_WAITING | SCENE_FIRST_PART;
                effect->timer += 1;
            }
            if (effect->timer >= 32) {
                if (g_MagicFlags & SCENE_ON_CASTER) {
                    effect->phase = GROUND_BREAK;
                } else {
                    effect->phase = GROUND_OPEN;
                }
                effect->timer = 0;
            }
        }
        break;
    case GROUND_OPEN:
        height = modelHeight = FULL_HEIGHT;
        depth = 0x1000;
        if (!g_BattlePaused) {
            if (effect->timer == 1) {
                PLAY_TARGET_SOUND(331);
            }
            weight = effect->timer << 8;
            MagicCopySkullVerts(g_MagicSkullRest);
            gteMIMefunc(g_MagicSkullVerts, g_MagicSkullDiff, SKULL_VERTICES, weight);
            if (effect->timer < OPEN_FRAMES) {
                break;
            }
            effect->phase = GROUND_SPIRITS;
            effect->timer = 0;
        } else {
            break;
        }
        // fallthrough
    case GROUND_SPIRITS:
        height = modelHeight = FULL_HEIGHT;
        depth = 0x1000;
        if (!g_BattlePaused) {
            if (effect->timer == 0) {
                PLAY_TARGET_SOUND(421);
            }
            if (effect->timer == 6) {
                BattleEffectRegister(MagicThrowSpirits);
            }
            if (effect->timer >= 70) {
                effect->phase = GROUND_BREAK;
                effect->timer = 0;
            }
        }
        break;
    case GROUND_BREAK:
        height = FULL_HEIGHT;
        modelHeight = height - (effect->timer + 1) * 109;
        if (modelHeight < 0) {
            modelHeight = 0;
        }
        if (!g_BattlePaused) {
            if (effect->timer == 1) {
                PLAY_TARGET_SOUND(338);
            }
            if (effect->timer >= 33) {
                effect->phase = GROUND_GONE;
                effect->timer = 0;
            }
        }
        break;
    case GROUND_GONE:
        height = modelHeight = depth = 0;
        if (g_BattlePaused) {
            break;
        }
        if (effect->timer < 2) {
            break;
        }
        effect->phase = GROUND_END;
        effect->timer = 0;
        // fallthrough
    case GROUND_END:
        height = modelHeight = depth = 0;
        effect->state = EFFECT_DONE;
        g_MagicFlags |= SCENE_ENDING;
        break;
    }
    m = g_MagicGroundMatrix;
    scale.vx = scale.vz = 0x1000;
    scale.vy = height;
    ScaleMatrix(&m, &scale);
    work->model = g_MagicSkullModel;
    work->otLen = 12;
    work->ot = g_CurrentDb->ot;
    work->prim = g_MagicPrimBuffer;
    if (effect->phase < GROUND_BREAK) {
        CompMatrix(&g_BattleWorldView.m, &m, &m);
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        work->flags = GROUND_FADE_TO_GREY;
        work->grey = 0x80808080;
        g_MagicPrimBuffer = MagicAddGround(work, depth);
    } else {
        CompMatrix(&g_BattleWorldView.m, &m, &work->view);
        SetFarColor(0, 0, 0);
        g_MagicPrimBuffer = MagicAddShards(work, effect->timer + 4);
    }
    MagicPlaceModels(work, modelHeight);
    if (!(g_MagicFlags & SCENE_WAITING) && !g_BattlePaused) {
        effect->frame++;
        effect->timer++;
    }
}

// Runs the scene from the darkening of the stage to its end.
void MagicUpdateSatan(void) {
    SatanEffect* effect;
    SatanEffect* ground;
    s32 fade;
    s32 i;

    if (g_MagicFlags & SCENE_WAITING) {
        return;
    }
    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_DETACHED;
    switch (effect->phase) {
    case 0:
        if (effect->frame < 15) {
            break;
        }
        effect->phase = 1;
        // fallthrough
    case 1:
        ground = &g_BattleDetachedSlots[BattleDetachedRegister(MagicUpdateGround)];
        ground->center = effect->center;
        ground->phase = ground->timer = 0;
        effect->phase = 2;
        break;
    case 2:
        break;
    }
    if (g_MagicFlags & SCENE_ENDING) {
        g_MagicFlags &= ~SCENE_ENDING;
        effect->timer = effect->frame;
    }
    if (effect->frame < 16) {
        fade = 0;
    } else if (effect->frame >= 16 && effect->frame < 32) {
        g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
        fade = (effect->frame - 16) << 7;
    } else {
        if (effect->frame < effect->timer) {
            fade = 0x800;
        } else {
            fade = 0x800 - ((effect->frame - effect->timer) << 8);
        }
    }
    if (effect->frame == 41) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((1 << i) & g_MagicTargetMask) {
                BattleQueueTargetImpact(i);
            }
        }
    }
    if (effect->frame == 97 && !(g_MagicFlags & SCENE_ON_CASTER)) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((1 << i) & g_MagicTargetMask) {
                BattleQueueTargetImpact(i);
            }
        }
    }
    if (effect->frame >= effect->timer + 8) {
        if (!(g_MagicFlags & SCENE_ON_CASTER)) {
            for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                g_BattleModels[i].rootTrans.vy = g_MagicModelPos[i].vy;
                if (!(g_MagicModelFlags[i] & BATTLE_MODEL_NO_SHADOW)) {
                    g_BattleModels[i].specialFlags &= ~BATTLE_MODEL_NO_SHADOW;
                }
            }
        }
        fade = 0;
        effect->state = EFFECT_DONE;
        g_BattleMenuLocked = 0;
        g_MagicFlags |= SCENE_DONE | SCENE_SECOND_PART | SCENE_FIRST_PART;
    }
    g_BattleStageTint.level = fade;
    effect->frame++;
}

void MagicInitSatanScene(void) {
    SVECTOR rotation;
    SatanEffect* effect;
    GroundWork* work;
    s32 angle;
    s32 i;

    CURRENT_EFFECT->state = EFFECT_DONE;
    effect = &g_BattleDetachedSlots[BattleDetachedRegister(MagicUpdateSatan)];
    BattleEntityGetCenter(g_MagicTargetMask, &effect->center);
    effect->center.vy = 0;
    effect->phase = 0;
    effect->timer = 362;
    i = g_BattleModels[g_MagicCasterIndex].rootRot.vy; // not a counter here; gives the register of the original
    if (i >= 0x400 && i < 0xC00) {
        g_MagicSceneFlipped = 0;
    } else {
        g_MagicSceneFlipped = 1;
    }
    angle = g_MagicSceneFlipped << 11;
    rotation.vx = 0;
    rotation.vy = angle;
    rotation.vz = 0;
    RotMatrix(&rotation, &g_MagicGroundMatrix);
    g_MagicGroundMatrix.t[0] = effect->center.vx;
    g_MagicGroundMatrix.t[1] = 0;
    g_MagicGroundMatrix.t[2] = effect->center.vz;
    MagicRenderGround(&g_MagicGroundRect);
    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        g_MagicModelPos[i] = g_BattleModels[i].rootTrans;
        g_MagicModelFlags[i] = g_BattleModels[i].specialFlags;
    }
    work = GROUND_WORK;
    work->model = g_MagicSkullModel;
    MagicSortGround(work);
    MagicDiffSkullVerts(MODEL_VERTICES(g_MagicSkullModel), g_MagicSkullOpen, g_MagicSkullDiff);
    MagicInitSatanSpirits();
    MagicInitSatanQueues();
    work->ot = (OT_TYPE*)g_MagicSkullOpen; // also for SCENE_ON_CASTER, where the mouth stays shut
    MagicBreakGround(work);
    MagicSpawnCamera(g_MagicCameraScript, &g_MagicGroundMatrix, g_MagicCasterIndex);
}
