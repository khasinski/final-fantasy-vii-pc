//! PSYQ=3.3 CC1=2.6.3 COMM=true
// The palettes of the units with their tints, and the summons and other effects that bring a model of their own.
#include "battle_version.h"
#include "battle/battle_private.h"
#include <inline_c.h>
#include <libetc.h>
#include "magic/sennkoku.h"

static void BattleTintModelClut(u8 actor);
static void BattleSummonTick(void);
static void BattleUpdateEffectModelAnim(void);
static void BattleLoadEffectModel(void);

s32 g_BattleShadowModel[119]; // from the disc
s32 g_BattleCursorModel[33] = {
    32, -63569920, 0, -77660160, 65384, -77594755, 76, -77660029, 76, 0, 0, 4, 1048584, 24, 805371903, 30875, 55551,
    1572864, 16, 805316403, 55551, 30875, 524288, 24, 805316403, 65535, 55551, 1048576, 8, 805316403, 30875, 65535,
    0,
};
s16 g_BattleEffectModelCamera[12] = {0, -1000, -3500, 0, 0, 0, 0, -1000, 5000, 0, 0, 0};
s32 g_BattleFrogModel[4431]; // from the disc
RECT g_BattleCaitSithClutRect;
RECT g_BattleModelClutRect;
EffectModel* g_BattleEffectModel;
u8 g_BattleEffectModelState;
BattleUnitClut g_BattleUnitCluts[NUM_BATTLE_ACTOR];
s16 g_BattleCurrentTargetMask;
u16 g_BattleTintedCluts[NUM_BATTLE_ACTOR][3][16];
u8 g_BattleEffectModelNotSummon;
#ifdef BATTLE_POST_JP
u8 g_BattleSavedSpecialFlags[NUM_BATTLE_ACTOR]; // specialFlags before the summon
#endif

void BattleStoreUnitClut(u32* pTim, s32 unit) {
    TIM_IMAGE tim;
    u32* dst = (u32*)&g_BattleUnitCluts[(u8)unit];
    s32 i;

    OpenTIM(pTim);
    ReadTIM(&tim);
    for (i = 0; i < 24; i++) {
        *dst++ = *tim.caddr++;
    }
}

void BattleLoadCaitSithPalette(void) {
    s32 i;

    for (i = 0; i < NUM_PARTY; i++) {
        if (g_BattleData.actors[i].charId == CHAR_CAITSITH) {
            g_BattleCaitSithClutRect.x = 16;
            g_BattleCaitSithClutRect.y = 480;
            g_BattleCaitSithClutRect.w = 16;
            g_BattleCaitSithClutRect.h = 3;
            BattleEnqueueLoadImage(&g_BattleCaitSithClutRect, (u32*)&g_BattleUnitCluts[i]);
        }
    }
}

void BattleUpdateModelCluts(void) {
    s32 i;

    for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
        BattleTintModelClut(i);
    }
    g_BattleModelClutRect.x = 0;
    g_BattleModelClutRect.y = 480;
    g_BattleModelClutRect.w = 16;
    g_BattleModelClutRect.h = 3 * NUM_BATTLE_ACTOR;
    BattleEnqueueLoadImage(&g_BattleModelClutRect, (u32*)g_BattleTintedCluts);
}

// Blends the palettes of a model towards its tint; colour 0 of each is transparent.
static void BattleTintModelClut(u8 actor) {
    ClutTintScratch* scratch = (ClutTintScratch*)getScratchAddr(8);
    s16 i;
    s16 j;
    u16 color;

    SetFarColor(g_BattleModels[actor].colorR, g_BattleModels[actor].colorG, g_BattleModels[actor].colorB);
    scratch->depth = g_BattleModels[actor].blendAlpha;
    for (i = 0; i < 3; i++) {
        for (j = 1; j < 16; j++) {
            color = g_BattleUnitCluts[actor].colors[i][j];
            scratch->semiTransBit = 0x8000;
            scratch->in.b = (color & 0x7C00) >> 7;
            scratch->in.g = (color & 0x3E0) >> 2;
            scratch->in.r = (color & 0x1F) << 3;
            gte_ldrgb(&scratch->in);
            gte_lddp(scratch->depth);
            gte_dpcs();
            gte_strgb(&scratch->out);
            scratch->out.b >>= 3;
            scratch->out.g >>= 3;
            scratch->out.r >>= 3;
            g_BattleTintedCluts[actor][i][j] =
                scratch->semiTransBit + (scratch->out.b << 10) + (scratch->out.g << 5) + scratch->out.r;
        }
    }
}

void BattleStartSummon(void) { BattleEffectRegister(BattleSummonTick); }

static void BattleFadeOutUntargetedEnemies(void) {
    s32 i;
    s32 j;

    for (i = START_ENEMY; i < LEN(g_BattleModels); i++) {
#ifdef BATTLE_POST_JP
        g_BattleSavedSpecialFlags[i] = g_BattleModels[i].specialFlags;
#endif
        g_BattleModels[i].animControlFlags |= ANIM_CTRL_FADE_OUT;
    }
    for (i = START_ENEMY; i < LEN(g_BattleModels); i++) {
#ifdef BATTLE_POST_JP
        if (g_BattleSavedSpecialFlags[i] & BATTLE_MODEL_HIDDEN) {
            g_BattleModels[i].animControlFlags &= ~ANIM_CTRL_FADE_OUT;
        }
#endif
        if ((g_BattleCurrentTargetMask >> i) & 1) {
            for (j = START_ENEMY; j < LEN(g_BattleModels); j++) {
                if (g_BattleHomePositions[i].vx == g_BattleHomePositions[j].vx &&
                    g_BattleHomePositions[i].vz == g_BattleHomePositions[j].vz) {
                    g_BattleModels[j].animControlFlags &= ~ANIM_CTRL_FADE_OUT;
                }
            }
        }
    }
}

static void BattleFadeInUntargetedEnemies(void) {
    s32 i;
    s32 j;

    for (i = START_ENEMY; i < LEN(g_BattleModels); i++) {
#ifdef BATTLE_POST_JP
        if (!((g_BattleCurrentTargetMask >> i) & 1) && !(g_BattleSavedSpecialFlags[i] & BATTLE_MODEL_HIDDEN)) {
#else
        if (!((g_BattleCurrentTargetMask >> i) & 1)) {
#endif
            g_BattleModels[i].animControlFlags |= ANIM_CTRL_FADE_IN;
            g_BattleModels[i].specialFlags &= ~BATTLE_MODEL_HIDDEN;
        }
    }
    for (i = START_ENEMY; i < LEN(g_BattleModels); i++) {
        if ((g_BattleCurrentTargetMask >> i) & 1) {
            for (j = START_ENEMY; j < LEN(g_BattleModels); j++) {
                if (i != j && g_BattleHomePositions[i].vx == g_BattleHomePositions[j].vx &&
                    g_BattleHomePositions[i].vz == g_BattleHomePositions[j].vz) {
                    g_BattleModels[j].animControlFlags &= ~ANIM_CTRL_FADE_IN;
                    g_BattleModels[j].specialFlags &= ~BATTLE_MODEL_HIDDEN;
                }
            }
        }
    }
}

static void BattleSummonTick(void) {
    s32 i;

    g_BattleEffectModelNotSummon = 0;
    switch (g_BattleEffectSlots[g_BattleEffectCursor].fade.state) {
    case 0:
        g_BattleEffectSlots[g_BattleEffectCursor].fade.state++;
        g_BattleEffectSlots[g_BattleEffectCursor].fade.framesLeft = 14;
        g_BattleModelFadeFrames = 14;
        BattlePlaySoundCentered(SFX_SUMMON_DISAPPEAR);
        for (i = 0; i < NUM_PARTY; i++) {
            g_BattleModels[i].animControlFlags |= ANIM_CTRL_FADE_OUT;
        }
        if (g_BattleSetupType == SETUP_PINCER) {
            BattleFadeOutUntargetedEnemies();
        }
        break;
    case 1:
        if (g_BattleEffectSlots[g_BattleEffectCursor].fade.framesLeft == 0) {
            g_BattleMenuLocked = 1;
            g_BattleModels[0].specialFlags |= BATTLE_MODEL_INACTIVE;
            g_BattleModels[1].specialFlags |= BATTLE_MODEL_INACTIVE;
            g_BattleModels[2].specialFlags |= BATTLE_MODEL_INACTIVE;
            g_BattleEffectSlots[g_BattleEffectCursor].fade.framesLeft = 45;
            g_BattleEffectSlots[g_BattleEffectCursor].fade.state++;
            switch (g_BattleModels[g_BattleActingSlot].attackEffectId) {
            case SUMMON_VAHAMUT:
                g_BattleEffectModel = MAGIC_Vahamut(g_BattleCurrentTargetMask, g_BattleActingSlot);
                break;
            case SUMMON_ODIN2:
                g_BattleEffectModel = MAGIC_Odin2(g_BattleCurrentTargetMask, g_BattleActingSlot);
                break;
            case SUMMON_ODIN1:
                g_BattleEffectModel = MAGIC_Odin1(g_BattleCurrentTargetMask, g_BattleActingSlot);
                break;
            case SUMMON_HADES:
                g_BattleEffectModel = MAGIC_Hades(g_BattleCurrentTargetMask, g_BattleActingSlot);
                break;
            case SUMMON_CHOCO0:
                g_BattleEffectModel = MAGIC_Choco0(g_BattleCurrentTargetMask, g_BattleActingSlot);
                break;
            case SUMMON_TITAN:
                g_BattleEffectModel = MAGIC_Titan(g_BattleCurrentTargetMask, g_BattleActingSlot);
                break;
            case SUMMON_RIVA:
                g_BattleEffectModel = MAGIC_Riva(g_BattleCurrentTargetMask, g_BattleActingSlot);
                break;
            case SUMMON_SIVA:
                g_BattleEffectModel = MAGIC_Siva(g_BattleCurrentTargetMask, g_BattleActingSlot);
                break;
            case SUMMON_IFLEET:
                g_BattleEffectModel = MAGIC_Ifleet(g_BattleCurrentTargetMask, g_BattleActingSlot);
                break;
            case SUMMON_LAMU:
                g_BattleEffectModel = MAGIC_Lamu(g_BattleCurrentTargetMask, g_BattleActingSlot);
                break;
            case SUMMON_PHOENIX:
                g_BattleEffectModel = MAGIC_Phoenix(g_BattleCurrentTargetMask, g_BattleActingSlot);
                break;
            case SUMMON_KUJATA:
                g_BattleEffectModel = MAGIC_Kujata(g_BattleCurrentTargetMask, g_BattleActingSlot);
                break;
            case SUMMON_TUPON:
                g_BattleEffectModel = MAGIC_Tupon(g_BattleCurrentTargetMask, g_BattleActingSlot);
                break;
            case SUMMON_ALEX:
                g_BattleEffectModel = MAGIC_Alex(g_BattleCurrentTargetMask, g_BattleActingSlot);
                break;
            case SUMMON_VAHAMUT2:
                g_BattleEffectModel = MAGIC_Vahamut2(g_BattleCurrentTargetMask, g_BattleActingSlot);
                break;
            case SUMMON_VAHAMUT0:
                g_BattleEffectModel = MAGIC_Vahamut0(g_BattleCurrentTargetMask, g_BattleActingSlot);
                break;
            case SUMMON_DEBUCHO:
                g_BattleEffectModel = MAGIC_Debucho(g_BattleCurrentTargetMask, g_BattleActingSlot);
                break;
            case SUMMON_KNIGHTS:
                MAGIC_Knights(g_BattleCurrentTargetMask, g_BattleActingSlot);
                g_BattleEffectSlots[g_BattleEffectCursor].base.id = -1;
                return;
            }
            BattleLoadEffectModel();
            g_BattleModels[EFFECT_MODEL_SLOT].specialFlags |= BATTLE_MODEL_NO_SHADOW;
            g_BattleEffectSlots[g_BattleEffectCursor].base.id = -1;
        } else {
            g_BattleEffectSlots[g_BattleEffectCursor].fade.framesLeft--;
        }
    }
}

void BattleStartEffectWithModel(s32 targetMask, s32 callbackArg) {
    g_BattleEffectModelNotSummon = 1;
    switch (g_BattleModels[g_BattleActingSlot].currentActionId) {
    case CMD_LIMIT:
        switch (g_BattleModels[g_BattleActingSlot].attackEffectId) {
        case LIMIT_EFFECT_DEATH:
            g_BattleEffectModel = MAGIC_DeathLimit(g_BattleCurrentTargetMask, g_BattleActingSlot);
            break;
        case LIMIT_EFFECT_TOY_SOLDIER:
            g_BattleEffectModel = MAGIC_ToySoldier(g_BattleCurrentTargetMask, g_BattleActingSlot);
            break;
        case LIMIT_EFFECT_MOG_DANCE:
            g_BattleEffectModel = MAGIC_MogDance(g_BattleCurrentTargetMask, g_BattleActingSlot);
            break;
        }
        break;
    case CMD_ENEMY_SKILL:
        switch (g_BattleModels[g_BattleActingSlot].attackEffectId) {
        case SKILL_EFFECT_DEATH_SENTENCE:
            g_BattleEffectModel = MAGIC_DeathSentence(g_BattleCurrentTargetMask, g_BattleActingSlot);
            break;
        case SKILL_EFFECT_ROULETTE:
            g_BattleEffectModel = MAGIC_Roulette(g_BattleCurrentTargetMask, g_BattleActingSlot);
            break;
        case SKILL_EFFECT_CHOCOBUCKLE:
            g_BattleEffectModel = MAGIC_Chocobuckle(g_BattleCurrentTargetMask, g_BattleActingSlot);
            break;
        case SKILL_EFFECT_ANGEL_WHISPER:
            g_BattleEffectModel = MAGIC_AngelWhisper(g_BattleCurrentTargetMask, g_BattleActingSlot);
            break;
        }
        break;
    case CMD_ENEMY_ATTACK:
        switch (g_BattleModels[g_BattleActingSlot].attackEffectId) {
        case ENEMY_EFFECT_JOKER:
            g_BattleEffectModel = MAGIC_Joker1(g_BattleCurrentTargetMask, g_BattleActingSlot);
            break;
        case ENEMY_EFFECT_RAISE:
            g_BattleEffectModel = MAGIC_EnemyRaise(g_BattleCurrentTargetMask, g_BattleActingSlot);
            break;
        }
        break;
    case CMD_MAGIC:
        switch (g_BattleModels[g_BattleActingSlot].attackEffectId) {
        case MAGIC_EFFECT_RAISE:
            g_BattleEffectModel = MAGIC_Raise(g_BattleCurrentTargetMask, g_BattleActingSlot);
            break;
        case MAGIC_EFFECT_ARAISE:
            g_BattleEffectModel = MAGIC_Araise(g_BattleCurrentTargetMask, g_BattleActingSlot);
            break;
        case MAGIC_EFFECT_DEATH:
            g_BattleEffectModel = MAGIC_Death(g_BattleCurrentTargetMask, g_BattleActingSlot);
            break;
        case MAGIC_EFFECT_CONFU:
            g_BattleEffectModel = MAGIC_Confu(g_BattleCurrentTargetMask, g_BattleActingSlot);
            break;
        }
        break;
    case CMD_ITEM:
        switch (g_BattleModels[g_BattleActingSlot].attackEffectId) {
        case ITEM_EFFECT_DEATH:
            g_BattleEffectModel = MAGIC_DeathItem(g_BattleCurrentTargetMask, g_BattleActingSlot);
            break;
        case ITEM_EFFECT_CONFU:
            g_BattleEffectModel = MAGIC_Confu(g_BattleCurrentTargetMask, g_BattleActingSlot);
            break;
        }
        break;
    }
    g_BattleModels[EFFECT_MODEL_SLOT].ready = 0;
    BattleLoadEffectModel();
    g_BattleModels[EFFECT_MODEL_SLOT].specialFlags |= BATTLE_MODEL_NO_SHADOW;
}

void BattleFadeInAfterSummon(void) {
    s32 i;
    s16 timer;

    if (g_BattleDetachedSlots[g_BattleDetachedCursor].fade.state == 0) {
        if (g_BattleEffectCount == 0) {
            for (i = 0; i < NUM_PARTY; i++) {
                g_BattleModels[i].animControlFlags |= ANIM_CTRL_FADE_IN;
#ifdef BATTLE_POST_JP
                if (Savemap.partyID[i] != CHAR_EMPTY) {
                    g_BattleModels[i].specialFlags &= ~BATTLE_MODEL_INACTIVE;
                }
#else
                g_BattleModels[i].specialFlags &= ~BATTLE_MODEL_INACTIVE;
#endif
            }
            if (g_BattleSetupType == SETUP_PINCER) {
                BattleFadeInUntargetedEnemies();
            }
            g_BattleModelFadeFrames = 14;
            g_BattleDetachedSlots[g_BattleDetachedCursor].fade.state = 1;
            g_BattleDetachedSlots[g_BattleDetachedCursor].fade.framesLeft = 14;
        }
    } else {
        timer = g_BattleDetachedSlots[g_BattleDetachedCursor].fade.framesLeft;
        if (timer == 0) {
            g_BattleDetachedSlots[g_BattleDetachedCursor].base.id = -1;
            g_BattleMenuLocked = 0;
            g_BattleModels[EFFECT_MODEL_SLOT].ready = 1;
        } else {
            g_BattleDetachedSlots[g_BattleDetachedCursor].fade.framesLeft = timer - 1;
        }
    }
}

static void BattleFadeOutEffectModel(void) {
    if (g_BattleDetachedSlots[g_BattleDetachedCursor].fade.state == 0) {
        g_BattleModelFadeFrames = 14;
        g_BattleModels[EFFECT_MODEL_SLOT].animControlFlags |= ANIM_CTRL_FADE_OUT;
        g_BattleDetachedSlots[g_BattleDetachedCursor].fade.state = 1;
        g_BattleDetachedSlots[g_BattleDetachedCursor].fade.framesLeft = 14;
    } else if (g_BattleDetachedSlots[g_BattleDetachedCursor].fade.framesLeft == 0) {
        g_BattleModels[EFFECT_MODEL_SLOT].specialFlags |= BATTLE_MODEL_INACTIVE;
        g_BattleModels[EFFECT_MODEL_SLOT].specialFlags &= ~BATTLE_MODEL_NO_SHADOW;
        g_BattleDetachedSlots[g_BattleDetachedCursor].base.id = -1;
        g_BattleModels[EFFECT_MODEL_SLOT].ready = 1;
        return;
    } else {
        g_BattleDetachedSlots[g_BattleDetachedCursor].fade.framesLeft--;
    }
    BattleModelStartFades(EFFECT_MODEL_SLOT);
    BattleUpdateEffectModelAnim();
    if (!(g_BattleModels[EFFECT_MODEL_SLOT].specialFlags & BATTLE_MODEL_INACTIVE)) {
        BattleDrawModel(EFFECT_MODEL_SLOT);
    }
}

void BattleEffectModelTick(void) {
    if (g_BattleEffectModelState == EFFECT_MODEL_ENDING) {
        g_BattleEffectSlots[g_BattleEffectCursor].base.id = -1;
        if (g_BattleEffectModelNotSummon == 0) {
            BattleDetachedRegister(BattleFadeInAfterSummon);
        } else {
            BattleDetachedRegister(BattleFadeOutEffectModel);
        }
    }
    if (g_BattleEffectModelState == EFFECT_MODEL_STARTING) {
        g_BattleEffectModelState = EFFECT_MODEL_RUNNING;
        g_BattleCameraReturning = 1;
        g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vx = g_BattleEffectModelStartPos.vx;
        g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vy = g_BattleEffectModelStartPos.vy;
        g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vz = g_BattleEffectModelStartPos.vz;
        g_BattleModels[EFFECT_MODEL_SLOT].rootRot.vy = g_BattleEffectModelStartRotY;
    }
    BattleModelStartFades(EFFECT_MODEL_SLOT);
    BattleUpdateEffectModelAnim();
    if (g_BattleEffectModelNotSummon && g_BattleEffectSlots[g_BattleEffectCursor].fade.state == 0) {
        g_BattleEffectSlots[g_BattleEffectCursor].fade.state = 1;
    } else if (!(g_BattleModels[EFFECT_MODEL_SLOT].specialFlags & BATTLE_MODEL_INACTIVE)) {
        BattleDrawModel(EFFECT_MODEL_SLOT);
    }
}

static void BattleUpdateEffectModelAnim(void) {
    if (!(g_BattleModels[EFFECT_MODEL_SLOT].specialFlags & BATTLE_MODEL_INACTIVE)) {
        BattleExecuteUnitAnimScript(EFFECT_MODEL_SLOT, HostPtr(g_BattleEffectModel->header.offsets[1]),
                                    &g_BattleEffectModel->header.offsets[2], g_BattleEffectModel);
    }
}

#ifdef RETAIL_JP
// Settings part of the file
typedef struct {
    u8* animScripts[8];
    u16 collisionRadius; // not used
    u16 shadowScaleX;
    u16 shadowScaleZ;
} BattleEffectModelSettings;
#endif

static void BattleLoadEffectModel(void) {
    EffectModelHeader* header = &g_BattleEffectModel->header;
#ifdef RETAIL_JP
    BattleEffectModelSettings* settings;
#else
    s32* offsets;
#endif
    s32 i;

    if (g_BattleEffectOnlyAction == 0) {
        header->offsets[1] += HostWord(g_BattleEffectModel);
#ifdef RETAIL_JP
        settings = HostPtr(header->offsets[1]);
#else
        offsets = HostPtr(header->offsets[1]);
#endif
        for (i = 0; i < 8; i++) {
#ifdef RETAIL_JP
            settings->animScripts[i] += header->offsets[1];
#else
            *offsets++ += header->offsets[1];
#endif
        }
        BattleUnitInitBonesAndMatrixes(EFFECT_MODEL_SLOT,
                                       g_BattleEffectModel->bytes + header->offsets[EFFECT_MODEL_SKELETON], 0);
#ifdef RETAIL_JP
        // offsets[1] is an address by now, so this reads the wrong place; later releases store 0
        settings = (BattleEffectModelSettings*)(g_BattleEffectModel->bytes + header->offsets[1]);
        g_BattleModels[EFFECT_MODEL_SLOT].shadowScaleX = settings->shadowScaleX;
        g_BattleModels[EFFECT_MODEL_SLOT].shadowScaleZ = settings->shadowScaleZ;
#else
        g_BattleModels[EFFECT_MODEL_SLOT].shadowScaleX = 0;
        g_BattleModels[EFFECT_MODEL_SLOT].shadowScaleZ = 0;
#endif
        g_BattleModels[EFFECT_MODEL_SLOT].deathType = 0;
        g_BattleModels[EFFECT_MODEL_SLOT].scale = FP12_ONE;
        g_BattleActorStates[EFFECT_MODEL_SLOT].animSpeed = ANIM_SPEED_NORMAL;
        g_BattleActorStates[EFFECT_MODEL_SLOT].cameraHeight = 0;
        g_BattleActorStates[EFFECT_MODEL_SLOT].cameraScale[0] = 448;
        g_BattleActorStates[EFFECT_MODEL_SLOT].cameraScale[1] = 512;
        g_BattleActorStates[EFFECT_MODEL_SLOT].cameraScale[2] = 448;
        g_BattleActorStates[EFFECT_MODEL_SLOT].cameraScale[3] = 0;
        for (i = 0; i < LEN(g_BattleActorStates[EFFECT_MODEL_SLOT].cameraViews[0]); i++) {
            g_BattleActorStates[EFFECT_MODEL_SLOT].cameraViews[0][i] = g_BattleEffectModelCamera[i];
            g_BattleActorStates[EFFECT_MODEL_SLOT].cameraViews[1][i] = g_BattleEffectModelCamera[i + 6];
        }
        g_BattleModels[EFFECT_MODEL_SLOT].blendAlpha = g_BattleModels[EFFECT_MODEL_SLOT].clutOffset = 0;
        g_BattleActorStates[EFFECT_MODEL_SLOT].textureOffset = 0;
        g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vz = 0;
        g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vy = 0;
        g_BattleModels[EFFECT_MODEL_SLOT].rootTrans.vx = 0;
        g_BattleModels[EFFECT_MODEL_SLOT].rootRot.vz = 0;
        g_BattleModels[EFFECT_MODEL_SLOT].rootRot.vx = 0;
        g_BattleModels[EFFECT_MODEL_SLOT].rootRot.vy = 0;
        for (i = 0; i < LEN(g_BattleModels[EFFECT_MODEL_SLOT].boneIndices); i++) {
            g_BattleModels[EFFECT_MODEL_SLOT].boneIndices[i] = 0;
        }
        BattleSetLoadTimToVram((u32*)(g_BattleEffectModel->bytes + header->offsets[header->numOffsets - 1]), 0, 0,
                               0);
    }
    g_BattleModels[EFFECT_MODEL_SLOT].specialFlags = BATTLE_MODEL_LOADED;
    g_BattleModels[EFFECT_MODEL_SLOT].animControlFlags = ANIM_CTRL_RESTART;
    g_BattleIdleAnimIds[EFFECT_MODEL_SLOT] = 0;
    g_BattleModels[EFFECT_MODEL_SLOT].animId = 0;
}
