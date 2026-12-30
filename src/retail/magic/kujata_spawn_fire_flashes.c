//! PSYQ=3.3 CC1=2.6.3
#include "kujata.h"

// A flash of light between the pillars of fire.
void MagicDrawFireFlash(void) {
    KujataEffect* slot = CURRENT_EFFECT;
    s32 frame = slot->frame;
    s32 scale;
    s32 t;

    if (frame < 2) {
        t = (frame << 12) / 2;
        scale = (slot->scale * t) >> 12;
        g_MagicFireFlashModel.color = 0;
    } else {
        frame -= 2;
        if (frame < 4) {
            t = (frame << 12) / 4;
            scale = slot->scale;
            g_MagicFireFlashModel.color = t;
        } else {
            slot->state = EFFECT_DONE;
            return;
        }
    }

    MagicSetSpriteMatrix(&slot->pos, scale, 0);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicFireFlashModel, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        slot->frame++;
    }
}

void MagicSpawnFireFlashes(void) {
    KujataEffect* slot = CURRENT_EFFECT;
    KujataEffect* child;
    s32 angle;
    s32 radius;

    if (!g_BattlePaused) {
        if ((slot->frame & 1) == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFireFlash)];
            angle = rand() & 0xFFF;
            radius = rand() % 1000 + 500;
            child->pos.vx = (radius * rsin(angle)) >> 12;
            child->pos.vy = rand() % 1000 - 1000;
            child->pos.vz = (radius * rcos(angle)) >> 12;
            child->scale = rand() % 3584 + 512;
        }
        slot->frame++;
        if (slot->frame >= KUJATA_PILLAR_FRAMES) {
            slot->state = EFFECT_DONE;
        }
    }
}
