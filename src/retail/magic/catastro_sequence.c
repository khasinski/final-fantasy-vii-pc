//! PSYQ=3.3 CC1=2.6.3
#include "catastro.h"

#define CHARGE_FRAMES 15
#define BEAM_FRAMES 100
#define FLASHES 3
#define SMOKES 2
#define LINES 5
#define LINE_FRAMES 6 // how long MagicDrawLine shows one
#define BEAM_LENGTH 12500

#define BEAM_BEGIN 0 // at the weapon; the lines are placed along the beam

#define RANDOM(min, max) ((max) == (min) ? (max) : rand() % ((max) - (min)) + (min))

extern MATRIX g_MagicChargePlace;
MATRIX g_MagicBeamPlace;
extern VECTOR g_MagicBeamScale;
extern ModelRenderDesc g_MagicBeam;

// The beam leaves the weapon and widens, then its end runs over the ground from target to target.
void MagicUpdateBeam(void) {
    MagicCatastroEffect* effect = CURRENT_EFFECT;
    MagicCatastroEffect* part;
    s32 frame;
    s32 random;
    s32 radius;
    s32 length;
    s32 i;

    frame = effect->frame;
    if (frame < CHARGE_FRAMES) {
        if (!g_BattlePaused && effect->frame % 5 == 0) {
            BattleEffectRegister(MagicDrawGlow);
        }
        CompMatrix(&g_BattleWeaponModels[g_MagicCaster].bones[0].m, &g_MagicChargePlace, &g_MagicBeamView);
        BattleMatrixBillboardY(&g_MagicBeamView);
        g_MagicBeamScale.vx = frame * 0xD00 / CHARGE_FRAMES;
        ScaleMatrix(&g_MagicBeamView, &g_MagicBeamScale);
    } else if ((frame -= CHARGE_FRAMES) < BEAM_FRAMES) {
        if (!g_BattlePaused) {
            MagicMoveBeam(&g_MagicBeamEnd);
            MagicPushWave(&g_MagicBeamEnd);
            for (i = 0; i < FLASHES; i++) {
                part = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlash)];
                random = i * 0x1000 / FLASHES + rand() % (0x1000 / FLASHES);
                part->pos.vx = g_MagicBeamEnd.vx + (rsin(random) * 1000 >> 12);
                part->pos.vy = 0;
                part->pos.vz = g_MagicBeamEnd.vz + (rcos(random) * 1000 >> 12);
            }
            for (i = 0; i < SMOKES; i++) {
                part = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSmoke)];
                random = i * 0x1000 / SMOKES + rand() % (0x1000 / SMOKES);
                radius = rand() % 700 + 500;
                part->pos.vx = g_MagicBeamEnd.vx + (rsin(random) * radius >> 12);
                part->pos.vy = 0;
                part->pos.vz = g_MagicBeamEnd.vz + (rcos(random) * radius >> 12);
                part->scale = rand() % 8192 + 16384;
                part->velocity.vy = rand() % 50 + 50;
            }
        }
        length = MagicAimBeam(&g_MagicBeamStart, &g_MagicBeamEnd, &g_MagicBeamPlace);
        g_MagicBeamScale.vx = 0xD00;
        g_MagicBeamScale.vy = length * 0x1000 / BEAM_LENGTH;
        CompMatrix(&g_BattleWorldView.m, &g_MagicBeamPlace, &g_MagicBeamView);
        BattleMatrixBillboardY(&g_MagicBeamView);
        ScaleMatrix(&g_MagicBeamView, &g_MagicBeamScale);
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    SetRotMatrix(&g_MagicBeamView);
    SetTransMatrix(&g_MagicBeamView);
    g_BattlePrim = BattleModelAddPrims(&g_MagicBeam, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame < CHARGE_FRAMES + BEAM_FRAMES - LINE_FRAMES) {
            for (i = 0; i < LINES; i++) {
                part = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawLine)];
                part->pos.vx = part->velocity.vx = rand() % 3000 - 1500;
                random = rand() % 1500 + 500;
                part->pos.vy = RANDOM(1000, BEAM_LENGTH - random);
                part->pos.vz = part->velocity.vz = 0;
                part->pos.vy += BEAM_BEGIN;
                part->velocity.vy = part->pos.vy + random;
            }
        }
    }
}
