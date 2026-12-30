//! PSYQ=3.3 CC1=2.6.3 COMM=true
// What is drawn at the units and over the scene: colours and icons of a status, damage numbers, the ways to die, the
// Frog and Small forms, screen fades, rain and messages. Also chooses the model files of the party.
#include "battle_version.h"
#include "battle/battle_private.h"
#include <libetc.h>

#define CAMERA_MODEL ((ModelRenderDesc*)CAMERA_SCRATCH_PTR(model))

BattleStatusTint g_BattleStatusTints[11] = {
    {0},
    {1, 0, 255},
    {1, 255, 112, 173},
    {1, 255},
    {1, 94, 53, 16},
    {1, 143, 143, 143},
    {1, 255, 255},
    {1, 0, 255, 255},
    {1},
    {1, 240, 96, 20},
    {1, 143, 143, 143},
};
SVECTOR g_BattleStatusIconCorners[4] = {
    {-64, -64, 0, 0},
    {64, -64, 0, 0},
    {-64, 64, 0, 0},
    {64, 64, 0, 0},
};
u8 g_BattleStatusIconFrameU[4] = {64, 80, 96, 112};
u16 g_BattleStatusIconTimer = 0;
SVECTOR g_BattleStatusDigitCorners[2][4] = {
    {
        {-64, -64, 0, 0},
        {0, -64, 0, 0},
        {-64, 0, 0, 0},
    },
    {
        {0, -64, 0, 0},
        {64, -64, 0, 0},
        {0, 0, 0, 0},
        {64, 0, 0, 0},
    },
};
u8 g_BattlePopupHeights[12] = {0, 2, 4, 6, 7, 8, 8, 7, 6, 4, 2, 0};
s16 g_BattleBreakApartSteps[14] = {
    -160, -160, -160, -150, -150, -150, -140, -140, -140, -130, -130, -120, -110, -100,
};
u8 g_BattleBandFadeOut[2] = {255, 0};
u8 g_BattleBandSolid[2] = {255, 255};
u8 g_BattleBandFadeIn[2] = {0, 255};
SVECTOR g_BattleRainSplashCorners[4] = {
    {-128, 0, -128, 0},
    {128, 0, -128, 0},
    {-128, 0, 128, 0},
    {128, 0, 128, 0},
};
SVECTOR g_BattleRainDropEnds[2] = {
    {0, -600, 0, 0},
    {0, 0, 0, 0},
};
SVECTOR g_BattleStatusIconPos[1]; // the original has two pointers here that nobody sets: it uses address 0
SVECTOR g_BattleStatusDigitsPos[1];
s16 g_BattleStatusDigits[4];
s16 g_BattlePopupDigits[4];
BattleBannerMessage g_BattleMessageQueue[64];
BattlePlayerModelFile g_BattlePlayerModelFiles[NUM_PARTY];
BattleActorState g_BattleActorStates[NUM_BATTLE_ACTOR];
u16 g_BattleScreenFadeB;
u16 g_BattleScreenFadeG;
u16 g_BattleScreenFadeR;

static void BattleDrawUnitCursor(s32 actorArg) {
    u8 actor = actorArg;

    g_BattleModels[actor].bones[CURSOR_BONE].trans.vy = g_BattleActorStates[actor].height;
    g_BattleModels[actor].bones[CURSOR_BONE].rot.vy += 128;
    RotMatrixYXZ(&g_BattleModels[actor].bones[CURSOR_BONE].rot, &g_BattleModels[actor].bones[CURSOR_BONE].m);
    BattleUpdateMatrixWithSelfAndParentAndSetToGte(&g_BattleModels[actor].bones[CURSOR_BONE]);
    CAMERA_MODEL->model = g_BattleCursorModel;
    CAMERA_MODEL->flags = MODEL_DEPTH_CUE | MODEL_NO_DEPTH_CUE;
    CAMERA_MODEL->clut = 0;
    CAMERA_MODEL->color = 0;
    CAMERA_MODEL->uvOffset = 0;
    CAMERA_MODEL->tpage = 1 << 5; // additive
    g_BattlePrim = BattleModelAddPrims(CAMERA_MODEL, g_CurrentDb->ot, 12, g_BattlePrim);
}

static void BattleAddStatusIconToRender(s32 actorArg, s16 v);
static void BattleAddStatusDigitsToRender(s32 actorArg, u8 value);
static POLY_FT4* BattleCreateStatusDigitsPackets(OT_TYPE* ot, SVECTOR* pos, u8 digit1, u8 digit2);

void BattleDrawUnitMarkers(u8 actor) {
    if (actor == EFFECT_MODEL_SLOT) {
        return;
    }
    if (!(g_BattleModels[actor].specialFlags & BATTLE_MODEL_HIDDEN)) {
        if (g_BattleData.actors[actor].displayStatus & STATUS_D_SENTENCE) {
            BattleAddStatusDigitsToRender(actor, g_BattleData.actors[actor].deathSentenceCount);
        } else if (g_BattleData.actors[actor].displayStatus & STATUS_SLOW_NUMB) {
            BattleAddStatusDigitsToRender(actor, g_BattleData.actors[actor].slowNumbCount);
        } else if (g_BattleActorStates[actor].status & STATUS_SLEEP) {
            BattleAddStatusIconToRender(actor, 224);
        } else if (g_BattleActorStates[actor].status & STATUS_SILENCE) {
            BattleAddStatusIconToRender(actor, 239);
        }
    }
    if (!(g_BattleModels[actor].specialFlags & BATTLE_MODEL_NO_CURSOR)) {
        if (BattleMenuWidgetGetState(WIDGET_COMMAND) == WIDGET_STATE_OPEN && g_BattleMenuPartySlot == actor) {
            BattleDrawUnitCursor(g_BattleMenuPartySlot);
        }
        if (BattleMenuWidgetGetState(WIDGET_MANIPULATE) == WIDGET_STATE_OPEN &&
            g_BattleManipulatedEnemy + START_ENEMY == actor) {
            BattleDrawUnitCursor(g_BattleManipulatedEnemy + START_ENEMY);
        }
    }
}

static s32 BattleGetStatusTint(u8 actor) {
    g_BattleModels[actor].specialFlags |= BATTLE_MODEL_PULSE_TINT;
    if (g_BattleActorStates[actor].status & STATUS_SLOW_NUMB) {
        return TINT_SLOW_NUMB;
    }
    if (g_BattleActorStates[actor].status & STATUS_PETRIFY) {
        return TINT_PETRIFY;
    }
    if (g_BattleActorStates[actor].status & STATUS_POISON) {
        return TINT_POISON;
    }
    if (g_BattleActorStates[actor].status & STATUS_BERSERK) {
        return TINT_BERSERK;
    }
    if (g_BattleActorStates[actor].status & STATUS_PEERLESS) {
        return TINT_PEERLESS;
    }
    if (g_BattleActorStates[actor].status & STATUS_DARKNESS) {
        return TINT_DARKNESS;
    }
    if (g_BattleActorStates[actor].status & STATUS_REGEN) {
        return TINT_REGEN;
    }
    if (g_BattleActorStates[actor].status & STATUS_MANIPULATE) {
        return TINT_MANIPULATE;
    }
    g_BattleModels[actor].specialFlags &= ~BATTLE_MODEL_PULSE_TINT;
    return TINT_NONE;
}

static void BattleSetModelTint(s32 actor, s32 tint) {
    switch (g_BattleStatusTints[tint].mode) {
    case 0:
        g_BattleModels[actor].blendAlpha = 0;
        break;
    case 1:
        g_BattleModels[actor].blendAlpha = 0x800;
        break;
    case 2:
        g_BattleModels[actor].blendAlpha = 0xC00;
        break;
    }
    g_BattleModels[actor].colorR = g_BattleStatusTints[tint].r;
    g_BattleModels[actor].colorG = g_BattleStatusTints[tint].g;
    g_BattleModels[actor].colorB = g_BattleStatusTints[tint].b;
    g_BattleModels[actor].pulsePhase = 0;
}

static void BattleUpdateFrogModel(u8 actor);
static void BattleUpdateSmallScale(u8 actor);

void BattleUpdateUnitStatus(u8 actor) {
    if (g_BattleModels[actor].animControlFlags & ANIM_CTRL_STATUS_CHANGED) {
        if (actor < START_ENEMY) {
            g_BattlePartyShownStatusMasks[actor] = g_BattleData.actors[actor].status;
        }
        BattleUpdateFrogModel(actor);
        BattleUpdateSmallScale(actor);
        BattleSetModelTint(actor, BattleGetStatusTint(actor));
        g_BattleModels[actor].animControlFlags &= ~ANIM_CTRL_STATUS_CHANGED;
    }
    if (g_BattleActorStates[actor].fading != 0) {
        return;
    }
    if (g_BattleActorStates[actor].status & STATUS_PETRIFY) {
        g_BattleActorStates[actor].animSpeed = ANIM_SPEED_STOPPED;
        return;
    }
    g_BattleActorStates[actor].animSpeed = ANIM_SPEED_NORMAL;
    if (g_BattleActorStates[actor].status & STATUS_HASTE) {
        g_BattleActorStates[actor].animSpeed = ANIM_SPEED_FAST;
    }
    if (g_BattleActorStates[actor].status & STATUS_SLOW) {
        g_BattleActorStates[actor].animSpeed = ANIM_SPEED_SLOW;
    }
    if (g_BattleActorStates[actor].status & STATUS_STOP) {
        g_BattleActorStates[actor].animSpeed = ANIM_SPEED_STOPPED;
    }
    if (g_BattleActorStates[actor].status & STATUS_PARALYSIS) {
        g_BattleActorStates[actor].animSpeed = ANIM_SPEED_STOPPED;
    }
    if ((g_BattleActorStates[actor].status & STATUS_CONFUSE) &&
        g_BattleModels[actor].animId == g_BattleIdleAnimIds[actor]) {
        g_BattleModels[actor].rootRot.vy += 256;
    }
    if ((g_BattleActorStates[actor].status & STATUS_MANIPULATE) &&
        g_BattleModels[actor].animId == g_BattleIdleAnimIds[actor]) {
        if (g_BattleModels[actor].defaultRotY == 0) {
            g_BattleModels[actor].rootRot.vy = 0x800;
        } else {
            g_BattleModels[actor].rootRot.vy = 0;
        }
    }
    if (g_BattleModels[actor].specialFlags & BATTLE_MODEL_PULSE_TINT) {
        if (g_BattleModels[actor].pulsePhase < 16) {
            g_BattleModels[actor].blendAlpha += 128;
        } else {
            g_BattleModels[actor].blendAlpha -= 128;
        }
        g_BattleModels[actor].pulsePhase--;
        g_BattleModels[actor].pulsePhase &= 31;
    }
}

static void* BattleCreateStatusIconPacket(OT_TYPE* ot, SVECTOR* pos, s16 u, s16 v) {
    POLY_FT4* poly = g_BattlePrim;
    s32 depth;
    s32 otIndex;

    SetPolyFT4(poly);
    poly->tpage = MENU_TPAGE(1);
    poly->clut = GetClut(MENU_CLUT_X, MENU_CLUT_Y + 1);
    setRGB0(poly, 128, 128, 128);
    RotTrans(pos, (VECTOR*)g_BattleIconMatrix.t, &SCRATCH_S32(2));
    SetRotMatrix(&g_BattleIconMatrix);
    SetTransMatrix(&g_BattleIconMatrix);
    SCRATCH_S32(4) = SCRATCH_S32(5) = 0;
    depth = RotAverage4(&g_BattleStatusIconCorners[0], &g_BattleStatusIconCorners[1], &g_BattleStatusIconCorners[2],
                        &g_BattleStatusIconCorners[3], (s32*)&poly->x0, (s32*)&poly->x1, (s32*)&poly->x2,
                        (s32*)&poly->x3, &SCRATCH_S32(0), &SCRATCH_S32(2));
    SCRATCH_S32(0) = poly->x1 - poly->x0;
    if (SCRATCH_S32(0) < 16) {
        poly->x0 = poly->x1 - 15;
        poly->x2 = poly->x3 - 15;
        SCRATCH_S32(4) = 1;
    }
    SCRATCH_S32(0) = poly->y2 - poly->y0;
    if (SCRATCH_S32(0) < 16) {
        poly->y0 = poly->y1 = poly->y2 - 16;
        SCRATCH_S32(5) = 1;
    }
    if (SCRATCH_S32(4) == 1 && SCRATCH_S32(5) == 1) {
        setUV4(poly, u, v, u + 15, v, u, v + 16, u + 15, v + 16);
    } else {
        setUV4(poly, u, v, u + 15, v, u, v + 15, u + 15, v + 15);
    }
    depth >>= 2;
    if (depth >= 2) {
        // One past the end of DB.ot, which is the first entry of otStage
        if (depth > 0x1000) {
            otIndex = 0x1000;
        } else {
            otIndex = depth;
        }
    } else {
        otIndex = 2;
    }
    addPrim(&ot[otIndex], poly);
    return poly + 1;
}

static void BattleAddStatusIconToRender(s32 actorArg, s16 v) {
    u8 actor = actorArg;

    g_BattleStatusIconPos->vx = g_BattleModels[actor].bones[0].trans.vx;
    g_BattleStatusIconPos->vy = g_BattleActorStates[actor].iconHeight;
    g_BattleStatusIconPos->vz = g_BattleModels[actor].bones[0].trans.vz;
    g_BattlePrim = BattleCreateStatusIconPacket(g_CurrentDb->ot, g_BattleStatusIconPos,
                                                g_BattleStatusIconFrameU[(g_BattleStatusIconTimer >> 3) & 3], v);
    g_BattleStatusIconTimer++;
}

static void BattleGet4DigitsFromValue(s16 value, s16* digits) {
    s32 i;

    for (i = 0; i < 4; i++) {
        digits[3 - i] = value % 10;
        value /= 10;
    }
}

static void BattleAddStatusDigitsToRender(s32 actorArg, u8 value) {
    u8 actor = actorArg;

    g_BattleStatusDigitsPos->vx = g_BattleModels[actor].bones[0].trans.vx;
    g_BattleStatusDigitsPos->vy = g_BattleActorStates[actor].iconHeight;
    g_BattleStatusDigitsPos->vz = g_BattleModels[actor].bones[0].trans.vz;
    if (value != 0xFF) {
        BattleGet4DigitsFromValue(value, g_BattleStatusDigits);
        g_BattlePrim = BattleCreateStatusDigitsPackets(g_CurrentDb->ot, g_BattleStatusDigitsPos,
                                                       g_BattleStatusDigits[2], g_BattleStatusDigits[3]);
    }
}

static POLY_FT4* BattleCreateStatusDigitsPackets(OT_TYPE* ot, SVECTOR* pos, u8 digit1, u8 digit2) {
    POLY_FT4* polys[2];
    s32 i;
    s32 depth;
    s32 otIndex;
    s32 u;

    polys[0] = g_BattlePrim;
    polys[1] = (POLY_FT4*)g_BattlePrim + 40; // 40 whole POLY_FT4s: the original wastes the room of 39
    for (i = 0; i < 2; i++) {
        SetPolyFT4(polys[i]);
        polys[i]->tpage = MENU_TPAGE(1);
        polys[i]->clut = GetClut(MENU_CLUT_X, MENU_CLUT_Y + TEXT_WHITE);
        setRGB0(polys[i], 128, 128, 128);
    }
    RotTrans(pos, (VECTOR*)g_BattleIconMatrix.t, &SCRATCH_S32(2));
    SetRotMatrix(&g_BattleIconMatrix);
    SetTransMatrix(&g_BattleIconMatrix);
    SCRATCH_S32(4) = SCRATCH_S32(5) = 0;
    for (i = 0; i < 2; i++) {
        depth = RotAverage4(&g_BattleStatusDigitCorners[i][0], &g_BattleStatusDigitCorners[i][1],
                            &g_BattleStatusDigitCorners[i][2], &g_BattleStatusDigitCorners[i][3], (s32*)&polys[i]->x0,
                            (s32*)&polys[i]->x1, (s32*)&polys[i]->x2, (s32*)&polys[i]->x3, &SCRATCH_S32(0),
                            &SCRATCH_S32(2));
        SCRATCH_S32(0) = polys[i]->x1 - polys[i]->x0;
        if (SCRATCH_S32(0) < 8) {
            if (i == 0) {
                polys[0]->x0 = polys[0]->x1 - 7;
                polys[0]->x2 = polys[0]->x3 - 7;
            } else {
                polys[i]->x1 = polys[i]->x0 + 7;
                polys[i]->x3 = polys[i]->x2 + 7;
            }
            SCRATCH_S32(4) = 1;
        }
        SCRATCH_S32(0) = polys[i]->y2 - polys[i]->y0;
        if (SCRATCH_S32(0) < 8) {
            polys[i]->y0 = polys[i]->y1 = polys[i]->y2 - 8;
            SCRATCH_S32(5) = 1;
        }
    }
    if (SCRATCH_S32(4) == 1 && SCRATCH_S32(5) == 1) {
        u = (digit1 + 17) * 8;
        setUV4(polys[0], u, 0, u + 7, 0, u, 8, u + 7, 8);
        u = (digit2 + 17) * 8;
        setUV4(polys[1], u, 0, u + 7, 0, u, 8, u + 7, 8);
    } else {
        u = (digit1 + 17) * 8;
        setUV4(polys[0], u, 0, u + 7, 0, u, 7, u + 7, 7);
        u = (digit2 + 17) * 8;
        setUV4(polys[1], u, 0, u + 7, 0, u, 7, u + 7, 7);
    }
    depth >>= 2;
    if (depth >= 2) {
        if (depth > 0x1000) {
            otIndex = 0x1000;
        } else {
            otIndex = depth;
        }
    } else {
        otIndex = 2;
    }
    addPrim(&ot[otIndex], polys[1]);
    addPrim(&ot[otIndex], polys[0]);
    polys[1]++;
    return polys[1];
}

// Green when `flags` has DAMAGE_HEAL
static SPRT* BattleAddPopupSprite(OT_TYPE* ot, s16 x, s32 y, s32 u, u16 v, u16 w, u16 h, s32 flags) {
    DR_MODE* drMode = g_BattlePrim;
    SPRT* sprt = (SPRT*)(drMode + 20); // 20 whole DR_MODEs: the original wastes the room of 19

    SetDrawMode(drMode, 1, 0, MENU_TPAGE(0), NULL);
    SetSprt(sprt);
    if (!(flags & DAMAGE_HEAL)) {
        sprt->clut = GetClut(MENU_CLUT_X, MENU_CLUT_Y + TEXT_WHITE);
    } else {
        sprt->clut = GetClut(MENU_CLUT_X, MENU_CLUT_Y + TEXT_GREEN);
    }
    setRGB0(sprt, 128, 128, 128);
    setUV0(sprt, u, v);
    setWH(sprt, w, h);
    setXY0(sprt, x, y);
    addPrim(ot, sprt);
    addPrim(ot, drMode);
    sprt++;
    return sprt;
}

#ifdef BATTLE_POST_JP
// The mark over an enemy
void BattleDrawEnemyMarker(s32 slot) {
    u8 actor = slot;

    if (g_BattlePhase == BATTLE_PHASE_RUNNING && g_BattleMenuLocked == 0 && g_BattleEnemyMarkerHidden == 0) {
        g_BattlePrim = BattleAddPopupSprite(&g_CurrentDb->otFront[1], g_BattleModelScreenPos[actor].x + 3,
                                            (s16)(g_BattleModelScreenPos[actor].y - 14), 0, 208, 48, 16, 0);
    }
}
#endif

static void BattleDrawDamagePopup(s16 x, s16 y, s16 number, s16 height, s16 flags);
static u8 BattleGetDamageDigits(s32 number, s16* digits);

void BattleDamagePopupTick(void) {
    BattleDamagePopupSlot* slot = &g_BattleDetachedSlots[g_BattleDetachedCursor].damagePopup;

    switch (g_BattleDetachedSlots[g_BattleDetachedCursor].damagePopup.state) {
    case 0:
        slot->state = 1;
        slot->framesLeft = 11;
        slot->frame = 0;
        SCRATCH_S32(0) = g_BattleModels[slot->actor].boneIndices[0];
        BattleGetPartPosition(slot->actor, SCRATCH_S32(0), &g_BattleActorStates[slot->actor].popupBone.trans);
        g_BattleActorStates[slot->actor].popupBone.rot.vx = g_BattleActorStates[slot->actor].popupBone.rot.vy =
            g_BattleActorStates[slot->actor].popupBone.rot.vz = 0;
        g_BattleActorStates[slot->actor].popupBone.parentMatrix = &g_BattleStageBones[0].m;
        break;
    case 1:
        if (slot->framesLeft == 0) {
            slot->id = -1;
            return;
        }
        RotMatrixYXZ(&g_BattleActorStates[slot->actor].popupBone.rot, &g_BattleActorStates[slot->actor].popupBone.m);
        BattleUpdateMatrixWithSelfAndParentAndSetToGte(&g_BattleActorStates[slot->actor].popupBone);
        SCRATCH_S32(4) = RotTransPers(&g_BattleOrigin, &SCRATCH_S32(1), &SCRATCH_S32(2), &SCRATCH_S32(3));
        slot->screenX = SCRATCH_S32(1);
        slot->baseY = SCRATCH_S32(1) >> 16;
        slot->screenY = slot->baseY - g_BattlePopupHeights[slot->frame];
        if (slot->screenX < 24) {
            slot->screenX = 24;
        }
        if (slot->screenX > 296) {
            slot->screenX = 296;
        }
        if (slot->screenY < 16) {
            slot->screenY = 16;
        }
        if (slot->screenY > 150) {
            slot->screenY = 150;
        }
        BattleDrawDamagePopup(slot->screenX, slot->screenY, slot->damage, g_BattlePopupHeights[slot->frame++],
                              slot->damageFlags);
        g_BattleDetachedSlots[g_BattleDetachedCursor].damagePopup.framesLeft--;
        break;
    }
}

// x, y and height are not used: the slot has the place on the screen.
static void BattleDrawDamagePopup(s16 x, s16 y, s16 number, s16 height, s16 flags) {
    BattleDamagePopupSlot* slot = &g_BattleDetachedSlots[g_BattleDetachedCursor].damagePopup;
    s32 i;
    s32 offset;

    SCRATCH_S32(2) = BattleGetDamageDigits(number, g_BattlePopupDigits);
    switch (number) {
    case DAMAGE_TEXT_MISS:
        g_BattlePrim =
            BattleAddPopupSprite(&g_CurrentDb->otFront[1], slot->screenX - 12, slot->screenY, 128, 136, 24, 11, flags);
        return;
    case DAMAGE_TEXT_DEATH:
        g_BattlePrim =
            BattleAddPopupSprite(&g_CurrentDb->otFront[1], slot->screenX - 16, slot->screenY, 32, 224, 32, 10, flags);
        return;
    case DAMAGE_TEXT_RECOVERY:
        g_BattlePrim =
            BattleAddPopupSprite(&g_CurrentDb->otFront[1], slot->screenX - 24, slot->screenY, 32, 234, 32, 10, flags);
        g_BattlePrim =
            BattleAddPopupSprite(&g_CurrentDb->otFront[1], slot->screenX + 8, slot->screenY, 32, 244, 18, 10, flags);
        // BUG: goes on to the digits, which draw the first 8 columns of "Miss" for -3
        break;
    }
    offset = SCRATCH_S32(2) * 4;
    if (flags & DAMAGE_MP) {
        // "MP"
        g_BattlePrim = BattleAddPopupSprite(&g_CurrentDb->otFront[1], slot->screenX + offset + 1,
                                            (s16)(slot->screenY + 6), 128, 147, 15, 5, flags);
    }
    for (i = 0; i < SCRATCH_S32(2); i++) {
        g_BattlePrim = BattleAddPopupSprite(&g_CurrentDb->otFront[1], slot->screenX - 8 + offset, slot->screenY,
                                            g_BattlePopupDigits[3 - i], 136, 8, 11, flags);
        offset -= 9;
    }
}

// Texture columns of the number's four digits. Returns how many are shown.
static u8 BattleGetDamageDigits(s32 number, s16* digits) {
    s16 value = number;
    s32 i = 0;
    s32 quotient;
    s32 previous;
    s32 digitIndex;

    for (; i < 4; i++) {
        digitIndex = 3 - i;
        previous = value;
        value = quotient = previous / 10;
        digits[digitIndex] = (previous - quotient * 10) * 8 + 152;
    }
    for (i = 0; i < 3; i++) {
        if (digits[i] != 152) {
            return 4 - i;
        }
        digits[i] = 0;
    }
    return 1;
}

static void BattlePlayDeathSound(u8 actor, s16 sound, u8 enabled) {
    if (enabled) {
        g_AkaoCmd.opcode = AKAO_PLAY_SLOT0;
        g_AkaoCmd.params[0] = (g_BattleModelScreenPos[actor].prevX / 5 * 2) & 0x7E;
        g_AkaoCmd.params[1] = sound;
        AkaoExec();
    }
}

// The first frame of a death that goes on for `frames`. Returns the unit.
static inline s32 BattleDeathStart(s32 frames) {
    s32 actor;

    g_BattleEffectSlots[g_BattleEffectCursor].death.framesLeft = frames;
    g_BattleEffectSlots[g_BattleEffectCursor].death.state++;
    actor = g_BattleEffectSlots[g_BattleEffectCursor].death.actor;
    BattlePlayDeathSound(actor, SFX_ENEMY_DEATH, g_BattleEffectSlots[g_BattleEffectCursor].death.playSound);
    return actor;
}

// The unit is gone, and no longer holds up the battle.
static inline void BattleDeathFinish(s32 actor) {
    g_BattleModels[actor].specialFlags &= ~BATTLE_MODEL_LOADED;
    g_BattleActorStates[actor].flags &= ~ACTOR_DYING;
    g_BattleModels[actor].ready = 1;
}

// An enemy blends into red while its bones twist.
static void BattleDeathTwistStep(u8 slot) {
    s32 actor = g_BattleEffectSlots[slot].death.actor;
    s32 i;

    if (g_BattleEffectSlots[slot].death.framesLeft == 0) {
        g_BattleEffectSlots[slot].death.id = -1;
        BattleDeathFinish(actor);
        g_BattleActorStates[actor].animSpeed = ANIM_SPEED_NORMAL;
        BattleModelResetPose(actor);
    } else {
        g_BattleModels[actor].blendAlpha += 128;
        g_BattleModels[actor].colorR -= 16;
        for (i = 0; i < g_BattleModels[actor].numBones; i++) {
            g_BattleModels[actor].bones[i].rot.vy += 64;
        }
        g_BattleEffectSlots[slot].death.framesLeft--;
    }
}

void BattleDeathTwistTick(void) {
    s32 actor;

    switch (g_BattleEffectSlots[g_BattleEffectCursor].death.state) {
    case 0:
        actor = BattleDeathStart(14);
        g_BattleActorStates[actor].animSpeed = ANIM_SPEED_STOPPED;
        g_BattleModels[actor].colorR = 248;
        g_BattleModels[actor].colorG = 0;
        g_BattleModels[actor].colorB = 0;
        g_BattleModels[actor].blendAlpha = 0x800;
        BattleModelSetSemiTransparent(actor);
        /* fallthrough */
    case 1:
        BattleDeathTwistStep(g_BattleEffectCursor);
        break;
    }
}

// The usual death of an enemy: it blends into red and disappears.
static void BattleDeathFadeStep(u8 slot) {
    s32 actor = g_BattleEffectSlots[slot].death.actor;

    if (g_BattleEffectSlots[slot].death.framesLeft == 0) {
        g_BattleEffectSlots[slot].death.id = -1;
        BattleDeathFinish(actor);
        BattleModelResetPose(actor);
    } else {
        g_BattleModels[actor].blendAlpha += 128;
        g_BattleModels[actor].colorR -= 16;
        g_BattleEffectSlots[slot].death.framesLeft--;
    }
}

void BattleDeathFadeTick(void) {
    s32 actor;

    switch (g_BattleEffectSlots[g_BattleEffectCursor].death.state) {
    case 0:
        actor = BattleDeathStart(14);
        g_BattleModels[actor].colorR = 248;
        g_BattleModels[actor].colorG = 0;
        g_BattleModels[actor].colorB = 0;
        g_BattleModels[actor].blendAlpha = 0x800;
        BattleModelSetSemiTransparent(actor);
        /* fallthrough */
    case 1:
        BattleDeathFadeStep(g_BattleEffectCursor);
        break;
    }
}

// Every bone flies apart, spinning.
static void BattleDeathBreakApartStep(u8 slot) {
    s32 actor = g_BattleMovementSlots[slot].death.actor;
    s32 i;

    if (g_BattleMovementSlots[slot].death.framesLeft == 0) {
        g_BattleMovementSlots[slot].death.id = -1;
        BattleDeathFinish(actor);
        BattleModelResetPose(actor);
    } else {
        g_BattleModels[actor].blendAlpha += 128;
        if (g_BattleModels[actor].colorR != 0) {
            g_BattleModels[actor].colorR -= 16;
        }
        for (i = 0; i < g_BattleModels[actor].numBones; i++) {
            g_BattleModels[actor].bones[i].trans.vy +=
                g_BattleBreakApartSteps[g_BattleMovementSlots[slot].death.framesLeft - 1];
            g_BattleModels[actor].bones[i].rot.vx += 256;
            g_BattleModels[actor].bones[i].rot.vy += 256;
            g_BattleModels[actor].bones[i].rot.vz += 256;
        }
        g_BattleMovementSlots[slot].death.framesLeft--;
    }
}

void BattleDeathBreakApartTick(void) {
    s32 actor;

    switch (g_BattleMovementSlots[g_BattleMovementCursor].death.state) {
    case 0:
        g_BattleMovementSlots[g_BattleMovementCursor].death.framesLeft = 14;
        g_BattleMovementSlots[g_BattleMovementCursor].death.state++;
        actor = g_BattleMovementSlots[g_BattleMovementCursor].death.actor;
        BattlePlayDeathSound(actor, SFX_ENEMY_DEATH, g_BattleMovementSlots[g_BattleMovementCursor].death.playSound);
        g_BattleModels[actor].blendAlpha = 0x800;
        g_BattleModels[actor].colorR = g_BattleMovementSlots[g_BattleMovementCursor].death.red;
        g_BattleModels[actor].colorG = 0;
        g_BattleModels[actor].colorB = 0;
        BattleModelSetSemiTransparent(actor);
        /* fallthrough */
    case 1:
        BattleDeathBreakApartStep(g_BattleMovementCursor);
        break;
    }
}

// Melts into the ground.
static void BattleDeathMeltStep(u8 slot) {
    s32 actor = g_BattleEffectSlots[slot].death.actor;

    if (g_BattleEffectSlots[slot].death.framesLeft == 0) {
        g_BattleEffectSlots[slot].death.id = -1;
        BattleDeathFinish(actor);
        BattleModelResetPose(actor);
    } else {
        g_BattleModels[actor].blendAlpha += 128;
        g_BattleModels[actor].colorR -= 16;
        g_BattleActorStates[actor].scaleX += 256;
        g_BattleActorStates[actor].scaleY -= 256;
        g_BattleActorStates[actor].scaleZ += 256;
        g_BattleEffectSlots[slot].death.framesLeft--;
    }
}

void BattleDeathMeltTick(void) {
    s32 actor;

    switch (g_BattleEffectSlots[g_BattleEffectCursor].death.state) {
    case 0:
        actor = BattleDeathStart(14);
        g_BattleModels[actor].colorR = 248;
        g_BattleModels[actor].colorG = 0;
        g_BattleModels[actor].colorB = 0;
        g_BattleModels[actor].blendAlpha = 0x800;
        BattleModelSetSemiTransparent(actor);
        /* fallthrough */
    case 1:
        BattleDeathMeltStep(g_BattleEffectCursor);
        break;
    }
}

static void BattleDeathShakeTick(void) {
    s16 framesLeft = g_BattleDetachedSlots[g_BattleDetachedCursor].modelShake.framesLeft;
    s32 actor = g_BattleDetachedSlots[g_BattleDetachedCursor].modelShake.actor;
    s32 slot = g_BattleDetachedCursor;

    if (framesLeft == 0) {
        g_BattleDetachedSlots[slot].base.id = -1;
        return;
    }
    if (framesLeft == 58 || framesLeft == 64) {
        g_BattlePrim = BattleAddScreenFlash(250, 250, 250);
    }
    if (g_BattleDetachedSlots[slot].modelShake.framesLeft & 1) {
        g_BattleModels[actor].rootTrans.vz = g_BattleDetachedSlots[slot].modelShake.baseZ + 64;
    } else {
        g_BattleModels[actor].rootTrans.vz = g_BattleDetachedSlots[slot].modelShake.baseZ - 64;
    }
    g_BattleDetachedSlots[slot].modelShake.framesLeft--;
}

// Fades a boss into red over 64 ticks (over 4 seconds at VSync 4), then removes it.
// Shaking and screen flashes are handled by BattleDeathShakeTick (started by BattleDeathBossTick).
static void BattleDeathBossStep(u8 slot) {
    s32 actor = g_BattleEffectSlots[slot].death.actor;

    if (g_BattleEffectSlots[slot].death.framesLeft == 1) {
        g_BattleEffectSlots[slot].death.id = -1;
        BattleDeathFinish(actor);
        g_BattleModels[actor].colorR = 0;
        g_BattleModels[actor].blendAlpha = FP12_ONE;
        BattleModelResetPose(actor);
    } else {
        g_BattleModels[actor].blendAlpha += 32;
        g_BattleModels[actor].colorR -= 4;
        g_BattleEffectSlots[slot].death.framesLeft--;
    }
}

void BattleDeathBossTick(void) {
    s32 actor;
    s32 slot;

    switch (g_BattleEffectSlots[g_BattleEffectCursor].death.state) {
    case 0:
        g_BattleEffectSlots[g_BattleEffectCursor].death.framesLeft = 64;
        g_BattleEffectSlots[g_BattleEffectCursor].death.state++;
        actor = g_BattleEffectSlots[g_BattleEffectCursor].death.actor;
        BattlePlayDeathSound(actor, SFX_1C0, g_BattleEffectSlots[g_BattleEffectCursor].death.playSound);
        slot = BattleDetachedRegister(BattleDeathShakeTick);
        g_BattleDetachedSlots[slot].modelShake.actor = actor;
        g_BattleDetachedSlots[slot].modelShake.framesLeft = 64;
        g_BattleDetachedSlots[slot].modelShake.baseZ = g_BattleModels[actor].rootTrans.vz;
        g_BattleModels[actor].colorR = 255;
        g_BattleModels[actor].colorG = 0;
        g_BattleModels[actor].colorB = 0;
        g_BattleModels[actor].blendAlpha = 0x800;
        BattleModelSetSemiTransparent(actor);
        /* fallthrough */
    case 1:
        BattleDeathBossStep(g_BattleEffectCursor);
        break;
    }
}

// Morphed into an item: spins, squeezed flat, and fades to black.
static void BattleDeathMorphStep(u8 slot) {
    s32 actor = g_BattleEffectSlots[slot].death.actor;

    if (g_BattleEffectSlots[slot].death.framesLeft == 0) {
        g_BattleEffectSlots[slot].death.id = -1;
        BattleDeathFinish(actor);
    } else {
        g_BattleModels[actor].blendAlpha += 128;
        g_BattleModels[actor].colorR -= 8;
        g_BattleModels[actor].colorG -= 8;
        g_BattleModels[actor].colorB -= 8;
        g_BattleActorStates[actor].scaleX = 0;
        g_BattleActorStates[actor].scaleY = FP12_ONE;
        g_BattleActorStates[actor].scaleZ = FP12_ONE;
        g_BattleModels[actor].rootRot.vy += 256;
        g_BattleEffectSlots[slot].death.framesLeft--;
    }
}

void BattleDeathMorphTick(void) {
    s32 actor;

    switch (g_BattleEffectSlots[g_BattleEffectCursor].death.state) {
    case 0:
        actor = BattleDeathStart(16);
        g_BattleModels[actor].colorR = 128;
        g_BattleModels[actor].colorG = 128;
        g_BattleModels[actor].colorB = 128;
        g_BattleModels[actor].blendAlpha = 0;
        BattleModelSetSemiTransparent(actor);
        /* fallthrough */
    case 1:
        BattleDeathMorphStep(g_BattleEffectCursor);
        break;
    }
}

// Killed by Flash: rises, flat, and fades to black.
static void BattleDeathRiseStep(u8 slot) {
    s32 actor = g_BattleEffectSlots[slot].death.actor;

    if (g_BattleEffectSlots[slot].death.framesLeft == 0) {
        g_BattleEffectSlots[slot].death.id = -1;
        BattleDeathFinish(actor);
    } else {
        g_BattleModels[actor].blendAlpha += 128;
        g_BattleModels[actor].colorR -= 8;
        g_BattleModels[actor].colorG -= 8;
        g_BattleModels[actor].colorB -= 8;
        g_BattleActorStates[actor].scaleX = FP12_ONE;
        g_BattleActorStates[actor].scaleY = FP12_ONE;
        g_BattleActorStates[actor].scaleZ = 0;
        g_BattleModels[actor].rootTrans.vy -= 128;
        g_BattleEffectSlots[slot].death.framesLeft--;
    }
}

void BattleDeathRiseTick(void) {
    s32 actor;

    switch (g_BattleEffectSlots[g_BattleEffectCursor].death.state) {
    case 0:
        actor = BattleDeathStart(16);
        g_BattleModels[actor].colorR = 128;
        g_BattleModels[actor].colorG = 128;
        g_BattleModels[actor].colorB = 128;
        g_BattleModels[actor].blendAlpha = 0;
        BattleModelSetSemiTransparent(actor);
        /* fallthrough */
    case 1:
        BattleDeathRiseStep(g_BattleEffectCursor);
        break;
    }
}

static OT_TYPE* BattleAddScreenDarken(u8 r, u8 g, u8 b);
static POLY_G4* BattleAddGradientBand(s16 x, s16 y, s16 w, s16 h, u8* colors);
static OT_TYPE* BattleAddScreenFill(u8 r, u8 g, u8 b, s32 abr, OT_TYPE* ot);

void BattleFadeToBlackTick(void) {
    switch (g_BattleDetachedSlots[g_BattleDetachedCursor].screenFade.state) {
    case 0:
        g_BattleScreenFadeR = 0;
        g_BattleScreenFadeG = 0;
        g_BattleScreenFadeB = 0;
        g_BattleDetachedSlots[g_BattleDetachedCursor].screenFade.state = 1;
        g_BattleDetachedSlots[g_BattleDetachedCursor].screenFade.framesLeft = 15;
        g_BattleDetachedSlots[g_BattleDetachedCursor].screenFade.colorStep = 16;
        g_BattleScreenFadeActive = 1;
        g_BattlePrim = BattleAddScreenDarken(g_BattleScreenFadeR, g_BattleScreenFadeG, g_BattleScreenFadeB);
        g_BattleScreenFadeG = g_BattleScreenFadeB = g_BattleScreenFadeR +=
            g_BattleDetachedSlots[g_BattleDetachedCursor].screenFade.colorStep;
        g_BattleDetachedSlots[g_BattleDetachedCursor].screenFade.framesLeft--;
        break;
    case 1:
        if (g_BattleDetachedSlots[g_BattleDetachedCursor].screenFade.framesLeft == 0) {
            g_BattleScreenFadeR = 255;
            g_BattleScreenFadeG = 255;
            g_BattleScreenFadeB = 255;
            g_BattleDetachedSlots[g_BattleDetachedCursor].screenFade.state = 2;
            g_BattlePrim = BattleAddScreenDarken(g_BattleScreenFadeR, g_BattleScreenFadeG, g_BattleScreenFadeB);
            SetDispMask(0);
        } else {
            g_BattlePrim = BattleAddScreenDarken(g_BattleScreenFadeR, g_BattleScreenFadeG, g_BattleScreenFadeB);
            g_BattleScreenFadeG = g_BattleScreenFadeB = g_BattleScreenFadeR +=
                g_BattleDetachedSlots[g_BattleDetachedCursor].screenFade.colorStep;
            g_BattleDetachedSlots[g_BattleDetachedCursor].screenFade.framesLeft--;
        }
        break;
    case 2:
        g_BattlePrim = BattleAddScreenDarken(g_BattleScreenFadeR, g_BattleScreenFadeG, g_BattleScreenFadeB);
        SetDispMask(0);
        break;
    }
}

static void BattleOpeningBandsStep(s16 slot) {
    if (g_BattleDetachedSlots[slot].bands.framesLeft == 0) {
        g_BattleDetachedSlots[slot].base.id = -1;
        return;
    }
    g_BattlePrim =
        BattleAddGradientBand(0, g_BattleDetachedSlots[slot].bands.upperY, BATTLE_SCREEN_WIDTH, 47, g_BattleBandSolid);
    g_BattlePrim = BattleAddGradientBand(0, g_BattleDetachedSlots[slot].bands.upperY + 47, BATTLE_SCREEN_WIDTH, 32,
                                         g_BattleBandFadeOut);
    g_BattlePrim =
        BattleAddGradientBand(0, g_BattleDetachedSlots[slot].bands.lowerY, BATTLE_SCREEN_WIDTH, 32, g_BattleBandFadeIn);
    g_BattlePrim = BattleAddGradientBand(0, g_BattleDetachedSlots[slot].bands.lowerY + 32, BATTLE_SCREEN_WIDTH, 47,
                                         g_BattleBandSolid);
    g_BattleDetachedSlots[slot].bands.lowerY += 4;
    g_BattleDetachedSlots[slot].bands.upperY -= 4;
    g_BattleDetachedSlots[slot].bands.framesLeft--;
}

void BattleOpeningBandsTick(void) {
    s32 slot = g_BattleDetachedCursor;

    switch (g_BattleDetachedSlots[slot].bands.state) {
    case 0:
        g_BattleDetachedSlots[slot].bands.framesLeft = 21;
        g_BattleDetachedSlots[slot].bands.lowerY = 87;
        g_BattleDetachedSlots[slot].bands.upperY = 8;
        g_BattleDetachedSlots[slot].bands.state++;
        /* fallthrough */
    case 1:
        BattleOpeningBandsStep(slot);
        break;
    }
}

// colors: grey levels of the top and the bottom edge.
static POLY_G4* BattleAddGradientBand(s16 x, s16 y, s16 w, s16 h, u8* colors) {
    DR_MODE* dr0 = g_BattlePrim;
    DR_MODE* dr1;
    POLY_G4* poly;

    SetDrawMode(dr0, 1, 0, 2 << 5, NULL);
    dr1 = dr0 + 1;
    SetDrawMode(dr1, 1, 0, 1 << 5, NULL);
    poly = (POLY_G4*)(dr0 + 2);
    SetPolyG4(poly);
    SetSemiTrans(poly, 1);
    setRGB0(poly, colors[0], colors[0], colors[0]);
    setRGB1(poly, colors[0], colors[0], colors[0]);
    setRGB2(poly, colors[1], colors[1], colors[1]);
    setRGB3(poly, colors[1], colors[1], colors[1]);
    setXY4(poly, x, y, x + w, y, x, y + h, x + w, y + h);
    addPrim(g_CurrentDb->otScreen, dr1);
    addPrim(g_CurrentDb->otScreen, poly);
    addPrim(g_CurrentDb->otScreen, dr0);
    poly++;
    return poly;
}

OT_TYPE* BattleAddScreenFlash(u8 r, u8 g, u8 b) { return BattleAddScreenFill(r, g, b, 1, &g_CurrentDb->otFront[1]); }

static OT_TYPE* BattleAddScreenDarken(u8 r, u8 g, u8 b) {
    return BattleAddScreenFill(r, g, b, 2, g_CurrentDb->otScreen);
}

static OT_TYPE* BattleAddScreenFill(u8 r, u8 g, u8 b, s32 abr, OT_TYPE* ot) {
    DR_MODE* drMode = g_BattlePrim;
    POLY_F4* poly;

    SetDrawMode(drMode, 1, 0, (abr & 3) << 5, NULL);
    poly = (POLY_F4*)(drMode + 1);
    SetPolyF4(poly);
    SetSemiTrans(poly, 1);
    setRGB0(poly, r, g, b);
    setXY4(poly, 0, 8, BATTLE_SCREEN_WIDTH, 8, 0, BATTLE_VIEW_HEIGHT, BATTLE_SCREEN_WIDTH, BATTLE_VIEW_HEIGHT);
    addPrim(ot, poly);
    addPrim(ot, drMode);
    return (OT_TYPE*)(poly + 1);
}

// Swaps the model of a unit for the frog's and back, following its status.
static void BattleUpdateFrogModel(u8 actor) {
    BattleModelFile* file;
    s32 model;
    s32 frame;

    if (g_BattleActorStates[actor].status & STATUS_FROG) {
        if (g_BattleActorStates[actor].flags & ACTOR_FROG) {
            return;
        }
        g_BattleActorStates[actor].flags |= ACTOR_FROG;
        g_BattleActorStates[actor].modelFile = FROG_MODEL_FILE;
        g_BattleModels[actor].animId = ANIM_HURT_FROG;
    } else {
        if (!(g_BattleActorStates[actor].flags & ACTOR_FROG)) {
            return;
        }
        g_BattleActorStates[actor].flags &= ~ACTOR_FROG;
        if (actor < START_ENEMY) {
            g_BattleActorStates[actor].modelFile = actor;
            BattleRestorePlayerEffectAnims(actor);
        } else {
            g_BattleActorStates[actor].modelFile = 0;
#ifdef BATTLE_POST_JP
            g_BattleModels[actor].ready = 1;
#endif
        }
    }
#ifndef BATTLE_POST_JP
    g_BattleModels[actor].ready = 1;
#endif
    g_BattleModels[actor].animControlFlags |= ANIM_CTRL_RESTART;
    if (actor < START_ENEMY) {
        BattlePlayerInitModelWithSettings(actor);
        if (actor == g_BattleActingSlot) {
            if (g_BattleModels[actor].animId == ANIM_MAGIC || g_BattleModels[actor].animId == ANIM_ENEMY_SKILL ||
                g_BattleModels[actor].animId == ANIM_SUMMON || g_BattleModels[actor].animId == ANIM_USE_ITEM ||
                g_BattleModels[actor].animId == ANIM_USE_ITEM_ON_ENEMY) {
                g_BattleModels[actor].ready = 0;
                g_BattleModels[actor].animId = 16;
            }
        }
        model = g_BattleActorStates[actor].modelFile;
        file = g_BattleModelFiles[model];
        BattleExecuteUnitAnimScript(actor, MODEL_SETTINGS(file)->animScripts, file->animations, file);
    } else {
        BattleEnemyInitModelWithSettings(actor);
        // BUG: `model` and `frame` are never set here. No harm: BattleUpdateEnemyAnim takes the unit only.
        BattleUpdateEnemyAnim(actor);
    }
}

static void BattleUpdateSmallScale(u8 actor) {
    s32 slot;

    if (g_BattleActorStates[actor].status & STATUS_SMALL) {
        if (!(g_BattleActorStates[actor].flags & ACTOR_SMALL)) {
            g_BattleActorStates[actor].flags |= ACTOR_SMALL;
            slot = BattleDetachedRegister(BattleModelScaleTick);
            g_BattleDetachedSlots[slot].modelScale.actor = actor;
            g_BattleDetachedSlots[slot].modelScale.framesLeft = 16;
            g_BattleDetachedSlots[slot].modelScale.scaleStep = -128;
        }
    } else {
        if (g_BattleActorStates[actor].flags & ACTOR_SMALL) {
            g_BattleActorStates[actor].flags &= ~ACTOR_SMALL;
            slot = BattleDetachedRegister(BattleModelScaleTick);
            g_BattleDetachedSlots[slot].modelScale.actor = actor;
            g_BattleDetachedSlots[slot].modelScale.framesLeft = 16;
            g_BattleDetachedSlots[slot].modelScale.scaleStep = 128;
        }
    }
}

void BattleModelScaleTick(void) {
    if (g_BattleDetachedSlots[g_BattleDetachedCursor].modelScale.framesLeft == 0) {
        g_BattleDetachedSlots[g_BattleDetachedCursor].base.id = -1;
        return;
    }
    g_BattleModels[g_BattleDetachedSlots[g_BattleDetachedCursor].modelScale.actor].scale +=
        g_BattleDetachedSlots[g_BattleDetachedCursor].modelScale.scaleStep;
    g_BattleDetachedSlots[g_BattleDetachedCursor].modelScale.framesLeft--;
}

void BattleQueuedModelScaleTick(void) {
    if (g_BattleEffectSlots[g_BattleEffectCursor].modelScale.framesLeft == 0) {
        g_BattleEffectSlots[g_BattleEffectCursor].base.id = -1;
        g_BattleModels[g_BattleEffectSlots[g_BattleEffectCursor].modelScale.actor].ready = 1;
        return;
    }
    g_BattleModels[g_BattleEffectSlots[g_BattleEffectCursor].modelScale.actor].scale +=
        g_BattleEffectSlots[g_BattleEffectCursor].modelScale.scaleStep;
    g_BattleEffectSlots[g_BattleEffectCursor].modelScale.framesLeft--;
}

// BattleGetRndU16 is not declared in this file: with a prototype the code differs.
void BattleInitRain(void) {
    StageParticles* particles = &g_BattleStage.stage.particles;
    BattleModelSub* bone = particles->bones;
    u8* state = particles->state[0];
    s32 i;

    for (i = 0; i < NUM_RAIN_DROPS; i++, bone++, state += 2) {
        bone->trans.vx = (BattleGetRndU16() & 0x3FFF) - 0x2000;
        bone->trans.vy = -10000 - BattleGetRndU16() / 2;
        bone->trans.vz = (BattleGetRndU16() & 0x3FFF) - 0x2000;
        bone->rot.vx = 0;
        bone->rot.vy = 0;
        bone->rot.vz = 0;
        bone->parentMatrix = &g_BattleWorldView.m;
        state[0] = 0;
        state[1] = 0;
    }
}

static void* BattleAddRainSplash(OT_TYPE* ot, s16 u);
static void* BattleAddRainDrop(OT_TYPE* ot);

void BattleDrawRain(void) {
    StageParticles* particles = &g_BattleStage.stage.particles;
    BattleModelSub* bone = particles->bones;
    u8* state = particles->state[0];
    s32 i;

    for (i = 0; i < NUM_RAIN_DROPS; bone++, state += 2, i++) {
        switch (state[0]) {
        case 0:
            if (bone->trans.vy > 0) {
                state[0] = 1;
            } else {
                bone->trans.vy += 400;
            }
            break;
        case 8:
            state[0] = 0;
            bone->trans.vy = -10000 - BattleGetRndU16() / 2;
            break;
        default:
            bone->trans.vy = 0;
            break;
        }
        RotMatrixYXZ(&bone->rot, &bone->m);
        BattleUpdateMatrixWithSelfAndParentAndSetToGte(bone);
        if (state[0] == 0) {
            g_BattlePrim = BattleAddRainDrop(g_CurrentDb->ot);
        } else {
            state[0]++;
            state[1] += 32;
            g_BattlePrim = BattleAddRainSplash(g_CurrentDb->otShadow, state[1]);
        }
    }
}

static void* BattleAddRainSplash(OT_TYPE* ot, s16 u) {
    POLY_FT4* poly = g_BattlePrim;

    SetPolyFT4(poly);
    poly->tpage = 0x28A;
    poly->clut = GetClut(320, 510);
    setRGB0(poly, 128, 128, 128);
    RotTransPers4(&g_BattleRainSplashCorners[0], &g_BattleRainSplashCorners[1], &g_BattleRainSplashCorners[2],
                  &g_BattleRainSplashCorners[3], (s32*)&poly->x0, (s32*)&poly->x1, (s32*)&poly->x2, (s32*)&poly->x3,
                  &SCRATCH_S32(0), &SCRATCH_S32(2));
    setUV4(poly, u, 160, u + 32, 160, u, 192, u + 32, 192);
    addPrim(ot, poly);
    return poly + 1;
}

static void* BattleAddRainDrop(OT_TYPE* ot) {
    s32 p;
    s32 flag;
    LINE_G2* line = g_BattlePrim;
    s32 depth;
    s32 result;
    u8 color;

    SetLineG2(line);
    RotTransPers(&g_BattleRainDropEnds[0], (s32*)&line->x0, &p, &flag);
    result = RotTransPers(&g_BattleRainDropEnds[1], (s32*)&line->x1, &p, &flag);
    color = 128;
    setRGB1(line, color, color, color);
    color = 1;
    depth = result >> 2;
    setRGB0(line, color, color, color);
    if (depth >= 2) {
        if (depth > 0x1000) {
            depth = 0x1000;
        }
    } else {
        depth = 2;
    }
    addPrim(&ot[depth], line);
    return line + 1;
}

void BattleResetMessages(void) {
    s32 i;

    for (i = 0; i < LEN(g_BattleMessageQueue); i++) {
        g_BattleMessageQueue[i].stringId = -1;
    }
}

void BattleShowMessage(s32 id, s32 delay, s32 duration, s32 playSound) {
    s32 i = 0;
    // Plain indexing with i and a plain -1 give other code.
    s32 empty = -1;
    u8* durationPtr;
    BattleBannerMessage* slot;

    delay += 255; // one less, as it is kept in 8 bits
    durationPtr = &g_BattleMessageQueue[0].duration;
    slot = g_BattleMessageQueue;
    for (; i < LEN(g_BattleMessageQueue); i++) {
        if (slot->stringId == empty) {
            slot->stringId = id;
            g_BattleMessageQueue[i].delay = delay;
            g_BattleMessageQueue[i].playSound = playSound;
            if (!(u8)duration) {
                *durationPtr = BattleGetMessageDuration();
            } else {
                *durationPtr = duration;
            }
            return;
        }
        durationPtr += sizeof(BattleBannerMessage);
        slot++;
    }
}

void BattleUpdateMessages(void) {
    s32 i;
    s32 j;

    g_BattleWaitFlags |= BATTLE_WAIT_MESSAGE;
    if (g_BattleMessageQueue[0].stringId != -1) {
        if (g_BattleMessageQueue[0].delay == 0) {
            if (g_BattleMessageQueue[0].playSound != 0) {
                BattlePlaySoundCentered(SFX_2D7);
                g_BattleMessageQueue[0].playSound = 0;
            }
            if (g_BattleMessageQueue[0].duration == 0) {
                g_BattleMessageQueue[0].stringId = -1;
                for (i = 0; i < LEN(g_BattleMessageQueue); i++) {
                    if (g_BattleMessageQueue[0].stringId == -1) {
                        for (j = 0; j < LEN(g_BattleMessageQueue) - 1; j++) {
                            g_BattleMessageQueue[j].stringId = g_BattleMessageQueue[j + 1].stringId;
                            g_BattleMessageQueue[j].delay = g_BattleMessageQueue[j + 1].delay;
                            g_BattleMessageQueue[j].duration = g_BattleMessageQueue[j + 1].duration;
                            g_BattleMessageQueue[j].playSound = g_BattleMessageQueue[j + 1].playSound;
                        }
                        g_BattleMessageQueue[LEN(g_BattleMessageQueue) - 1].stringId = -1;
                    }
                }
            } else {
                BattleBannerSetMessage(g_BattleMessageQueue[0].stringId);
                g_BattleMessageQueue[0].duration--;
            }
            return;
        }
        g_BattleMessageQueue[0].delay--;
    }
    BattleBannerSetMessage(-1);
    g_BattleWaitFlags &= ~BATTLE_WAIT_MESSAGE;
}

void BattleSelectPlayerModelFiles(void) {
    s32 i;
    s32 pass;
    s32 file;
    s32 actor;

    for (i = 0; i < NUM_PARTY; i++) {
        if (g_BattleData.actors[i].charId == -1) {
            g_BattlePlayerModelFiles[i].file = NO_PLAYER_MODEL_FILE;
        } else {
            switch (g_BattleData.actors[i].charId) {
            case CHAR_BARRET:
                switch (SysGetPartyPlayerStructureAddressByPartyId(i)->weapon.weaponModel & 0xF0) {
                case 0x10:
                    g_BattlePlayerModelFiles[i].file = 11;
                    break;
                case 0x20:
                    g_BattlePlayerModelFiles[i].file = 12;
                    break;
                case 0x30:
                    g_BattlePlayerModelFiles[i].file = 13;
                    break;
                default:
                    g_BattlePlayerModelFiles[i].file = 1;
                    break;
                }
                break;
            case CHAR_VINCENT:
                switch (SysGetPartyPlayerStructureAddressByPartyId(i)->weapon.weaponModel & 0xF0) {
                case 0x10:
                    g_BattlePlayerModelFiles[i].file = 14;
                    break;
                case 0x20:
                    g_BattlePlayerModelFiles[i].file = 15;
                    break;
                default:
                    g_BattlePlayerModelFiles[i].file = 7;
                    break;
                }
                break;
            default:
                if (g_BattleData.activeEncounter.setup.stageID == STAGE_ID_FINAL &&
                    g_BattleData.actors[i].charId == CHAR_CLOUD) {
                    g_BattlePlayerModelFiles[i].file = 16;
                } else {
                    g_BattlePlayerModelFiles[i].file = g_BattleData.actors[i].charId;
                }
                break;
            }
        }
        g_BattlePlayerModelFiles[i].actor = i;
    }

    for (pass = 0; pass < 2; pass++) {
        for (i = 0; i < 2; i++) {
            if (g_BattlePlayerModelFiles[i].file > g_BattlePlayerModelFiles[i + 1].file) {
                file = g_BattlePlayerModelFiles[i].file;
                g_BattlePlayerModelFiles[i].file = g_BattlePlayerModelFiles[i + 1].file;
                g_BattlePlayerModelFiles[i + 1].file = file;
                actor = g_BattlePlayerModelFiles[i].actor;
                g_BattlePlayerModelFiles[i].actor = g_BattlePlayerModelFiles[i + 1].actor;
                g_BattlePlayerModelFiles[i + 1].actor = actor;
            }
        }
    }
}

s32 BattleGetMessageDuration(void) { return Savemap.battle_msg_speed / 4 + 4; }

void BattleWaitCdrom(void) {
    while (g_BattleCdromBusy) {
        BattleCdromReadChain();
    }
}
