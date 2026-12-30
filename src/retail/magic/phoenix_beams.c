//! PSYQ=3.3 CC1=2.6.3
#include "phoenix.h"

#define BEAMS 20

u8 g_MagicBeamTaken[BEAMS];
// Of the new beam: first the number of its place round the bird, then the direction of this place. A global,
// although only MagicAddBeams uses it.
s32 g_MagicBeamAngle;

// One beam of light a frame, every time at another place round the bird until all are taken.
void MagicAddBeams(void) {
    MagicPhoenixEffect* effect = CURRENT_EFFECT;
    MagicPhoenixEffect* beam;
    s32 i;

    if (!g_BattlePaused) {
        if (effect->frame == 0) {
            for (i = 0; i < BEAMS; i++) {
                g_MagicBeamTaken[i] = 0;
            }
        }
        beam = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBeam)];
        g_MagicBeamAngle = rand() % BEAMS;
        while (g_MagicBeamTaken[g_MagicBeamAngle]) {
            g_MagicBeamAngle = (g_MagicBeamAngle + 1) % BEAMS;
        }
        g_MagicBeamTaken[g_MagicBeamAngle] = 1;
        g_MagicBeamAngle = g_MagicBeamAngle * 0x1000 / BEAMS + rand() % 153;
        beam->pos.vx = rsin(g_MagicBeamAngle) * 1500 >> 12;
        beam->pos.vy = -500;
        beam->pos.vz = rcos(g_MagicBeamAngle) * 1500 >> 12;
        beam->velocity.vx = 0;
        beam->velocity.vz = 0;
        beam->velocity.vy = g_MagicBeamAngle;
        beam->scale = rand() % 250 + 50;
        beam->spin = rand() % 16 + 16;
        effect->frame++;
        if (effect->frame >= BEAMS) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
