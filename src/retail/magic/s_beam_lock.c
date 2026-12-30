//! PSYQ=3.3 CC1=2.6.3
#include "s_beam.h"
#include "effect_prims.h"

#define LOCK_FRAMES 65

// The sight that locks on to a target. Its tasks use two fields of the slot in their own way: startFrame is the frame
// of their start, for MagicLockOnTargets the next target; rot is the place of the target for the lines, and for the
// reticle how far from it the two parts come in.

extern ModelRenderDesc g_MagicCornerModel;
extern MATRIX g_MagicCornerMat;
extern SpriteRenderDesc g_MagicReticleDesc;
extern MATRIX g_MagicReticleMat;
extern SVECTOR g_MagicSightStart; // in front of the camera
extern TILE g_MagicDarkTiles[2];

// Where the target is on the screen, and what else its tasks keep in the scratchpad
typedef struct {
    SVECTOR pos;
    s32 depth;
    s32 flag;
    DVECTOR screen;
} CrosshairWork;

typedef struct {
    s32 depth;
    s32 flag;
    DVECTOR screen;
    s32 offsetX;
    s32 offsetY;
} CornersWork;

typedef struct {
    DVECTOR screen;
    s32 depth;
    s32 flag;
    s32 offsetX;
    s32 offsetY;
} ReticleWork;

typedef struct {
    MATRIX camera;
    SVECTOR start;
} LockWork;

#define CROSSHAIR_WORK ((CrosshairWork*)PSX_SCRATCHPAD(0x000))
#define CORNERS_WORK ((CornersWork*)PSX_SCRATCHPAD(0x000))
#define RETICLE_WORK ((ReticleWork*)PSX_SCRATCHPAD(0x000))
#define LOCK_WORK ((LockWork*)PSX_SCRATCHPAD(0x000))

// Two lines across the screen. The point where they cross moves to the target, then they become shorter.
void MagicDrawCrosshair(void) {
    SBeamEffect* effect = CURRENT_EFFECT;
    SVECTOR* pos = &CROSSHAIR_WORK->pos;
    s32* depth = &CROSSHAIR_WORK->depth;
    s32* flag = &CROSSHAIR_WORK->flag;
    DVECTOR* screen = &CROSSHAIR_WORK->screen;
    LINE_F2* line;
    s32 frame = effect->frame;
    s32 step;
    s32 blend;
    s32 size;
    s32 low;
    s32 high;

    if (frame < 5) {
        blend = (frame << 12) / 5;
        size = 320;
        effect->pos.vx = pos->vx = (u32)(effect->rot.vx * blend + effect->pos.vx * (FP12_ONE - blend)) >> 12;
        effect->pos.vy = pos->vy = (u32)(effect->rot.vy * blend + effect->pos.vy * (FP12_ONE - blend)) >> 12;
        effect->pos.vz = pos->vz = (u32)(effect->rot.vz * blend + effect->pos.vz * (FP12_ONE - blend)) >> 12;
    } else {
        step = frame - 5;
        if (step < 5) {
            pos->vx = effect->rot.vx;
            pos->vy = effect->rot.vy;
            pos->vz = effect->rot.vz;
            size = -(step * 304) / 5 + 320;
        } else if (effect->startFrame + frame < LOCK_FRAMES) {
            size = 16;
            pos->vx = effect->rot.vx;
            pos->vy = effect->rot.vy;
            pos->vz = effect->rot.vz;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTransPers(pos, (s32*)screen, depth, flag);
    if (!(*flag & GTE_CLIP_FLAGS)) {
        line = g_MagicPrimBuffer;
        setlen(line, 3);
        PRIM_WORD(line->r0) = PRIM_LINE_F2 << 24 | 0xFFFFFF;
        line->x0 = line->x1 = screen->vx;
        low = screen->vy - size;
        if (low < 0) {
            low = 0;
        }
        line->y0 = low;
        high = screen->vy + size;
        if (high > VIEW_HEIGHT) {
            high = VIEW_HEIGHT;
        }
        line->y1 = high;
        AddPrim(&g_CurrentDb->otFront[1], line);
        line++;
        setlen(line, 3);
        PRIM_WORD(line->r0) = PRIM_LINE_F2 << 24 | 0xFFFFFF;
        line->y0 = line->y1 = screen->vy;
        low = screen->vx - size;
        if (low < 0) {
            low = 0;
        }
        line->x0 = low;
        high = screen->vx + size;
        if (high > VIEW_WIDTH) {
            high = VIEW_WIDTH;
        }
        line->x1 = high;
        AddPrim(&g_CurrentDb->otFront[1], line);
        g_MagicPrimBuffer = line + 1;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// Four corners, the first one and its mirror images, that close around the target, blink and stay.
void MagicDrawCorners(void) {
    SBeamEffect* effect = CURRENT_EFFECT;
    s32* depth = &CORNERS_WORK->depth;
    s32* flag = &CORNERS_WORK->flag;
    DVECTOR* screen = &CORNERS_WORK->screen;
    s32* offsetX = &CORNERS_WORK->offsetX;
    s32* offsetY = &CORNERS_WORK->offsetY;
    s32 frame = effect->frame;
    s32 step;
    s32 x;
    s32 y;

    if (frame < 5) {
        x = -(frame * 80) / 5 + 80;
        y = -(frame * 60) / 5 + 60;
    } else {
        step = frame - 5;
        if (step < 2) {
            x = 0;
            y = 0;
        } else {
            step = frame - 7;
            if (step < 6) {
                x = 0;
                y = 0;
                if (step & 1) {
                    if (!g_BattlePaused) {
                        effect->frame++;
                    }
                    return;
                }
            } else if (effect->startFrame + frame < LOCK_FRAMES) {
                x = 0;
                y = 0;
            } else {
                effect->startFrame = EFFECT_DONE;
                return;
            }
        }
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTransPers(&effect->pos, (s32*)screen, depth, flag);
    if (!(*flag & GTE_CLIP_FLAGS)) {
        ReadGeomOffset(offsetX, offsetY);
        screen->vx -= *offsetX;
        screen->vy -= *offsetY;
        g_MagicCornerMat.t[0] = (screen->vx + x) * 8;
        g_MagicCornerMat.t[1] = (screen->vy - y) * 8;
        g_MagicCornerMat.t[2] = ReadGeomScreen() * 8;
        g_MagicCornerModel.flags = MODEL_DEPTH_CUE | MODEL_NO_CULL;
        SetRotMatrix(&g_MagicCornerMat);
        SetTransMatrix(&g_MagicCornerMat);
        g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicCornerModel, &g_CurrentDb->otFront[1], 0, g_MagicPrimBuffer);
        g_MagicCornerMat.t[0] = (screen->vx - x) * 8;
        g_MagicCornerModel.flags |= MODEL_MIRROR_X;
        SetTransMatrix(&g_MagicCornerMat);
        g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicCornerModel, &g_CurrentDb->otFront[1], 0, g_MagicPrimBuffer);
        g_MagicCornerMat.t[1] = (screen->vy + y) * 8;
        g_MagicCornerModel.flags |= MODEL_MIRROR_Y;
        SetRotMatrix(&g_MagicCornerMat);
        SetTransMatrix(&g_MagicCornerMat);
        g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicCornerModel, &g_CurrentDb->otFront[1], 0, g_MagicPrimBuffer);
        g_MagicCornerMat.t[0] = (screen->vx + x) * 8;
        g_MagicCornerModel.flags &= ~MODEL_MIRROR_X;
        SetRotMatrix(&g_MagicCornerMat);
        SetTransMatrix(&g_MagicCornerMat);
        g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicCornerModel, &g_CurrentDb->otFront[1], 0, g_MagicPrimBuffer);
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// The reticle: a frame, and a circle with four marks. They come from opposite sides and meet at the target.
void MagicDrawReticle(void) {
    SBeamEffect* effect = CURRENT_EFFECT;
    DVECTOR* screen = &RETICLE_WORK->screen;
    s32* depth = &RETICLE_WORK->depth;
    s32* flag = &RETICLE_WORK->flag;
    s32* offsetX = &RETICLE_WORK->offsetX;
    s32* offsetY = &RETICLE_WORK->offsetY;
    s32 frame = effect->frame;
    s32 x;
    s32 y;

    if (frame < 5) {
        x = effect->rot.vx + -effect->rot.vx * frame / 5;
        y = effect->rot.vy + -effect->rot.vy * frame / 5;
        x -= (rsin((frame << 11) / 5) * 50) >> 12;
        g_MagicReticleMat.m[0][0] = g_MagicReticleMat.m[1][1] = g_MagicReticleMat.m[2][2] = -(frame << 11) / 5 + 0x1000;
    } else if (effect->startFrame + effect->frame < LOCK_FRAMES) {
        x = 0;
        y = 0;
        g_MagicReticleMat.m[0][0] = g_MagicReticleMat.m[1][1] = g_MagicReticleMat.m[2][2] = 0x800;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTransPers(&effect->pos, (s32*)screen, depth, flag);
    if (!(*flag & GTE_CLIP_FLAGS)) {
        ReadGeomOffset(offsetX, offsetY);
        screen->vx -= *offsetX;
        screen->vy -= *offsetY;
        g_MagicReticleMat.t[0] = (screen->vx + x) * 8;
        g_MagicReticleMat.t[1] = (screen->vy + y) * 8;
        g_MagicReticleMat.t[2] = ReadGeomScreen() * 8;
        SetRotMatrix(&g_MagicReticleMat);
        SetTransMatrix(&g_MagicReticleMat);
        g_MagicReticleDesc.frameIndex = 0;
        g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicReticleDesc, &g_CurrentDb->otFront[1], 0, g_MagicPrimBuffer);
        g_MagicReticleMat.t[0] = (screen->vx - x) * 8;
        g_MagicReticleMat.t[1] = (screen->vy - y) * 8;
        SetTransMatrix(&g_MagicReticleMat);
        g_MagicReticleDesc.frameIndex = 1;
        g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicReticleDesc, &g_CurrentDb->otFront[1], 0, g_MagicPrimBuffer);
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicUpdateLock(void) {
    SBeamEffect* effect = CURRENT_EFFECT;
    SBeamEffect* child;
    MATRIX* camera;
    SVECTOR* start;

    if (!g_BattlePaused) {
        camera = &LOCK_WORK->camera;
        start = &LOCK_WORK->start;
        if (effect->frame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawCrosshair)];
            child->startFrame = effect->startFrame + effect->frame;
            TransposeMatrix(&g_BattleWorldView.m, camera);
            start->vx = g_MagicSightStart.vx - g_BattleWorldView.m.t[0];
            start->vy = g_MagicSightStart.vy - g_BattleWorldView.m.t[1];
            start->vz = g_MagicSightStart.vz - g_BattleWorldView.m.t[2];
            ApplyMatrixSV(camera, start, &child->pos);
            child->rot = effect->pos;
        }
        if (effect->frame == 5) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawCorners)];
            child->startFrame = effect->startFrame + effect->frame;
            child->pos = effect->pos;
        }
        if (effect->frame == 5) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawReticle)];
            child->startFrame = effect->startFrame + effect->frame;
            child->pos = effect->pos;
            child->rot.vx = rand() % 40 + 80;
            child->rot.vy = rand() % 30 + 60;
            effect->startFrame = EFFECT_DONE;
        }
        effect->frame++;
    }
}

// Takes the blue and half of the green out of the picture, and locks on to one target after the other.
void MagicLockOnTargets(void) {
    SBeamEffect* effect = CURRENT_EFFECT;
    SBeamEffect* child;

    BattleAddDrawModePrim(&g_CurrentDb->otFront[2], BLEND_ADD);
    AddPrim(&g_CurrentDb->otFront[2], &g_MagicDarkTiles[g_DbIndex]);
    BattleAddDrawModePrim(&g_CurrentDb->otFront[2], BLEND_SUBTRACT);
    if (!g_BattlePaused) {
        if (g_MagicTargetMask >= (1 << effect->startFrame) && effect->frame % 5 == 0) {
            while (!((g_MagicTargetMask >> effect->startFrame) & 1)) {
                effect->startFrame++;
            }
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateLock)];
            child->startFrame = effect->frame;
            BattleGetPartPosition(effect->startFrame, FIRST_BONE(effect->startFrame), &child->pos);
            effect->startFrame++;
        }
        if (effect->frame >= LOCK_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
        effect->frame++;
    }
}
