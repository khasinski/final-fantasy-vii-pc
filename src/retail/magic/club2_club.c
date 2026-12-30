//! PSYQ=3.3 CC1=2.6.3
#include "club2.h"
#include "draw_model.h"

// A spinning club flies to its place around the target, and bursts into a ring at the end or near the ground.
void MagicDrawRock(void) {
    MagicClubEffect* effect = &CLUB_EFFECTS[g_BattleEffectCursor];
    MagicClubEffect* ring;
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;

    rotation.vx = effect->pitch;
    rotation.vy = 0;
    rotation.vz = effect->roll;
    PLACE_MODEL(rotation, matrix, scale, effect->pos, effect->size);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicRockModels[effect->velocity.pad], 0, 128, BLEND_ADD, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= effect->pos.pad + 4 || effect->pos.vy >= -120) {
        ring = &CLUB_EFFECTS[BattleEffectRegister(MagicDrawRing)];
        ring->pos = effect->pos;
        ring->pos.vy = 0;
        ring->pitch = effect->pitch;
        ring->pitchSpin = rand() % 68 + 78;
        ring->size = effect->size + (rand() % 0x200 + 0x100);
        ring->growth = effect->size << 1;
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vx -= effect->velocity.vx >> 6;
        effect->velocity.vy -= effect->velocity.vy >> 6;
        effect->velocity.vz -= effect->velocity.vz >> 6;
        effect->pitch += effect->pitchSpin;
        effect->roll += effect->rollSpin;
        effect->size += effect->growth;
        effect->growth += effect->growth >> 6;
        effect->frame++;
    }
}
