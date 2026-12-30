//! PSYQ=3.3 CC1=2.6.3

// A thunderstorm over all targets.
#define ROCK_FADE_STEP 1024
#define SPARK_SCALE 0x3000
#define GROUND_GROWTH 0x480
#include "bolt.h"

extern MATRIX g_MagicBoltMatrix;
extern SpriteAnim g_MagicScreenBoltOtherFrames;
extern SpriteRenderDesc g_MagicScreenBolt;
extern MATRIX g_MagicScreenBoltMatrix;

// One bolt of many. It is seen for five frames, gets darker from the third on and throws up sparkles in each.
void MagicDrawBolt(void) {
    SpriteRenderDesc bolt = {&g_MagicBoltAnim, {0x80, 0x80, 0x80, PRIM_POLY_FT4 | PRIM_TRANS}};
    MagicBoltEffect* effect = CURRENT_EFFECT;
    SVECTOR pos;
    s32 frame = effect->frame;
    s32 i;

    if (frame < 0) {
        g_MagicBoltMatrix.m[0][0] = 0;
    } else if (frame < 1) {
        g_MagicBoltMatrix.m[0][0] = 0x2500;
    } else {
        frame--;
        if (frame < 4) {
            g_MagicBoltMatrix.m[0][0] = 0x2500;
            bolt.color.r = bolt.color.g = bolt.color.b = 128 - frame * 32;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }
    BattleSetMatrixPosition(&effect->pos, -500, &g_MagicBoltMatrix);
    SetRotMatrix(&g_MagicBoltMatrix);
    SetTransMatrix(&g_MagicBoltMatrix);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&bolt, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        for (i = 0; i < 3; i++) {
            pos.vx = effect->pos.vx + rand() % 1600 - 800;
            pos.vy = 0;
            pos.vz = effect->pos.vz + rand() % 1600 - 800;
            BattleSpawnSparkleEffect(&pos, 0x3000, 0x3000);
        }
        effect->frame++;
    }
}

#include "bolt_rock.c"

// Lightning over the whole screen. Four pictures, then the same four mirrored.
void MagicDrawScreenBolt(void) {
    MagicBoltEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame & 7;

    if (frame < 4) {
        g_MagicScreenBoltMatrix.m[0][0] = 0x1800;
    } else {
        frame -= 4;
        g_MagicScreenBoltMatrix.m[0][0] = -0x1800;
    }
    if (frame < 2) {
        g_MagicScreenBolt.frames = &g_MagicScreenBoltFrames;
    } else {
        g_MagicScreenBolt.frames = &g_MagicScreenBoltOtherFrames;
    }
    g_MagicScreenBolt.frameIndex = frame & 1;
    frame = effect->frame;
    if (frame < 4) {
        g_MagicScreenBolt.color.r = g_MagicScreenBolt.color.g = g_MagicScreenBolt.color.b = frame * 128 / 4;
    } else {
        frame -= 4;
        if (frame < 15) {
            g_MagicScreenBolt.color.r = g_MagicScreenBolt.color.g = g_MagicScreenBolt.color.b = 128;
        } else {
            frame -= 15;
            if (frame < 4) {
                g_MagicScreenBolt.color.r = g_MagicScreenBolt.color.g = g_MagicScreenBolt.color.b =
                    -(frame * 128) / 4 + 128;
            } else {
                effect->startFrame = EFFECT_DONE;
                return;
            }
        }
    }
    g_MagicScreenBoltMatrix.t[2] = ReadGeomScreen() * 8;
    SetRotMatrix(&g_MagicScreenBoltMatrix);
    SetTransMatrix(&g_MagicScreenBoltMatrix);
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicScreenBolt, &g_CurrentDb->otFront[1], 3, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

#include "bolt_spark.c"
#include "bolt_ground.c"

// Five bolts around the targets, each with rocks and a light on the ground, then sparks around every target and
// lightning over the screen.
void MagicUpdateBolt(void) {
    MagicBoltEffect* effect = CURRENT_EFFECT;
    MagicBoltEffect* child;
    MagicBoltEffect* ground;
    MagicRockEffect* rock;
    s32 i;
    s32 target;
    SVECTOR speed; // unused, like the two below: left over, MagicUpdateFlames in kaen2_ball.c throws flames with them
    SVECTOR rotation;
    MATRIX matrix;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        g_BattleStageTint.color.r = 0;
        g_BattleStageTint.color.g = 0;
        g_BattleStageTint.color.b = 0;
        BattleStartStageFade(0x800, 4);
    }
    if (effect->frame >= 6 && effect->frame < 26 && (effect->frame - 6) % 4 == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBolt)];
        child->pos.vx = g_MagicTargetCenter.vx + rand() % 3000 * 2 - 3000;
        child->pos.vy = 0;
        child->pos.vz = g_MagicTargetCenter.vz + rand() % 1500 * 2 - 1500;
        for (i = 0; i < 3; i++) {
            rock = (MagicRockEffect*)&g_BattleEffectSlots[BattleEffectRegister(MagicDrawRock)];
            rock->pos = child->pos;
            rock->velocity.vx = rand() % 200 - 100;
            rock->velocity.vy = -(rand() % 200 + 200);
            rock->velocity.vz = rand() % 200 - 100;
            rock->spin[0] = rand() % 10 - 5;
            rock->spin[1] = rand() % 20 - 10;
            rock->spin[2] = rand() % 40 - 20;
            rock->scale = rand() % 0x2400 + 0x400;
            rock->bounces = 0;
        }
        ground = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBoltGround)];
        ground->pos = child->pos;
    }
    if (effect->frame == 40) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_MagicTargets >> i) & 1) {
                BattleQueueTargetImpact(i);
            }
        }
    }
    if (effect->frame >= 24 && effect->frame < 28) {
        for (i = 0; i < 1; i++) {
            for (target = 0; target < NUM_BATTLE_ACTOR; target++) {
                if ((g_MagicTargets >> target) & 1) {
                    child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBoltSpark)];
                    BattleGetPartPosition(target, FIRST_BONE(target), &child->pos);
                    child->pos.vx += rand() % 2400 - 1200;
                    child->pos.vy += rand() % 2400 - 1200;
                    child->pos.vz += rand() % 2400 - 1200;
                }
            }
        }
    }
    if (effect->frame == 36) {
        BattleEffectRegister(MagicDrawScreenBolt);
    }
    if (effect->frame == 68) {
        BattleStartStageFade(0, 4);
    }
    if (effect->frame == 68) {
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}
