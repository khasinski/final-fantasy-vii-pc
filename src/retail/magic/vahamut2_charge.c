//! PSYQ=3.3 CC1=2.6.3
#include "vahamut2.h"

extern CVECTOR g_MagicOrbBaseColor;
extern SpriteRenderDesc g_MagicOrbDesc;
extern VectorWork* g_MagicOrbWork;
extern ModelRenderDesc g_MagicBallDesc;

// An orb that lights up on its way to the ball of energy
void MagicDrawEnergyOrb(void) {
    Vahamut2Effect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 p;

    if (frame < 10) {
        p = (frame << 12) / 10;
        SetFarColor(0, 0, 0);
        DpqColor(&g_MagicOrbBaseColor, 0x1000 - p, &g_MagicOrbDesc.color);
    } else {
        frame -= 10;
        if (frame < 10) {
            PRIM_WORD(g_MagicOrbDesc.color) = FT4_GREY_TRANS;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }

    MagicSetSpriteMatrix(&effect->pos, effect->scale, 0);
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicOrbDesc, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
    }
}

// Three orbs a frame. They come from the side that the dragon looks to, up to 67 degrees off its line of sight, and
// meet in the ball in front of its mouth.
void MagicSpawnEnergyOrbs(void) {
    Vahamut2Effect* effect = CURRENT_EFFECT;
    Vahamut2Effect* child;
    s32 i;

    if (!g_BattlePaused) {
        for (i = 0; i < 3; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawEnergyOrb)];
            g_MagicOrbWork->vector.vx = rand() & 0xFFF;
            g_MagicOrbWork->vector.vy = -0x400;
            g_MagicOrbWork->vector.vz = rand() % 0x300;
            RotMatrixYXZ(&g_MagicOrbWork->vector, &g_MagicOrbWork->matrix);
            // From here on it is the way from the ball to the orb.
            g_MagicOrbWork->vector.vx = rand() % 2000 + 3000;
            g_MagicOrbWork->vector.vy = 0;
            g_MagicOrbWork->vector.vz = 0;
            ApplyMatrixSV(&g_MagicOrbWork->matrix, &g_MagicOrbWork->vector, &g_MagicOrbWork->vector);
            child->pos.vx = g_MagicChargePos.vx + g_MagicOrbWork->vector.vx;
            child->pos.vy = g_MagicChargePos.vy + g_MagicOrbWork->vector.vy;
            child->pos.vz = g_MagicChargePos.vz + g_MagicOrbWork->vector.vz;
            child->velocity.vx = -g_MagicOrbWork->vector.vx / 20;
            child->velocity.vy = -g_MagicOrbWork->vector.vy / 20;
            child->velocity.vz = -g_MagicOrbWork->vector.vz / 20;
            child->scale = rand() % 0x300 + 0x300;
        }
        if (++effect->frame >= 22) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The ball in which the energy gathers. It swells when the beam starts and shrinks again.
void MagicDrawChargeBall(void) {
    Vahamut2Effect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 t;
    s32 scale;

    if (frame < 37) {
        t = (frame << 12) / 37;
        scale = (t * 0x800) >> 12;
    } else {
        frame -= 37;
        if (frame < 10) {
            t = (frame << 12) / 10;
            scale = ((t * 0x1800) >> 12) + 0x800;
        } else {
            frame -= 10;
            if (frame < 15) {
                t = (frame << 12) / 15;
                scale = (-(t * 0x1800) >> 12) + 0x2000;
            } else {
                effect->startFrame = EFFECT_DONE;
                return;
            }
        }
    }
    MagicSetSpriteMatrix(&g_MagicChargePos, scale, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicBallDesc, &g_CurrentDb->otFront[1], 0, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}
