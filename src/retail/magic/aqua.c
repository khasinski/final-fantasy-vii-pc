//! PSYQ=3.3 CC1=2.6.3
#include "effect.h"

// Bubbles swell and shrink everywhere in a box around the targets, on a stage in dark blue.
#define BUBBLE_COUNT 222
#define BUBBLES_PER_FRAME 2
#define BUBBLE_GROW_FRAMES 6
#define BUBBLE_LAST_FRAME 13 // shrunk to nothing
#define MAX_BUBBLE_SCALE 0x7000

#define BUBBLES_START 2
#define BUBBLES_END 33
#define HIT_FRAME 40 // the stage brightens from here on
#define ATTACK_LAST_FRAME 48
#define STAGE_LEVEL 0xC00    // how dark the stage gets
#define STAGE_LEVEL_STEP 384 // for each of eight frames

typedef struct {
    SVECTOR pos;
    s16 size; // the full one
    s16 scale;
    s16 growth;
    s16 shrink;
} MagicBubble;

// Of the attack: the box around the targets where bubbles appear. A task that draws bubbles uses only firstBubble.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 radius; // half the width
    s16 width;  // in x and z
    s16 bottom; // of the box, below pos
    s16 height;
    s16 scale; // of the bubbles
    s16 pad16;
    s16 firstBubble;
    s16 pad1A[3];
} HOST_SLOT MagicBubblesEffect;

extern MagicBubblesEffect g_BattleEffectSlots[];
extern SpriteRenderDesc g_MagicBubble;
s32 g_MagicTargets;
s32 g_MagicNextBubble;
MagicBubble g_MagicBubbles[BUBBLE_COUNT];

// The bubbles of one frame. Each grows to its size and shrinks away.
void MagicDrawBubbles(void) {
    MagicBubblesEffect* effect = CURRENT_EFFECT;
    s32 bubble = effect->firstBubble;
    s32 i;

    for (i = 0; i < BUBBLES_PER_FRAME; i++) {
        BattleSetBillboardMatrix(&g_MagicBubbles[bubble].pos, g_MagicBubbles[bubble].scale,
                                 -(g_MagicBubbles[bubble].scale >> 2));
        g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBubble, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
        if (!g_BattlePaused) {
            if (effect->frame < BUBBLE_GROW_FRAMES) {
                g_MagicBubbles[bubble].scale += g_MagicBubbles[bubble].growth;
                if (g_MagicBubbles[bubble].scale > MAX_BUBBLE_SCALE) {
                    g_MagicBubbles[bubble].scale = MAX_BUBBLE_SCALE;
                }
            } else if (effect->frame >= BUBBLE_GROW_FRAMES + 1) {
                g_MagicBubbles[bubble].scale -= g_MagicBubbles[bubble].shrink;
                if (g_MagicBubbles[bubble].scale < 0) {
                    g_MagicBubbles[bubble].scale = 0;
                }
            } else {
                g_MagicBubbles[bubble].scale = g_MagicBubbles[bubble].size;
            }
        }
        if (++bubble >= BUBBLE_COUNT) {
            bubble = 0;
        }
    }
    if (effect->frame >= BUBBLE_LAST_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// Adds bubbles, darkens the stage, and hits all targets near the end.
void MagicUpdateBubbles(void) {
    MagicBubblesEffect* effect;
    MagicBubblesEffect* bubbles;
    s32 scale;
    s32 size;
    s32 bubble;
    s32 i;
    s16 level;

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->frame >= BUBBLES_START && effect->frame < BUBBLES_END) {
        bubble = g_MagicNextBubble;
        bubbles = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBubbles)];
        bubbles->firstBubble = bubble;
        for (i = 0; i < BUBBLES_PER_FRAME; i++) {
            scale = rand() % 4096 + 2048;
            g_MagicBubbles[bubble].pos.vx = effect->pos.vx + rand() % effect->width - effect->radius;
            g_MagicBubbles[bubble].pos.vy = effect->pos.vy - rand() % effect->height + effect->bottom;
            g_MagicBubbles[bubble].pos.vz = effect->pos.vz + rand() % effect->width - effect->radius;
            size = (effect->scale * scale) >> 12;
            g_MagicBubbles[bubble].size = size;
            g_MagicBubbles[bubble].scale = 0;
            g_MagicBubbles[bubble].shrink = g_MagicBubbles[bubble].growth = size / BUBBLE_GROW_FRAMES;
            if (++bubble >= BUBBLE_COUNT) {
                bubble = 0;
            }
        }
        g_MagicNextBubble = bubble;
    }
    if (effect->frame < 8) {
        g_BattleStageTint.color.r = g_BattleStageTint.color.g = 0;
        g_BattleStageTint.color.b = 48;
        level = effect->frame * STAGE_LEVEL_STEP;
    } else if (effect->frame >= HIT_FRAME) {
        level = STAGE_LEVEL - (effect->frame - HIT_FRAME) * STAGE_LEVEL_STEP;
        if (level < 0) {
            level = 0;
        }
    } else {
        level = STAGE_LEVEL;
    }
    if (effect->frame == HIT_FRAME) {
        HIT_TARGETS();
    }
    if (effect->frame >= ATTACK_LAST_FRAME) {
        level = 0;
        g_BattleStageTint.color.b = 0;
        effect->startFrame = EFFECT_DONE;
    }
    g_BattleStageTint.level = level;
    effect->frame++;
}

void MagicBeginAnimation(void) {
    MagicBubblesEffect* effect = CURRENT_EFFECT;
    s32 half;

    effect->startFrame = EFFECT_DONE;
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateBubbles)];
    BattleEntityGetCenter(g_MagicTargets, &effect->pos);
    effect->pos.vy = -1536;
    effect->radius = 2560;
    effect->width = 5120;
    effect->scale = 2995;
    half = -(effect->pos.vy >> 1);
    effect->bottom = half;
    effect->height = half * 3;
    effect->bottom <<= 1;
}

void MagicStart(s32 targets, s32 caster) {
    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicBeginAnimation);
    g_MagicTargets = targets;
    g_MagicNextBubble = 0;
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targets), SFX_AQUALUNG);
}
