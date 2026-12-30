//! PSYQ=3.6 CC1=2.6.3
#include "snova.h"

extern SuperNovaParticle g_BattleEffectSlots[];
extern SpriteRenderDesc g_SuperNovaParticle;
extern SpriteAnim* g_SuperNovaParticleFrames;
extern SpriteRenderDesc g_SuperNovaPulse;
extern SpriteAnim** g_SuperNovaPulseVariants[];
extern SVECTOR g_SuperNovaPulseRotation;
extern VECTOR g_SuperNovaPulseScale;
extern SpriteRenderDesc g_SuperNovaGlow;
extern SpriteAnim* g_SuperNovaGlowFrames;
extern SVECTOR g_SuperNovaGlowRotation;
extern VECTOR g_SuperNovaGlowScale;
extern SpriteRenderDesc g_SuperNovaStreak;
extern SpriteAnim* g_SuperNovaStreakFrames;
extern SVECTOR g_SuperNovaStreakRotation;
extern VECTOR g_SuperNovaStreakScale;

void MagicDrawSuperNovaParticle(void) {
    SuperNovaParticle* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, 0x1000, 0);
    g_SuperNovaParticle.frames = g_SuperNovaParticleFrames;
    g_BattlePrim = BattleSpriteAnimAdd(&g_SuperNovaParticle, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vy -= 50;
        if (++effect->frame == 20) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

static inline void SetParticleMatrix(SVECTOR* rotation, VECTOR* scale, SVECTOR* pos) {
    MATRIX matrix;

    RotMatrix(rotation, &matrix);
    ScaleMatrix(&matrix, scale);
    matrix.t[0] = pos->vx;
    matrix.t[1] = pos->vy;
    matrix.t[2] = pos->vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
}

void MagicDrawSuperNovaPulse(void) {
    SuperNovaParticle* effect = CURRENT_EFFECT;
    s16 level;

    SetParticleMatrix(&g_SuperNovaPulseRotation, &g_SuperNovaPulseScale, &effect->pos);
    g_SuperNovaPulse.frames = *g_SuperNovaPulseVariants[effect->variant];
    level = (rsin((0x800 / effect->duration) * effect->frame) * 128) >> 12;
    if (level > 128) {
        level = 128;
    }
    g_SuperNovaPulse.color.r = g_SuperNovaPulse.color.g = g_SuperNovaPulse.color.b = level;
    g_BattlePrim = BattleSpriteAnimAdd(&g_SuperNovaPulse, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused && ++effect->frame == effect->duration) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicDrawSuperNovaGlow(void) {
    SuperNovaParticle* effect = CURRENT_EFFECT;
    s16 level;

    SetParticleMatrix(&g_SuperNovaGlowRotation, &g_SuperNovaGlowScale, &effect->pos);
    g_SuperNovaGlow.frames = g_SuperNovaGlowFrames;
    g_SuperNovaGlow.frameIndex = effect->variant;
    level = (rsin(effect->frame * 68) * 128) >> 12;
    if (level > 128) {
        level = 128;
    }
    g_SuperNovaGlow.color.r = g_SuperNovaGlow.color.g = g_SuperNovaGlow.color.b = level;
    g_BattlePrim = BattleSpriteAnimAdd(&g_SuperNovaGlow, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused && ++effect->frame == 30) {
        effect->startFrame = EFFECT_DONE;
    }
}

void MagicSpawnSuperNovaGlows(void) {
    SuperNovaParticle* effect = CURRENT_EFFECT;
    SuperNovaParticle* glow;
    s32 y;

    if (!g_BattlePaused) {
        if (effect->frame % 5 == 0) {
            glow = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSuperNovaGlow)];
            glow->pos.vx = 200;
            y = effect->variant * 140;
            glow->pos.vy = y - 300 + (effect->variant == 3 ? 140 : 0);
            glow->pos.vz = 4000;
            glow->variant = effect->variant;
            if (++effect->variant == 4) {
                effect->startFrame = EFFECT_DONE;
            }
        }
        effect->frame++;
    }
}

void MagicDrawSuperNovaStreak(void) {
    SuperNovaParticle* effect = CURRENT_EFFECT;
    s16 level;

    SetParticleMatrix(&g_SuperNovaStreakRotation, &g_SuperNovaStreakScale, &effect->pos);
    g_SuperNovaStreak.frames = g_SuperNovaStreakFrames;
    g_SuperNovaStreak.frameIndex = effect->variant;
    level = (rcos(effect->frame * 20) * 256) >> 12;
    if (level > 128) {
        level = 128;
    }
    g_SuperNovaStreak.color.r = g_SuperNovaStreak.color.g = g_SuperNovaStreak.color.b = level;
    g_BattlePrim = BattleSpriteAnimAdd(&g_SuperNovaStreak, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        if (effect->age++ < 8) {
            effect->pos.vx += effect->velocity.vx;
            effect->velocity.vx -= effect->velocity.vx / 8;
        }
        if (++effect->frame == 50) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicSpawnSuperNovaStreaks(void) {
    SuperNovaParticle* effect = CURRENT_EFFECT;
    SuperNovaParticle* streak;

    if (!g_BattlePaused) {
        if (effect->frame % 10 == 0) {
            streak = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSuperNovaStreak)];
            streak->pos.vx = -3000;
            streak->pos.vy = effect->variant * 100 - 800;
            streak->pos.vz = 4000;
            streak->velocity.vx = 350;
            streak->frame = effect->variant * 10;
            streak->variant = effect->variant;
            streak->age = 0;
            if (++effect->variant == 4) {
                effect->startFrame = EFFECT_DONE;
            }
        }
        effect->frame++;
    }
}
