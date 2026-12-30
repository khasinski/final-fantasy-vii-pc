//! PSYQ=3.3 CC1=2.6.3 COMM=true

#include <game.h>
#include <host/enhancements.h>
#include <libetc.h>
#include <libgte.h>
#include "field/field_private.h"

typedef struct {
    FieldBgTile16 tile;
    u16 tpage;
    u16 depth;
    u8 parameter;
    u8 state;
} FieldBgAnimatedTile16;

// FieldTilemap.data is a list of records (y, first sprite, number of sprites) for each layer.
#define BG_RECORD_END 0x7FFF       // instead of y, ends the layer
#define BG_RECORD_DRAW_MODE 0x7FFE // instead of y, the record is a draw mode change

#define SCREEN_W 320
#define SCREEN_H 240
#define HALF_W (SCREEN_W / 2)
#define HALF_H (SCREEN_H / 2)
// The map is drawn on the lines 8 to 231 of a frame buffer.
#define VIEW_H 224
#define VIEW_BOTTOM 232
#define BUFFER_1_Y 232 // where the second frame buffer starts

// Moves the drawing offset of one layer, with the shaking of the screen, for one of the two frame buffers.
#define MOVE_LAYER(envs, buffer, data, packet, x, y)                                                                   \
    envs[buffer].ofs[0] = (x) + g_FieldState.shakeX.currentOffset;                                                     \
    envs[buffer].ofs[1] = (y) + g_FieldState.shakeY.currentOffset + (buffer) * BUFFER_1_Y;                             \
    SetDrawEnv(&(data)->packet, &envs[buffer])

// The colour of a sprite without shading is not used: on layer 1 it holds the place in the ordering table.
#define SPRITE_DEPTH(sprite) ((sprite).r0 + ((sprite).g0 << 8))

// Tile parameter
#define BG_GROUP 0x3F // index into FieldState.backgroundGroupStates, 0 is always visible
#define BG_SEMI_TRANS 0x80

u8 g_RandomTable[256];
s32 g_PlayerScreenDepth; // only written
DRAWENV g_SceneDrawEnvs[2];
DRAWENV g_BgLayer2StartEnvs[2];
DRAWENV g_BgLayer3StartEnvs[2];
DRAWENV g_BgLayer2EndEnvs[2];
DRAWENV g_BgLayer3EndEnvs[2];
s16 g_FieldBgSpriteToDrawModeOffset;
s16 g_FieldBg16SpriteCount;
s16 g_FieldBgAnimatedDrawModeCount;

void FieldBackgroundInitPackets(SPRT_16* sprite16, SPRT* sprite, FieldBgAnimEntry* anim, DR_MODE* mode) {
    s16* record;
    FieldBgTile16* layer0;
    FieldBgAnimatedTile16* layer1;
    u16* texturePages;
    u16 spriteCount = 0;
    u16 largeSpriteCount = 0;
    s16 count;

    g_FieldBgSpriteToDrawModeOffset = 0;
    g_FieldBgAnimatedDrawModeCount = 0;
    record = FIELD_SECTION(FieldTilemap, g_FieldTilemapP)->data;
    layer0 = (FieldBgTile16*)((u8*)FIELD_SECTION(FieldTilemap, g_FieldTilemapP) + FIELD_SECTION(FieldTilemap, g_FieldTilemapP)->layer0Offset);
    texturePages = (u16*)((u8*)FIELD_SECTION(FieldTilemap, g_FieldTilemapP) + FIELD_SECTION(FieldTilemap, g_FieldTilemapP)->texturePageOffset);
    for (;; record += 3) {
        s32 type = record[0];
        if (type == BG_RECORD_END) {
            record++;
            break;
        }
        if (type == BG_RECORD_DRAW_MODE) {
            SetDrawMode(mode, 0, 1, *texturePages++, NULL);
            g_FieldBgSpriteToDrawModeOffset++;
            mode++;
        } else {
            for (count = record[2]; count; layer0++, sprite16++, anim++, --count, spriteCount++) {
                SetSprt16(sprite16);
                SetShadeTex(sprite16, 1);
                SetSemiTrans(sprite16, 0);
                setRGB0(sprite16, 128, 128, 128);
                setXY0(sprite16, layer0->x, layer0->y);
                setUV0(sprite16, layer0->u, layer0->v);
                sprite16->clut = layer0->clut;
            }
        }
    }
    g_FieldBgSpriteToDrawModeOffset = spriteCount - g_FieldBgSpriteToDrawModeOffset;

    layer1 = (FieldBgAnimatedTile16*)((u8*)FIELD_SECTION(FieldTilemap, g_FieldTilemapP) + FIELD_SECTION(FieldTilemap, g_FieldTilemapP)->layer1Offset);
    for (;; record += 3) {
        s32 type = record[0];
        if (type == BG_RECORD_END) {
            record++;
            break;
        }
        for (count = record[2]; count; --count, layer1++, sprite16++, anim++, spriteCount++) {
            SetDrawMode(mode, 0, 1, layer1->tpage, NULL);
            g_FieldBgAnimatedDrawModeCount++;
            SetSprt16(sprite16);
            SetShadeTex(sprite16, 1);
            mode++;
            if (!(layer1->parameter & BG_SEMI_TRANS)) {
                SetSemiTrans(sprite16, 0);
            } else {
                SetSemiTrans(sprite16, 1);
            }
            // The texture is drawn unshaded, so the color can keep the depth.
            setRGB0(sprite16, layer1->depth, layer1->depth >> 8, 128);
            setXY0(sprite16, layer1->tile.x, layer1->tile.y);
            setUV0(sprite16, layer1->tile.u, layer1->tile.v);
            sprite16->clut = layer1->tile.clut;
            anim->parameter = layer1->parameter;
            anim->state = layer1->state;
        }
    }
    g_FieldBg16SpriteCount = spriteCount;
    g_FieldBgBigTiles = (FieldBgTile*)((u8*)FIELD_SECTION(FieldTilemap, g_FieldTilemapP) + FIELD_SECTION(FieldTilemap, g_FieldTilemapP)->layers23Offset);

    for (;; record += 3) {
        s32 type = record[0];
        if (type == BG_RECORD_END) {
            record++;
            break;
        }
        if (type == BG_RECORD_DRAW_MODE) {
            SetDrawMode(mode, 0, 1, *texturePages, NULL);
            texturePages++;
            mode++;
        } else {
            record[1] = largeSpriteCount;
            for (count = record[2]; count; sprite++, --count, g_FieldBgBigTiles++, anim++, largeSpriteCount++) {
                SetSprt(sprite);
                SetShadeTex(sprite, 1);
                if (!(g_FieldBgBigTiles->parameter & BG_SEMI_TRANS)) {
                    SetSemiTrans(sprite, 0);
                } else {
                    SetSemiTrans(sprite, 1);
                }
                setRGB0(sprite, 128, 128, 128);
                setXY0(sprite, g_FieldBgBigTiles->tile.x, g_FieldBgBigTiles->tile.y);
                setUV0(sprite, g_FieldBgBigTiles->tile.u, g_FieldBgBigTiles->tile.v);
                setWH(sprite, 32, 32);
                sprite->clut = g_FieldBgBigTiles->tile.clut;
                anim->parameter = g_FieldBgBigTiles->parameter;
                anim->state = g_FieldBgBigTiles->state;
            }
        }
    }
    for (;; record += 3) {
        s32 type = record[0];
        if (type == BG_RECORD_END) {
            record++;
            break;
        }
        if (type == BG_RECORD_DRAW_MODE) {
            SetDrawMode(mode, 0, 1, *texturePages, NULL);
            texturePages++;
            mode++;
        } else {
            record[1] = largeSpriteCount;
            for (count = record[2]; count; sprite++, --count, g_FieldBgBigTiles++, anim++, largeSpriteCount++) {
                SetSprt(sprite);
                SetShadeTex(sprite, 1);
                if (!(g_FieldBgBigTiles->parameter & BG_SEMI_TRANS)) {
                    SetSemiTrans(sprite, 0);
                } else {
                    SetSemiTrans(sprite, 1);
                }
                setRGB0(sprite, 128, 128, 128);
                setXY0(sprite, g_FieldBgBigTiles->tile.x, g_FieldBgBigTiles->tile.y);
                setUV0(sprite, g_FieldBgBigTiles->tile.u, g_FieldBgBigTiles->tile.v);
                setWH(sprite, 32, 32);
                sprite->clut = g_FieldBgBigTiles->tile.clut;
                anim->parameter = g_FieldBgBigTiles->parameter;
                anim->state = g_FieldBgBigTiles->state;
            }
        }
    }
}

void AddBackgroundToRender(FieldRenderData* renderData) {
    s16 index;
    s16 count;
    s32 group;
    s32 depth;
    s16* data;
    s32 widescreen = HostWidescreen();
    s32 interp = HostInterpolationEnabled();
    s32 margin = widescreen ? 128 : 0;
    s32 viewLeft = g_FieldBgViewEnds.layer01.vx - SCREEN_W;
    s32 minTileX = 0x7FFF;
    s32 maxTileX = -0x7FFF;

    // The savemap may still describe the previous field during a gateway transition.
    HostHdBgLoadField(g_FieldCurrentMap);
    data = FIELD_SECTION(FieldTilemap, g_FieldTilemapP)->data;

    while (1) {
        s32 type = data[0];
        if (type == BG_RECORD_END) {
            data++;
            break;
        }
        if (type == BG_RECORD_DRAW_MODE) {
            addPrim(&renderData->ot[LEN(renderData->ot) - 1], &renderData->bgDm[data[1]]);
        } else if (g_FieldBgViewEnds.layer01.vy - 256 < type && type < g_FieldBgViewEnds.layer01.vy) {
            for (index = data[1], count = data[2]; count != 0; index++, count--) {
                s32 tx = renderData->bg1[index].x0;
                if (g_FieldBgViewEnds.layer01.vx - (SCREEN_W + 16 + margin) < tx &&
                    tx < g_FieldBgViewEnds.layer01.vx + margin) {
                    if (widescreen) {
                        if (tx < minTileX) {
                            minTileX = tx;
                        }
                        if (tx + 16 > maxTileX) {
                            maxTileX = tx + 16;
                        }
                    }
                    if (interp) {
                        HostInterpolationRegisterBgPair(&g_FieldRenderData[0].bg1[index].r0,
                                                        &g_FieldRenderData[1].bg1[index].r0);
                    }
                    addPrim(&renderData->ot[LEN(renderData->ot) - 1], &renderData->bg1[index]);
                    HostHdBgTagTile(&renderData->ot[LEN(renderData->ot) - 1], (u32)index);
                }
            }
        }
        data += 3;
    }

    if (widescreen) {
        s32 bufferY = renderData == &g_FieldRenderData[1] ? BUFFER_1_Y : 0;

        if (minTileX < maxTileX) {
            HostFieldWidescreenBounds(bufferY, minTileX - viewLeft, maxTileX - viewLeft);
        } else {
            HostFieldWidescreenBounds(bufferY, 0, SCREEN_W);
        }
    }

    while (1) {
        s32 type = data[0];
        if (type == BG_RECORD_END) {
            data++;
            break;
        }
        if (g_FieldBgViewEnds.layer01.vy - 256 < type && type < g_FieldBgViewEnds.layer01.vy) {
            for (index = data[1], count = data[2]; count != 0; index++, count--) {
                if (g_FieldBgViewEnds.layer01.vx - (SCREEN_W + 16 + margin) < renderData->bg1[index].x0 &&
                    renderData->bg1[index].x0 < g_FieldBgViewEnds.layer01.vx + margin) {
                    group = renderData->bgAnim[index].parameter & BG_GROUP;
                    if (!group) {
                        depth = SPRITE_DEPTH(renderData->bg1[index]);
                        addPrim(&renderData->ot[depth], &renderData->bg1[index]);
                        HostHdBgTagTile(&renderData->ot[depth], (u32)index);
                        addPrim(&renderData->ot[depth], &renderData->bgDm[index - g_FieldBgSpriteToDrawModeOffset]);
                    } else {
                        s32 state = renderData->bgAnim[index].state;
                        if (g_FieldState.backgroundGroupStates[group] & state) {
                            depth = SPRITE_DEPTH(renderData->bg1[index]);
                            addPrim(&renderData->ot[depth], &renderData->bg1[index]);
                            HostHdBgTagTile(&renderData->ot[depth], (u32)index);
                            addPrim(&renderData->ot[depth], &renderData->bgDm[index - g_FieldBgSpriteToDrawModeOffset]);
                        }
                    }
                }
            }
        }
        data += 3;
    }

    addPrim(&renderData->ot[g_FieldState.layer2Depth], &renderData->bgDrenv2E);
    while (1) {
        s32 type = data[0];
        if (type == BG_RECORD_END) {
            addPrim(&renderData->ot[g_FieldState.layer2Depth], &renderData->bgDrenv2S);
            data++;
            break;
        }
        if (type == BG_RECORD_DRAW_MODE) {
            addPrim(&renderData->ot[g_FieldState.layer2Depth],
                    &renderData->bgDm[data[1] + g_FieldBgAnimatedDrawModeCount]);
        } else {
            for (index = data[1], count = data[2]; count != 0; index++, count--) {
                if (renderData->bg2[index].x0 <= g_FieldBgViewEnds.layer2.vx - (SCREEN_W + 32) ||
                    renderData->bg2[index].x0 >= g_FieldBgViewEnds.layer2.vx) {
                    if (renderData->bg2[index].x0 < g_FieldBgViewEnds.layer2.vx - HALF_W) {
                        renderData->bg2[index].x0 += g_FieldTriggers->layer2AnimWidth;
                    } else {
                        renderData->bg2[index].x0 -= g_FieldTriggers->layer2AnimWidth;
                    }
                }
                if (renderData->bg2[index].y0 <= g_FieldBgViewEnds.layer2.vy - (VIEW_H + 32) ||
                    renderData->bg2[index].y0 >= g_FieldBgViewEnds.layer2.vy) {
                    if (renderData->bg2[index].y0 < g_FieldBgViewEnds.layer2.vy - VIEW_H / 2) {
                        renderData->bg2[index].y0 += g_FieldTriggers->layer2AnimHeight;
                    } else {
                        renderData->bg2[index].y0 -= g_FieldTriggers->layer2AnimHeight;
                    }
                }
                group = renderData->bgAnim[index + g_FieldBg16SpriteCount].parameter & BG_GROUP;
                if (!group) {
                    addPrim(&renderData->ot[g_FieldState.layer2Depth], &renderData->bg2[index]);
                } else {
                    s32 state = renderData->bgAnim[index + g_FieldBg16SpriteCount].state;
                    if (g_FieldState.backgroundGroupStates[group] & state) {
                        addPrim(&renderData->ot[g_FieldState.layer2Depth], &renderData->bg2[index]);
                    }
                }
            }
        }
        data += 3;
    }

    addPrim(&renderData->ot[g_FieldState.layer3Depth], &renderData->bgDrenv3E);
    while (1) {
        s32 type = data[0];
        if (type == BG_RECORD_END) {
            addPrim(&renderData->ot[g_FieldState.layer3Depth], &renderData->bgDrenv3S);
            break;
        }
        if (type == BG_RECORD_DRAW_MODE) {
            addPrim(&renderData->ot[g_FieldState.layer3Depth],
                    &renderData->bgDm[data[1] + g_FieldBgAnimatedDrawModeCount]);
        } else {
            for (index = data[1], count = data[2]; count != 0; index++, count--) {
                if (renderData->bg2[index].x0 <= g_FieldBgViewEnds.layer3.vx - (SCREEN_W + 32) ||
                    renderData->bg2[index].x0 >= g_FieldBgViewEnds.layer3.vx) {
                    if (renderData->bg2[index].x0 < g_FieldBgViewEnds.layer3.vx - HALF_W) {
                        renderData->bg2[index].x0 += g_FieldTriggers->layer3AnimWidth;
                    } else {
                        renderData->bg2[index].x0 -= g_FieldTriggers->layer3AnimWidth;
                    }
                }
                if (renderData->bg2[index].y0 <= g_FieldBgViewEnds.layer3.vy - (VIEW_H + 32) ||
                    renderData->bg2[index].y0 >= g_FieldBgViewEnds.layer3.vy) {
                    if (renderData->bg2[index].y0 < g_FieldBgViewEnds.layer3.vy - VIEW_H / 2) {
                        renderData->bg2[index].y0 += g_FieldTriggers->layer3AnimHeight;
                    } else {
                        renderData->bg2[index].y0 -= g_FieldTriggers->layer3AnimHeight;
                    }
                }
                if (g_FieldBgViewEnds.layer3.vx - (SCREEN_W + 32) < renderData->bg2[index].x0 &&
                    renderData->bg2[index].x0 < g_FieldBgViewEnds.layer3.vx) {
                    group = renderData->bgAnim[index + g_FieldBg16SpriteCount].parameter & BG_GROUP;
                    if (!group) {
                        addPrim(&renderData->ot[g_FieldState.layer3Depth], &renderData->bg2[index]);
                    } else {
                        s32 state = renderData->bgAnim[index + g_FieldBg16SpriteCount].state;
                        if (g_FieldState.backgroundGroupStates[group] & state) {
                            addPrim(&renderData->ot[g_FieldState.layer3Depth], &renderData->bg2[index]);
                        }
                    }
                }
            }
        }
        data += 3;
    }
}

s32 FieldCalcLinearStep(s32 start, s32 target, s32 duration, s32 step) {
    s32 delta = target - start;

    if (delta > -524288 && delta < 524288) {
        start += (delta * step) / duration;
    } else {
        start += (delta / duration) * step;
    }
    return start;
}

s32 FieldCalcEaseInOut(s32 start, s32 target, s32 duration, s32 step) {
    u8 angle;
    s32 delta;

    // from half a turn to a full one
    angle = (step << 12) / duration / 32 + FULL_TURN / 2;
    delta = target - start;
    start += (FieldEntityGetDirVectorY(angle) + 4096) * delta / 8192;
    return start;
}

s32 FieldCalcWorldToScreenPos(SVECTOR* worldPos, SVECTOR* screenPos) {
    int p;
    int flag;
    s32 ret;

    PushMatrix();
    SetRotMatrix(&g_FieldCamera->lookAt);
    SetTransMatrix(&g_FieldCamera->lookAt);
    SetGeomOffset(0, 0);
    ret = RotTransPers(worldPos, (int*)screenPos, &p, &flag);
    PopMatrix();
    return ret;
}

// Bug: with an amplitude above 128 the products do not fit into the s16 and the direction can be wrong.
void FieldBGShakeUpdate(FieldShakeData* data) {
    if (data->enabled == 1) {
        if (!data->segmentActive) {
            data->currentStep = 0;
            data->start = 0;
            data->target = (s16)(g_RandomTable[data->rngId] * data->amplitude) / 256;
            data->rngId++;
            data->segmentActive = 1;
        } else if (data->numStepsPerSegment < data->currentStep) {
            data->currentStep = 0;
            data->start = data->target;
            if (data->start < 0) {
                data->target = (s16)(g_RandomTable[data->rngId] * data->amplitude) / 256;
            } else {
                data->target = -(s16)(g_RandomTable[data->rngId] * data->amplitude) / 256;
            }
            data->rngId++;
        } else {
            data->currentStep++;
            data->currentOffset =
                FieldCalcEaseInOut(data->start, data->target, data->numStepsPerSegment, data->currentStep);
        }
    } else if (data->segmentActive == 1) {
        if (data->numStepsPerSegment < data->currentStep) {
            data->currentStep = 0;
            data->start = data->target;
            data->target = 0;
            data->rngId++;
            data->segmentActive = 0;
        } else {
            data->currentStep++;
            data->currentOffset =
                FieldCalcEaseInOut(data->start, data->target, data->numStepsPerSegment, data->currentStep);
        }
    } else if (data->numStepsPerSegment == data->currentStep) {
        data->currentOffset = 0;
    } else {
        data->currentStep++;
        data->currentOffset =
            FieldCalcEaseInOut(data->start, data->target, data->numStepsPerSegment, data->currentStep);
    }
}

void FieldBGScrollInit(void) {
    if (g_FieldState.cameraScrollState == SCRLST_INIT) {
        switch (g_FieldState.cameraScrollMode) {
        case SCRL_OFF:
            g_CameraScrollEnabled = 0;
            g_CameraScrollX = 0;
            g_CameraScrollY = 0;
            g_FieldState.cameraScrollState = SCRLST_DONE;
            break;
        case SCRL_TO_ENTITY_INSTANT:
            g_CameraScrollEnabled = 1;
            g_FieldState.cameraScrollState = SCRLST_ACTIVE;
            break;
        case SCRL_TO_ENTITY_LINEAR:
        case SCRL_TO_ENTITY_SMOOTH:
            g_CameraScrollEnabled = 1;
            g_CameraScrollNumSteps = g_FieldState.cameraScrollNumSteps;
            g_CameraScrollCurrentStep = 0;
            g_CameraScrollStartX = g_CameraScrollX;
            g_CameraScrollStartY = g_CameraScrollY;
            g_FieldState.cameraScrollState = SCRLST_ACTIVE;
            break;
        case SCRL_TO_COORDS_INSTANT:
            g_CameraScrollEnabled = 1;
            g_CameraScrollX = g_FieldState.cameraScrollTargetX;
            g_CameraScrollY = g_FieldState.cameraScrollTargetY;
            g_FieldState.cameraScrollState = SCRLST_DONE;
            break;
        case SCRL_TO_COORDS_LINEAR:
        case SCRL_TO_COORDS_SMOOTH:
            g_CameraScrollEnabled = 1;
            g_CameraScrollNumSteps = g_FieldState.cameraScrollNumSteps;
            g_CameraScrollCurrentStep = 0;
            g_CameraScrollStartX = g_CameraScrollX;
            g_CameraScrollStartY = g_CameraScrollY;
            g_CameraScrollTargetX = g_FieldState.cameraScrollTargetX;
            g_CameraScrollTargetY = g_FieldState.cameraScrollTargetY;
            g_FieldState.cameraScrollState = SCRLST_ACTIVE;
            break;
        case 7: // no such types; the empty cases only lengthen the jump table
        case 8:
        case 9:
            break;
        }
    }
}

static void FieldCalcPointOnLine(FieldTriggers* trigs, SVECTOR* pos) {
    s32 projection;
    s32 denominator;
    s32 dx;
    s32 dy;

    if (trigs->cameraRailMode == CAMRAIL_TL_BR) {
        projection = -((trigs->cameraRange.left + HALF_W - pos->vx) *
                           (trigs->cameraRange.right - HALF_W - (trigs->cameraRange.left + HALF_W)) +
                       (trigs->cameraRange.top + HALF_H - pos->vy) *
                           (trigs->cameraRange.bottom - HALF_H - (trigs->cameraRange.top + HALF_H)));
        denominator = ((trigs->cameraRange.right - HALF_W - (trigs->cameraRange.left + HALF_W)) *
                           (trigs->cameraRange.right - HALF_W - (trigs->cameraRange.left + HALF_W)) +
                       (trigs->cameraRange.bottom - HALF_H - (trigs->cameraRange.top + HALF_H)) *
                           (trigs->cameraRange.bottom - HALF_H - (trigs->cameraRange.top + HALF_H))) >>
                      8;
        dx = trigs->cameraRange.right - HALF_W - (trigs->cameraRange.left + HALF_W);
        dy = trigs->cameraRange.bottom - HALF_H - (trigs->cameraRange.top + HALF_H);
        pos->vx = ((projection * dx / denominator) >> 8) + (trigs->cameraRange.left + HALF_W);
        pos->vy = ((projection * dy / denominator) >> 8) + (trigs->cameraRange.top + HALF_H);
    }
    if (trigs->cameraRailMode == CAMRAIL_BL_TR) {
        projection = -((trigs->cameraRange.left + HALF_W - pos->vx) *
                           (trigs->cameraRange.right - HALF_W - (trigs->cameraRange.left + HALF_W)) +
                       (trigs->cameraRange.bottom - HALF_H - pos->vy) *
                           (trigs->cameraRange.top + HALF_H - (trigs->cameraRange.bottom - HALF_H)));
        denominator = ((trigs->cameraRange.right - HALF_W - (trigs->cameraRange.left + HALF_W)) *
                           (trigs->cameraRange.right - HALF_W - (trigs->cameraRange.left + HALF_W)) +
                       // top - HALF_H is a mistake, all other places have top + HALF_H
                       (trigs->cameraRange.top - HALF_H - (trigs->cameraRange.bottom - HALF_H)) *
                           (trigs->cameraRange.top + HALF_H - (trigs->cameraRange.bottom - HALF_H))) >>
                      8;
        dx = trigs->cameraRange.right - HALF_W - (trigs->cameraRange.left + HALF_W);
        dy = trigs->cameraRange.top + HALF_H - (trigs->cameraRange.bottom - HALF_H);
        pos->vx = ((projection * dx / denominator) >> 8) + (trigs->cameraRange.left + HALF_W);
        pos->vy = ((projection * dy / denominator) >> 8) + (trigs->cameraRange.bottom - HALF_H);
    }
}

static void FieldBGClampPos(SVECTOR* pos) {
    if (pos->vx > g_FieldTriggers->cameraRange.right - HALF_W) {
        pos->vx = g_FieldTriggers->cameraRange.right - HALF_W;
    }
    if (pos->vx < g_FieldTriggers->cameraRange.left + HALF_W) {
        pos->vx = g_FieldTriggers->cameraRange.left + HALF_W;
    }
    if (pos->vy > g_FieldTriggers->cameraRange.bottom - HALF_H) {
        pos->vy = g_FieldTriggers->cameraRange.bottom - HALF_H;
    }
    if (pos->vy < g_FieldTriggers->cameraRange.top + HALF_H) {
        pos->vy = g_FieldTriggers->cameraRange.top + HALF_H;
    }
}

static void FieldBGGetEntityScreenPos(SVECTOR* screenPos) {
    SVECTOR pos;

    pos.vx = FROM_FIXED(g_FieldEntity[g_FieldState.cameraScrollTargetId].posX);
    pos.vy = FROM_FIXED(g_FieldEntity[g_FieldState.cameraScrollTargetId].posY);
    pos.vz = FROM_FIXED(g_FieldEntity[g_FieldState.cameraScrollTargetId].posZ) + g_FieldState.viewOffset;
    FieldCalcWorldToScreenPos(&pos, screenPos);
}

void FieldBGScrollUpdate(void) {
    SVECTOR pos;

    if (g_FieldState.cameraScrollState != SCRLST_ACTIVE) {
        return;
    }

    switch (g_FieldState.cameraScrollMode) {
    case SCRL_OFF:
        break;
    case SCRL_TO_ENTITY_INSTANT:
        FieldBGGetEntityScreenPos(&pos);
        FieldBGClampPos(&pos);
        g_CameraScrollX = -pos.vx;
        g_CameraScrollY = -pos.vy;
        break;
    case SCRL_TO_ENTITY_LINEAR:
        FieldBGGetEntityScreenPos(&pos);
        FieldBGClampPos(&pos);
        g_CameraScrollX =
            FieldCalcLinearStep(g_CameraScrollStartX, -pos.vx, g_CameraScrollNumSteps, g_CameraScrollCurrentStep);
        g_CameraScrollY =
            FieldCalcLinearStep(g_CameraScrollStartY, -pos.vy, g_CameraScrollNumSteps, g_CameraScrollCurrentStep);
        if (g_CameraScrollNumSteps == g_CameraScrollCurrentStep) {
            g_FieldState.cameraScrollState = SCRLST_DONE;
        } else {
            g_CameraScrollCurrentStep++;
        }
        break;
    case SCRL_TO_ENTITY_SMOOTH:
        FieldBGGetEntityScreenPos(&pos);
        FieldBGClampPos(&pos);
        g_CameraScrollX =
            FieldCalcEaseInOut(g_CameraScrollStartX, -pos.vx, g_CameraScrollNumSteps, g_CameraScrollCurrentStep);
        g_CameraScrollY =
            FieldCalcEaseInOut(g_CameraScrollStartY, -pos.vy, g_CameraScrollNumSteps, g_CameraScrollCurrentStep);
        if (g_CameraScrollNumSteps == g_CameraScrollCurrentStep) {
            g_FieldState.cameraScrollState = SCRLST_DONE;
        } else {
            g_CameraScrollCurrentStep++;
        }
        break;
    case SCRL_TO_COORDS_LINEAR:
        g_CameraScrollX = FieldCalcLinearStep(g_CameraScrollStartX, g_CameraScrollTargetX, g_CameraScrollNumSteps,
                                              g_CameraScrollCurrentStep);
        g_CameraScrollY = FieldCalcLinearStep(g_CameraScrollStartY, g_CameraScrollTargetY, g_CameraScrollNumSteps,
                                              g_CameraScrollCurrentStep);
        if (g_CameraScrollNumSteps == g_CameraScrollCurrentStep) {
            g_FieldState.cameraScrollState = SCRLST_DONE;
        } else {
            g_CameraScrollCurrentStep++;
        }
        break;
    case SCRL_TO_COORDS_SMOOTH:
        g_CameraScrollX = FieldCalcEaseInOut(g_CameraScrollStartX, g_CameraScrollTargetX, g_CameraScrollNumSteps,
                                             g_CameraScrollCurrentStep);
        g_CameraScrollY = FieldCalcEaseInOut(g_CameraScrollStartY, g_CameraScrollTargetY, g_CameraScrollNumSteps,
                                             g_CameraScrollCurrentStep);
        if (g_CameraScrollNumSteps == g_CameraScrollCurrentStep) {
            g_FieldState.cameraScrollState = SCRLST_DONE;
        } else {
            g_CameraScrollCurrentStep++;
        }
        break;
    case 9:
        break;
    }
}

void FieldBGUpdateDrawenv(FieldRenderData* renderData) {
    SVECTOR pos;
    SVECTOR screenPos;
    s16 layer2ParallaxScrollX;
    s16 layer2ParallaxScrollY;
    s16 layer3ParallaxScrollX;
    s16 layer3ParallaxScrollY;

    g_FieldTriggers->layer2ScrollPhaseX += g_FieldState.layer2ScrollXSpeed;
    g_FieldTriggers->layer2ScrollPhaseY += g_FieldState.layer2ScrollYSpeed;
    g_FieldTriggers->layer2ScrollPhaseX %= g_FieldTriggers->layer2AnimWidth * 16;
    g_FieldTriggers->layer2ScrollPhaseY %= g_FieldTriggers->layer2AnimHeight * 16;
    g_FieldTriggers->layer3ScrollPhaseX += g_FieldState.layer3ScrollXSpeed;
    g_FieldTriggers->layer3ScrollPhaseY += g_FieldState.layer3ScrollYSpeed;
    g_FieldTriggers->layer3ScrollPhaseX %= g_FieldTriggers->layer3AnimWidth * 16;
    g_FieldTriggers->layer3ScrollPhaseY %= g_FieldTriggers->layer3AnimHeight * 16;
    SetGeomScreen(g_FieldCamera->zoom);
    if (!g_FieldMoviePlaying || g_FieldState.backgroundMovieEnabled) {
        if (!g_CameraScrollEnabled) {
            switch (g_FieldState.viewOffsetMode) {
            case OMODE_INSTANT:
                break;
            case OMODE_LINEAR:
                // viewOffset is a u16, but the code cuts it to a byte.
                g_FieldState.viewOffset =
                    (u8)FieldCalcLinearStep(g_FieldState.viewOffsetStart, g_FieldState.viewOffsetTarget,
                                            g_FieldState.viewOffsetNumSteps, g_FieldState.viewOffsetCurrentStep);
                if (g_FieldState.viewOffsetCurrentStep == g_FieldState.viewOffsetNumSteps) {
                    g_FieldState.viewOffsetMode = OMODE_DONE;
                } else {
                    g_FieldState.viewOffsetCurrentStep++;
                }
                break;
            case OMODE_SMOOTH:
                g_FieldState.viewOffset =
                    (u8)FieldCalcEaseInOut(g_FieldState.viewOffsetStart, g_FieldState.viewOffsetTarget,
                                           g_FieldState.viewOffsetNumSteps, g_FieldState.viewOffsetCurrentStep);
                if (g_FieldState.viewOffsetCurrentStep == g_FieldState.viewOffsetNumSteps) {
                    g_FieldState.viewOffsetMode = OMODE_DONE;
                } else {
                    g_FieldState.viewOffsetCurrentStep++;
                }
                break;
            }
            pos.vx = FROM_FIXED(g_FieldEntity[g_PlayerModelId].posX) + g_FieldEntity[g_PlayerModelId].offsetX;
            pos.vy = FROM_FIXED(g_FieldEntity[g_PlayerModelId].posY) + g_FieldEntity[g_PlayerModelId].offsetY;
            pos.vz = FROM_FIXED(g_FieldEntity[g_PlayerModelId].posZ) + g_FieldEntity[g_PlayerModelId].offsetZ +
                     ((g_FieldState.currentFieldScale * 128) >> 9); // 9 bits: FIELD_SCALE_ONE is 512
            FieldCalcWorldToScreenPos(&pos, &screenPos);
            g_PosCursorX = screenPos.vx + g_CameraCenterX;
            g_PosCursorY = screenPos.vy + g_CameraCenterY;
            pos.vx = FROM_FIXED(g_FieldEntity[g_PlayerModelId].posX);
            pos.vy = FROM_FIXED(g_FieldEntity[g_PlayerModelId].posY);
            pos.vz = FROM_FIXED(g_FieldEntity[g_PlayerModelId].posZ) + g_FieldState.viewOffset;
            g_PlayerScreenDepth = FieldCalcWorldToScreenPos(&pos, &screenPos);
#ifdef RETAIL_AFTER_JP
            g_FieldPlayerScreenPos.vx = screenPos.vx;
            g_FieldPlayerScreenPos.vy = screenPos.vy;
#endif
            FieldBGClampPos(&screenPos);
            FieldCalcPointOnLine(g_FieldTriggers, &screenPos);
            g_PosCursorX -= screenPos.vx;
            g_PosCursorY -= screenPos.vy;
            // Layers 2 and 3 follow the camera by a factor, 256 = as far as it moves, and scroll on their own (BGSCR).
            layer2ParallaxScrollX = ((screenPos.vx * g_FieldTriggers->layer2ParallaxFactorX) >> 8) +
                                    (g_FieldTriggers->layer2ScrollPhaseX >> 4);
            layer2ParallaxScrollY = ((screenPos.vy * g_FieldTriggers->layer2ParallaxFactorY) >> 8) +
                                    (g_FieldTriggers->layer2ScrollPhaseY >> 4);
            layer2ParallaxScrollX %= g_FieldTriggers->layer2AnimWidth;
            layer2ParallaxScrollY %= g_FieldTriggers->layer2AnimHeight;
            layer3ParallaxScrollX = ((screenPos.vx * g_FieldTriggers->layer3ParallaxFactorX) >> 8) +
                                    (g_FieldTriggers->layer3ScrollPhaseX >> 4);
            layer3ParallaxScrollY = ((screenPos.vy * g_FieldTriggers->layer3ParallaxFactorY) >> 8) +
                                    (g_FieldTriggers->layer3ScrollPhaseY >> 4);
            layer3ParallaxScrollX %= g_FieldTriggers->layer3AnimWidth;
            layer3ParallaxScrollY %= g_FieldTriggers->layer3AnimHeight;
            if (renderData == g_FieldRenderData) {
                MOVE_LAYER(g_SceneDrawEnvs, 0, renderData, sceneDrenv, g_CameraCenterX - screenPos.vx,
                           g_CameraCenterY - screenPos.vy);
                MOVE_LAYER(g_BgLayer2EndEnvs, 0, renderData, bgDrenv2E, g_CameraCenterX - screenPos.vx,
                           g_CameraCenterY - screenPos.vy);
                MOVE_LAYER(g_BgLayer3EndEnvs, 0, renderData, bgDrenv3E, g_CameraCenterX - screenPos.vx,
                           g_CameraCenterY - screenPos.vy);
                MOVE_LAYER(g_BgLayer2StartEnvs, 0, renderData, bgDrenv2S, g_CameraCenterX - layer2ParallaxScrollX,
                           g_CameraCenterY - layer2ParallaxScrollY);
                MOVE_LAYER(g_BgLayer3StartEnvs, 0, renderData, bgDrenv3S, g_CameraCenterX - layer3ParallaxScrollX,
                           g_CameraCenterY - layer3ParallaxScrollY);
            } else {
                MOVE_LAYER(g_SceneDrawEnvs, 1, &g_FieldRenderData[1], sceneDrenv, g_CameraCenterX - screenPos.vx,
                           g_CameraCenterY - screenPos.vy);
                MOVE_LAYER(g_BgLayer2EndEnvs, 1, &g_FieldRenderData[1], bgDrenv2E, g_CameraCenterX - screenPos.vx,
                           g_CameraCenterY - screenPos.vy);
                MOVE_LAYER(g_BgLayer3EndEnvs, 1, &g_FieldRenderData[1], bgDrenv3E, g_CameraCenterX - screenPos.vx,
                           g_CameraCenterY - screenPos.vy);
                MOVE_LAYER(g_BgLayer2StartEnvs, 1, &g_FieldRenderData[1], bgDrenv2S,
                           g_CameraCenterX - layer2ParallaxScrollX, g_CameraCenterY - layer2ParallaxScrollY);
                MOVE_LAYER(g_BgLayer3StartEnvs, 1, &g_FieldRenderData[1], bgDrenv3S,
                           g_CameraCenterX - layer3ParallaxScrollX, g_CameraCenterY - layer3ParallaxScrollY);
            }
            g_CameraScrollX = -screenPos.vx;
            g_CameraScrollY = -screenPos.vy;
            g_FieldBgViewEnds.layer01.vx =
                screenPos.vx + SCREEN_W - g_CameraCenterX - g_FieldState.shakeX.currentOffset;
            g_FieldBgViewEnds.layer01.vy =
                screenPos.vy + VIEW_BOTTOM - g_CameraCenterY - g_FieldState.shakeY.currentOffset;
            g_FieldBgViewEnds.layer2.vx =
                layer2ParallaxScrollX + SCREEN_W - g_CameraCenterX - g_FieldState.shakeX.currentOffset;
            g_FieldBgViewEnds.layer2.vy =
                layer2ParallaxScrollY + VIEW_BOTTOM - g_CameraCenterY - g_FieldState.shakeY.currentOffset;
            g_FieldBgViewEnds.layer3.vx =
                layer3ParallaxScrollX + SCREEN_W - g_CameraCenterX - g_FieldState.shakeX.currentOffset;
            g_FieldBgViewEnds.layer3.vy =
                layer3ParallaxScrollY + VIEW_BOTTOM - g_CameraCenterY - g_FieldState.shakeY.currentOffset;
            return;
        }
        layer2ParallaxScrollX = ((-g_CameraScrollX * g_FieldTriggers->layer2ParallaxFactorX) >> 8) +
                                (g_FieldTriggers->layer2ScrollPhaseX >> 4);
        layer2ParallaxScrollY = ((-g_CameraScrollY * g_FieldTriggers->layer2ParallaxFactorY) >> 8) +
                                (g_FieldTriggers->layer2ScrollPhaseY >> 4);
        layer2ParallaxScrollX %= g_FieldTriggers->layer2AnimWidth;
        layer2ParallaxScrollY %= g_FieldTriggers->layer2AnimHeight;
        layer3ParallaxScrollX = ((-g_CameraScrollX * g_FieldTriggers->layer3ParallaxFactorX) >> 8) +
                                (g_FieldTriggers->layer3ScrollPhaseX >> 4);
        layer3ParallaxScrollY = ((-g_CameraScrollY * g_FieldTriggers->layer3ParallaxFactorY) >> 8) +
                                (g_FieldTriggers->layer3ScrollPhaseY >> 4);
        layer3ParallaxScrollX %= g_FieldTriggers->layer3AnimWidth;
        layer3ParallaxScrollY %= g_FieldTriggers->layer3AnimHeight;
        if (renderData == g_FieldRenderData) {
            MOVE_LAYER(g_SceneDrawEnvs, 0, renderData, sceneDrenv,
                       g_CameraCenterX - g_FieldCamera->offset.vx + g_CameraScrollX,
                       g_CameraCenterY + g_FieldCamera->offset.vy + g_CameraScrollY);
            MOVE_LAYER(g_BgLayer2EndEnvs, 0, renderData, bgDrenv2E,
                       g_CameraCenterX - g_FieldCamera->offset.vx + g_CameraScrollX,
                       g_CameraCenterY + g_FieldCamera->offset.vy + g_CameraScrollY);
            MOVE_LAYER(g_BgLayer3EndEnvs, 0, renderData, bgDrenv3E,
                       g_CameraCenterX - g_FieldCamera->offset.vx + g_CameraScrollX,
                       g_CameraCenterY + g_FieldCamera->offset.vy + g_CameraScrollY);
            MOVE_LAYER(g_BgLayer2StartEnvs, 0, renderData, bgDrenv2S,
                       g_CameraCenterX - g_FieldCamera->offset.vx - layer2ParallaxScrollX,
                       g_CameraCenterY + g_FieldCamera->offset.vy - layer2ParallaxScrollY);
            MOVE_LAYER(g_BgLayer3StartEnvs, 0, renderData, bgDrenv3S,
                       g_CameraCenterX - g_FieldCamera->offset.vx - layer3ParallaxScrollX,
                       g_CameraCenterY + g_FieldCamera->offset.vy - layer3ParallaxScrollY);
        } else {
            MOVE_LAYER(g_SceneDrawEnvs, 1, &g_FieldRenderData[1], sceneDrenv,
                       g_CameraCenterX - g_FieldCamera->offset.vx + g_CameraScrollX,
                       g_CameraCenterY + g_FieldCamera->offset.vy + g_CameraScrollY);
            MOVE_LAYER(g_BgLayer2EndEnvs, 1, &g_FieldRenderData[1], bgDrenv2E,
                       g_CameraCenterX - g_FieldCamera->offset.vx + g_CameraScrollX,
                       g_CameraCenterY + g_FieldCamera->offset.vy + g_CameraScrollY);
            MOVE_LAYER(g_BgLayer3EndEnvs, 1, &g_FieldRenderData[1], bgDrenv3E,
                       g_CameraCenterX - g_FieldCamera->offset.vx + g_CameraScrollX,
                       g_CameraCenterY + g_FieldCamera->offset.vy + g_CameraScrollY);
            MOVE_LAYER(g_BgLayer2StartEnvs, 1, &g_FieldRenderData[1], bgDrenv2S,
                       g_CameraCenterX - g_FieldCamera->offset.vx - layer2ParallaxScrollX,
                       g_CameraCenterY + g_FieldCamera->offset.vy - layer2ParallaxScrollY);
            MOVE_LAYER(g_BgLayer3StartEnvs, 1, &g_FieldRenderData[1], bgDrenv3S,
                       g_CameraCenterX - g_FieldCamera->offset.vx - layer3ParallaxScrollX,
                       g_CameraCenterY + g_FieldCamera->offset.vy - layer3ParallaxScrollY);
        }
        g_FieldBgViewEnds.layer01.vx = SCREEN_W - g_CameraScrollX - g_CameraCenterX - g_FieldState.shakeX.currentOffset;
        g_FieldBgViewEnds.layer01.vy =
            VIEW_BOTTOM - g_CameraScrollY - g_CameraCenterY - g_FieldState.shakeY.currentOffset;
        g_FieldBgViewEnds.layer2.vx =
            layer2ParallaxScrollX + SCREEN_W - g_CameraCenterX - g_FieldState.shakeX.currentOffset;
        g_FieldBgViewEnds.layer2.vy =
            layer2ParallaxScrollY + VIEW_BOTTOM - g_CameraCenterY - g_FieldState.shakeY.currentOffset;
        g_FieldBgViewEnds.layer3.vx =
            layer3ParallaxScrollX + SCREEN_W - g_CameraCenterX - g_FieldState.shakeX.currentOffset;
        g_FieldBgViewEnds.layer3.vy =
            layer3ParallaxScrollY + VIEW_BOTTOM - g_CameraCenterY - g_FieldState.shakeY.currentOffset;
        return;
    }
    if (g_FieldState.movieCamDisabled == 1) {
        if (renderData == g_FieldRenderData) {
            g_SceneDrawEnvs[0].ofs[0] = g_CameraCenterX + g_CameraScrollX;
            g_SceneDrawEnvs[0].ofs[1] = g_CameraCenterY + g_CameraScrollY;
            SetDrawEnv(&renderData->sceneDrenv, &g_SceneDrawEnvs[0]);
        } else {
            g_SceneDrawEnvs[1].ofs[0] = g_CameraCenterX + g_CameraScrollX;
            g_SceneDrawEnvs[1].ofs[1] = g_CameraCenterY + g_CameraScrollY + BUFFER_1_Y;
            SetDrawEnv(&g_FieldRenderData[1].sceneDrenv, &g_SceneDrawEnvs[1]);
        }
    } else {
        if (renderData == g_FieldRenderData) {
            g_SceneDrawEnvs[0].ofs[0] = g_CameraCenterX - g_FieldCamera->offset.vx;
            g_SceneDrawEnvs[0].ofs[1] = g_CameraCenterY + g_FieldCamera->offset.vy;
            SetDrawEnv(&renderData->sceneDrenv, &g_SceneDrawEnvs[0]);
        } else {
            g_SceneDrawEnvs[1].ofs[0] = g_CameraCenterX - g_FieldCamera->offset.vx;
            g_SceneDrawEnvs[1].ofs[1] = g_CameraCenterY + g_FieldCamera->offset.vy + BUFFER_1_Y;
            SetDrawEnv(&g_FieldRenderData[1].sceneDrenv, &g_SceneDrawEnvs[1]);
        }
    }
}
