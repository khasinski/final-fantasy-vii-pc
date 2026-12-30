//! PSYQ=3.3 CC1=2.6.3
#include "titan.h"
#include "titan_shards.h"
#include "summon_camera.h"

extern RECT g_MagicGroundRect;
extern SVECTOR g_MagicFirstGround;
extern SVECTOR g_MagicSecondGround;
extern u32 g_MagicTextures[];
extern RECT g_MagicMaskRect;
extern u32 g_MagicMaskTexel[];
extern s16 g_MagicCameraScriptA[];
extern s16 g_MagicCameraScriptB[];

#define SUMMON_DISTANCE 3000

#define FACE_WORK ((FaceWork*)PSX_SCRATCHPAD(0x000))

// Titan breaks through the ground, comes out of the pit, lifts the ground under the enemies and turns it over.
// The acts without code only let the time pass.
void MagicUpdateSequence(void) {
    MagicTitanEffect* effect = CURRENT_EFFECT;
    MagicTitanEffect* added;
    BattleEvent* event;
    s32 frame;
    s32 i;

    if (!g_BattlePaused) {
        frame = effect->frame;
        if (frame < 4) {
            if (frame == 3) {
                MagicRenderGround(&g_MagicFirstGround, &g_MagicGroundRect);
            }
        } else if ((frame -= 4) < 15) {
            if (frame == 0) {
                BattleEffectRegister(MagicBreakGround);
                MagicSetShake(10, 0);
                BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x149, 0x14A, 0x14B);
            }
            if (frame == 10) {
                MagicSetShake(0, 0);
            }
        } else if ((frame -= 15) < 25) {
            if (frame == 0) {
                event = BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_START);
                event->pos.vx = g_MagicPos.vx;
                event->pos.vy = 0;
                event->pos.vz = g_MagicPos.vz;
                event->u.rotY = g_MagicPlaceAngle.vy ^ 0x800;
                BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x14C, 0x14D, 0x14E);
            }
        } else if ((frame -= 25) < 20) {
            // wait
        } else if ((frame -= 20) < 15) {
            if (frame == 10) {
                MagicSetShake(10, 0);
            }
        } else if ((frame -= 15) < 10) {
            // wait
        } else if ((frame -= 10) < 10) {
            if (frame == 9) {
                MagicRenderGround(&g_MagicSecondGround, &g_MagicGroundRect);
            }
        } else if ((frame -= 10) < 30) {
            if (frame == 0) {
                added = &g_BattleEffectSlots[BattleEffectRegister(MagicTurnGround)];
                added->pos.vx = 0;
                added->pos.vy = 0;
                added->pos.vz = PLATE_EDGE;
            }
            if (frame == 10) {
                MagicSetShake(0, 0);
            }
        } else if ((frame -= 30) < 5) {
            // wait
        } else if ((frame -= 5) < 15) {
            if (frame == 0) {
                BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_END);
                BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x14F, 0x150, 0x151);
            }
        } else if ((frame -= 15) < 10) {
            // wait
        } else if ((frame -= 10) < 5) {
            // wait
        } else if ((frame -= 5) < 15) {
            if (frame == 0) {
                for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                    if ((g_MagicTargets >> i) & 1) {
                        g_BattleModels[i].rootTrans = g_MagicTargetPos[i];
                        g_BattleModels[i].rootRot.vx = 0;
                    }
                }
                MagicSetShake(100, 6);
                BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x152, 0x153, 0x154);
            }
        } else if ((frame -= 20) < 20) { // five frames later than the act before ends
            if (frame == 0) {
                for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                    if ((g_MagicHitTargets >> i) & 1) {
                        BattleQueueTargetImpact(i);
                    }
                }
            }
        } else {
            MagicSetShake(0, 0);
            g_BattleStageHideFlags = 0;
            effect->startFrame = EFFECT_DONE;
        }
        effect->frame++;
    }
}

// The stones fly off along the normals of their faces.
void MagicAimStones(void) {
    FaceWork* work = FACE_WORK;
    s32* model = g_MagicGroundModel;
    u8* pool = (u8*)g_MagicStoneVertices;
    ModelFacePtr face;
    MagicShard* stone;
    SVECTOR* a;
    SVECTOR* b;
    SVECTOR* c;
    u8* faces;
    s32 size;
    s32 count;
    s32 i;

    size = *model / 4 * 4;
    faces = MODEL_POOL(model);
    face.list = (s16*)(size + faces); // in one step, or by words from the model, it compiles to other code
    stone = g_MagicStones;
    count = *face.list;
    face.list += 2;
    for (i = 0; i < count; i++) {
        stone->pos.vx = stone->pos.vy = stone->pos.vz = 0;
        a = MODEL_VERTEX(pool, face.ft3->v0);
        b = MODEL_VERTEX(pool, face.ft3->v1);
        c = MODEL_VERTEX(pool, face.ft3->v2);
        work->edges[0].vx = b->vx - a->vx;
        work->edges[0].vy = b->vy - a->vy;
        work->edges[0].vz = b->vz - a->vz;
        work->edges[1].vx = c->vx - b->vx;
        work->edges[1].vy = c->vy - b->vy;
        work->edges[1].vz = c->vz - b->vz;
        OuterProduct0(&work->edges[0], &work->edges[1], &work->normal);
        while (TOO_LONG_TO_NORMALIZE(work->normal.vx) || TOO_LONG_TO_NORMALIZE(work->normal.vy) ||
               TOO_LONG_TO_NORMALIZE(work->normal.vz)) {
            work->normal.vx >>= 1;
            work->normal.vy >>= 1;
            work->normal.vz >>= 1;
        }
        VectorNormal(&work->normal, &work->normal);
        stone->velocity.vx = (-work->normal.vx * 200) >> 12;
        stone->velocity.vy = (-work->normal.vy * 200) >> 12;
        stone->velocity.vz = (-work->normal.vz * 200) >> 12;
        stone->fade = 0;
        stone->rotation.vx = stone->rotation.vy = stone->rotation.vz = 0;
        stone->spin.vx = rand() & 0xFF;
        stone->spin.vy = rand() & 0xFF;
        stone->spin.vz = rand() & 0xFF;
        stone++;
        face.ft3++;
    }
}

// The pieces of the plate fly up and away from the edge on which it has turned, those with four corners faster. Their
// y is positive: the plate lies upside down when it breaks.
void MagicAimPieces(void) {
    s32 size = g_MagicPlateModel[0];
    MagicShard* piece = g_MagicPieces;
    ModelFacePtr face;
    SVECTOR* corner;
    s32 count;
    s32 i;
    u8* pool = (u8*)g_MagicPlateVertices;

    face.list = (s16*)(pool + size);
    count = *face.list;
    face.list += 2;
    for (i = 0; i < count; i++) {
        corner = MODEL_VERTEX(pool, face.ft3->v0);
        piece->pos.vx = piece->pos.vy = piece->pos.vz = 0;
        piece->velocity.vx = corner->vx >> 5;
        piece->velocity.vy = rand() % 190 + 10;
        piece->velocity.vz = corner->vz >> 5;
        piece->rotation.vx = piece->rotation.vy = piece->rotation.vz = 0;
        piece->spin.vx = rand() & 0xFF;
        piece->spin.vy = rand() & 0xFF;
        piece->spin.vz = rand() & 0xFF;
        piece->fade = 0;
        piece++;
        face.ft3++;
    }
    count = *face.list;
    face.list += 2;
    for (i = 0; i < count; i++) {
        corner = MODEL_VERTEX(pool, face.ft4->v0);
        piece->pos.vx = piece->pos.vy = piece->pos.vz = 0;
        piece->velocity.vx = corner->vx >> 4;
        piece->velocity.vy = rand() % 190 + 10;
        piece->velocity.vz = corner->vz >> 4;
        piece->rotation.vx = piece->rotation.vy = piece->rotation.vz = 0;
        piece->spin.vx = rand() & 0xFF;
        piece->spin.vy = rand() & 0xFF;
        piece->spin.vz = rand() & 0xFF;
        piece->fade = 0;
        piece++;
        face.ft4++;
    }
}

// Places the scene 3000 before the middle of the targets, on the side of the caster.
void MagicStart(s32 targets, s32 caster) {
    SVECTOR center;
    MATRIX unused[2]; // the original reserves this space
    s32 i;
    s32 j;

    BattleSetLoadTimToVram(g_MagicTextures, 0, 0, 0);
    BattleEnqueueLoadImage(&g_MagicMaskRect, g_MagicMaskTexel);
    g_MagicPos.vx = g_MagicPos.vy = 0;
    g_MagicHitTargets = targets;
    BattleEntityGetCenter(targets, &center);
    if (center.vz < g_BattleModels[caster].rootTrans.vz) {
        g_MagicPos.vz = center.vz + SUMMON_DISTANCE;
        g_MagicPlaceAngle.vy = 0x800;
    } else {
        g_MagicPos.vz = center.vz - SUMMON_DISTANCE;
    }
    RotMatrixYXZ(&g_MagicPlaceAngle, &g_MagicView);
    MagicAimStones();
    MagicAimPieces();
    BattleEffectRegister(MagicUpdateSequence);
    // Those who stand where a target does go down with it.
    g_MagicTargets = g_BattleHitTargetMask;
    for (i = START_ENEMY; i < NUM_BATTLE_ACTOR; i++) {
        g_MagicTargetPos[i] = g_BattleModels[i].rootTrans;
        if (!((g_BattleHitTargetMask >> i) & 1)) {
            for (j = START_ENEMY; j < NUM_BATTLE_ACTOR; j++) {
                if (i != j && ((g_BattleHitTargetMask >> j) & 1) &&
                    g_BattleModels[i].rootTrans.vx == g_BattleModels[j].rootTrans.vx &&
                    g_BattleModels[i].rootTrans.vz == g_BattleModels[j].rootTrans.vz) {
                    g_MagicTargets |= 1 << i;
                }
            }
        }
    }
    if (rand() & 0x100) {
        MagicSpawnCamera(g_MagicCameraScriptA, &g_MagicView, caster);
    } else {
        MagicSpawnCamera(g_MagicCameraScriptB, &g_MagicView, caster);
    }
    g_BattleStageHideFlags |= STAGE_HIDE_RAIN;
    // Left from a debugging print.
    ((void (*)())SysNop)(g_MagicHitTargets, g_BattleHitTargetMask, g_MagicTargets);
}
