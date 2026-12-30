//! PSYQ=3.3 CC1=2.6.3
#include "satan.h"
#include "draw_model.h"
#include "satan_ground.h"
#include "geometry.h"

// Draws a spirit and its trail. When it gets near its first target it turns towards the second, level at first and then
// slowly upwards.
void MagicDrawSpirit(void) {
    SVECTOR unusedRotation; // the original reserves this space
    MATRIX m;
    VECTOR scale;
    VECTOR ahead;
    VECTOR unused; // the original reserves this space
    SVECTOR target;
    SatanEffect* effect = CURRENT_EFFECT;
    SatanSpirit* spirit = &g_MagicSpirits[effect->timer];
    SatanQueue* trail = &g_MagicQueues[effect->timer];
    ModelRenderDesc* desc;
    s32 i;
    s32 item;
    s32 size;
    u8 light;

    if (!g_BattlePaused) {
        MagicMoveSpirit(spirit);
        g_MagicTrails[effect->timer][trail->head] = spirit->pos;
        MagicPushQueue(trail, &g_MagicTrails[effect->timer][trail->head]);
    }
    switch (effect->phase) {
    case 0:
        if (spirit->flags & SPIRIT_ARRIVED) {
            ApplyMatrixSV(&g_MagicGroundMatrix, &g_MagicPaths[effect->path].secondTarget, &target);
            target.vx += g_MagicGroundMatrix.t[0];
            target.vy += g_MagicGroundMatrix.t[1];
            target.vz += g_MagicGroundMatrix.t[2];
            ahead.vx = target.vx - spirit->pos.vx;
            ahead.vy = 0;
            ahead.vz = target.vz - spirit->pos.vz;
            VectorNormal(&ahead, &ahead);
            i = 1200; // how far ahead; the original takes the counter of the trail for it too
            spirit->target.vx = spirit->pos.vx + FIXED_MUL(ahead.vx, i);
            spirit->target.vy = spirit->pos.vy;
            spirit->target.vz = spirit->pos.vz + FIXED_MUL(ahead.vz, i);
            spirit->maxTurn = g_MagicPaths[effect->path].secondMaxTurn;
            spirit->flags |= SPIRIT_ARRIVAL_SEEN;
            effect->phase = 1;
        }
        break;
    case 1:
        spirit->target.vy -= 5;
        break;
    }
    m = g_MagicGroundMatrix;
    MulMatrix2(&spirit->rotation, &m);
    m.t[0] = spirit->pos.vx;
    m.t[1] = spirit->pos.vy;
    m.t[2] = spirit->pos.vz;
    scale.vx = scale.vy = scale.vz = effect->scale;
    ScaleMatrix(&m, &scale);
    CompMatrix(&g_BattleWorldView.m, &m, &m);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    desc = SCRATCH_MODEL;
    desc->model = g_MagicSpiritModel;
    desc->flags = MODEL_DEPTH_CUE | MODEL_SEMI_TRANS;
    desc->uvOffset = 0;
    desc->tpage = 0;
    desc->clut = 0;
    if (effect->frame >= 43) {
        item = effect->frame - 43; // frames of the fade so far
        desc->color = item * 341;
        light = 64 - item * 5;
    } else {
        desc->color = 0;
        light = 64;
    }
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(desc, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicTrailSprite.color.r = g_MagicTrailSprite.color.g = g_MagicTrailSprite.color.b = light;
    item = trail->tail;
    size = 8000;
    for (i = 0; i < trail->count; i++) {
        if (item >= SATAN_TRAIL_LENGTH) {
            item = 0;
        }
        g_MagicTrailSprite.frameIndex = i * 2;
        BattleSetBillboardMatrix(trail->items[item], size, -(size >> 4));
        item++;
        g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicTrailSprite, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    }
    if (effect->frame >= 55) {
        effect->state = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// Lets the spirits go, each at its own time.
void MagicThrowSpirits(void) {
    SVECTOR pos;
    VECTOR direction;
    SatanEffect* effect;
    SatanEffect* added;
    s32 i;
    s32 spirit;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->frame >= 0 && effect->frame < 10) {
        spirit = g_MagicSpiritCount;
        for (i = 0; i < SATAN_SPIRITS; i++) {
            if (g_MagicPaths[i].frame == effect->frame) {
                g_MagicPaths[i].frame = -1;
                added = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSpirit)];
                added->scale = 7045;
                added->path = i;
                added->phase = 0;
                added->timer = spirit;
                g_MagicSpirits[spirit].flags |= SPIRIT_LIMIT_TURN;
                ApplyMatrixSV(&g_MagicGroundMatrix, &g_MagicPaths[i].start, &pos);
                g_MagicSpirits[spirit].pos.vx = pos.vx + g_MagicGroundMatrix.t[0];
                g_MagicSpirits[spirit].pos.vy = pos.vy + g_MagicGroundMatrix.t[1];
                g_MagicSpirits[spirit].pos.vz = pos.vz + g_MagicGroundMatrix.t[2];
                ApplyMatrixSV(&g_MagicGroundMatrix, &g_MagicPaths[i].target, &pos);
                g_MagicSpirits[spirit].target.vx = pos.vx + g_MagicGroundMatrix.t[0];
                g_MagicSpirits[spirit].target.vy = pos.vy + g_MagicGroundMatrix.t[1];
                g_MagicSpirits[spirit].target.vz = pos.vz + g_MagicGroundMatrix.t[2];
                VectorNormal(&g_MagicPaths[i].direction, &direction);
                ApplyMatrixLV(&g_MagicGroundMatrix, &direction, &g_MagicSpirits[spirit].direction);
                g_MagicSpirits[spirit].maxTurn = g_MagicPaths[i].maxTurn;
                g_MagicSpirits[spirit].speed = g_MagicPaths[i].speed;
                g_MagicSpirits[spirit].nearDistance = 1200;
                ApplyMatrixLV(&g_MagicGroundMatrix, &g_MagicSpiritFront, &g_MagicSpirits[spirit].front);
                g_MagicTrails[spirit][0] = g_MagicSpirits[spirit].pos;
                MagicPushQueue(&g_MagicQueues[spirit], &g_MagicTrails[spirit][0]);
                spirit++;
            }
        }
        g_MagicSpiritCount = spirit;
    }
    if (effect->frame >= 12) {
        effect->state = EFFECT_DONE;
    }
    effect->frame++;
}

#define PULL_CLOSER(pos)                                                                                               \
    VectorNormal(&(pos), &normal);                                                                                     \
    (pos).vx += FIXED_MUL(closer, normal.vx);                                                                          \
    (pos).vy += FIXED_MUL(closer, normal.vy);                                                                          \
    (pos).vz += FIXED_MUL(closer, normal.vz)

// The eyes of the face flash: two glows, always turned to the camera and a little before the face.
void MagicDrawGlows(void) {
    SVECTOR rotation;
    MATRIX m;
    VECTOR scale;
    VECTOR left;
    VECTOR right;
    VECTOR normal;
    SatanEffect* effect;
    ModelRenderDesc* desc;
    s32 closer;

    rotation.vx = 0;
    rotation.vy = 0;
    rotation.vz = 0;
    effect = CURRENT_EFFECT;
    RotMatrix(&rotation, &m);
    left.vx = -870;
    left.vy = -1370;
    left.vz = -970;
    right.vx = 870;
    right.vy = -1370;
    right.vz = -970;
    scale.vx = scale.vy = scale.vz = effect->scale;
    ScaleMatrix(&m, &scale);
    ApplyMatrixLV(&g_MagicGroundMatrix, &left, &left);
    ApplyMatrixLV(&g_MagicGroundMatrix, &right, &right);
    left.vx += g_MagicGroundMatrix.t[0];
    left.vy += g_MagicGroundMatrix.t[1];
    left.vz += g_MagicGroundMatrix.t[2];
    right.vx += g_MagicGroundMatrix.t[0];
    right.vy += g_MagicGroundMatrix.t[1];
    right.vz += g_MagicGroundMatrix.t[2];
    ApplyMatrixLV(&g_BattleWorldView.m, &left, &left);
    ApplyMatrixLV(&g_BattleWorldView.m, &right, &right);
    left.vx += g_BattleWorldView.m.t[0];
    left.vy += g_BattleWorldView.m.t[1];
    left.vz += g_BattleWorldView.m.t[2];
    right.vx += g_BattleWorldView.m.t[0];
    right.vy += g_BattleWorldView.m.t[1];
    right.vz += g_BattleWorldView.m.t[2];
    closer = -(effect->scale >> 3);
    PULL_CLOSER(left);
    PULL_CLOSER(right);
    SetRotMatrix(&m);
    desc = SCRATCH_MODEL;
    SET_MODEL_DESC(desc, g_MagicGlowModel, MODEL_DEPTH_CUE | MODEL_SEMI_TRANS, 0, 0, 0);
    SetFarColor(0, 0, 0);
    m.t[0] = left.vx;
    m.t[1] = left.vy;
    m.t[2] = left.vz;
    SetTransMatrix(&m);
    g_MagicPrimBuffer = BattleModelAddPrims(desc, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    m.t[0] = right.vx;
    m.t[1] = right.vy;
    m.t[2] = right.vz;
    SetTransMatrix(&m);
    g_MagicPrimBuffer = BattleModelAddPrims(desc, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 12) {
        effect->state = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->frame < 4) {
            effect->scale += effect->path;
        } else {
            effect->scale >>= 1;
        }
        effect->frame++;
    }
}

// Draws the ground of the stage from above into the texture of the face that rises out of it. The face
// reaches further to the front (-Z) than to the back, so its middle is 5 texels off that of the texture.
void MagicRenderGround(RECT* rect) {
    SVECTOR rotation;
    MATRIX m;
    VECTOR scale;
    s32 ox;
    s32 oy;
    s32 scaleX = 23; // units of the ground for a texel
    s32 scaleZ = 28;
    GroundWork* work;

    if (g_MagicSceneFlipped) {
        rotation.vx = 0x400;
        rotation.vy = 0x800;
        rotation.vz = 0;
        m.t[0] = g_MagicGroundMatrix.t[0] / scaleX;
        m.t[1] = -(g_MagicGroundMatrix.t[2] / scaleZ) - 5;
    } else {
        rotation.vx = 0x400;
        rotation.vy = 0;
        rotation.vz = 0;
        m.t[0] = -(g_MagicGroundMatrix.t[0] / scaleX);
        m.t[1] = g_MagicGroundMatrix.t[2] / scaleZ - 5;
    }
    m.t[2] = 0x200;
    RotMatrix(&rotation, &m);
    scale.vx = 0x1000 / scaleX;
    scale.vy = 1;
    scale.vz = 0x1000 / scaleZ;
    ScaleMatrix(&m, &scale);
    SetDrawEnv(&g_MagicDrawEnv, &g_Db[g_DbIndex ^ 1].draw);
    AddPrim(&g_CurrentDb->otFront[1], &g_MagicDrawEnv);
    AddPrim(&g_CurrentDb->otFront[1], &g_MagicGroundMask);
    ReadGeomOffset(&ox, &oy);
    SetGeomOffset(rect->w / 2, rect->h / 2);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    work = GROUND_WORK;
    work->model = (s32*)g_BattleStageFirstPart;
    work->otLen = 0;
    work->flags = GROUND_BOTH_SIDES;
    work->prim = g_MagicPrimBuffer;
    work->ot = &g_CurrentDb->otFront[1];
    SetFarColor(g_BattleStageTint.color.r, g_BattleStageTint.color.g, g_BattleStageTint.color.b);
    g_MagicPrimBuffer = MagicAddGround(work, 0x200);
    SetGeomOffset(ox, oy);
    AddPrim(&g_CurrentDb->otFront[1], &g_MagicGroundClear);
    SetDrawArea(&g_MagicDrawArea, rect);
    AddPrim(&g_CurrentDb->otFront[1], &g_MagicDrawArea);
    g_MagicDrawOffsetPos[0] = rect->x;
    g_MagicDrawOffsetPos[1] = rect->y;
    SetDrawOffset(&g_MagicDrawOffset, g_MagicDrawOffsetPos);
    AddPrim(&g_CurrentDb->otFront[1], &g_MagicDrawOffset);
}
