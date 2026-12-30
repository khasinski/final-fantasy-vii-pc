//! PSYQ=3.3 CC1=2.6.3

#include "hado.h"

#ifndef HADO_FRAMES
#define HADO_FRAMES 75
#endif

#ifndef HADO_LAUNCH_SOUND
#define HADO_LAUNCH_SOUND 0x176
#endif

#ifdef HADO_LATE_AIM
#define HADO_FIRST_FRAME 4 // the caster has raised its hands
#else
#define HADO_FIRST_FRAME 0
#endif

#define LAUNCH_FRAME 20
#define SPARKS_START 37
#define SPARKS_END 44
#define IMPACT_FRAME 40
#define BRIGHTEN_FRAME 54

// Gather the energy, launch the volley, scatter sparks off the targets
// as it reaches them and shake the camera until the end.
void MagicUpdateHado(void) {
    MagicHadoEffect* effect = CURRENT_EFFECT;
    MagicHadoEffect* child;
    SVECTOR offset;
    SVECTOR rotation;
    MATRIX m;
    s32 flag;
    s16 i;

    if (!g_BattlePaused) {
        if (effect->frame == HADO_FIRST_FRAME) {
#ifdef HADO_LATE_AIM
            BattleGetPartPosition(effect->caster, g_BattleModels[effect->caster].boneIndices[HADO_BONE], &effect->pos);
            offset.vx = g_MagicCenter.vx - effect->pos.vx;
            offset.vy = g_MagicCenter.vy - effect->pos.vy;
            offset.vz = g_MagicCenter.vz - effect->pos.vz;
            BattleMatrixFromDirection(&offset, &g_MagicBurstBasis);
            VectorNormalSS(&offset, &offset);
            effect->velocity.vx = (offset.vx * VOLLEY_SPEED) >> 12;
            effect->velocity.vy = (offset.vy * VOLLEY_SPEED) >> 12;
            effect->velocity.vz = (offset.vz * VOLLEY_SPEED) >> 12;
#endif
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawBurst)];
            child->pos.vx = effect->pos.vx;
            child->pos.vy = effect->pos.vy;
            child->pos.vz = effect->pos.vz;
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawGlow)];
            child->pos.vx = effect->pos.vx;
            child->pos.vy = effect->pos.vy;
            child->pos.vz = effect->pos.vz;
            BattlePlaySoundAtActor(0x174, effect->caster, AKAO_PAN_CENTER);
        }
        if (effect->frame == LAUNCH_FRAME) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPlume)];
            child->pos.vx = effect->pos.vx;
            child->pos.vy = effect->pos.vy;
            child->pos.vz = effect->pos.vz;
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawVolley)];
            child->pos.vx = effect->pos.vx;
            child->pos.vy = effect->pos.vy;
            child->pos.vz = effect->pos.vz;
            child->velocity.vx = effect->velocity.vx;
            child->velocity.vy = effect->velocity.vy;
            child->velocity.vz = effect->velocity.vz;
            BattlePlaySoundAtActor(HADO_LAUNCH_SOUND, effect->caster, AKAO_PAN_CENTER);
        }
        if (effect->frame == LAUNCH_FRAME) {
            BattleEffectRegister(MagicDrawFlare);
        }
        if (effect->frame == BRIGHTEN_FRAME) {
            BattleStartStageFade(0, 16);
        }
        if (effect->frame >= SPARKS_START && effect->frame < SPARKS_END) {
            for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                if ((g_MagicTargets >> i) & 1) {
                    child = &g_BattleDetachedSlots[BattleDetachedRegister(MagicDrawDrift)];
                    BattleGetPartPosition(i, FIRST_BONE(i), &child->pos);
                    offset.vy = 80;
                    offset.vx = offset.vz = 0;
                    rotation.vx = rand() % 4096;
                    rotation.vz = rand() % 4096;
                    rotation.vy = 0;
                    RotMatrixYXZ(&rotation, &m);
                    m.t[0] = m.t[1] = m.t[2] = 0;
                    SetRotMatrix(&m);
                    SetTransMatrix(&m);
                    RotTransSV(&offset, &child->velocity, &flag);
                }
            }
        }
        if (effect->frame == IMPACT_FRAME) {
            HIT_TARGETS();
#ifndef HADO_LATE_AIM
            BattlePlaySoundAtActor(SFX_BLAST, -1, AKAO_PAN_CENTER);
#endif
        }
        if (effect->frame > LAUNCH_FRAME) {
            g_BattleCameraTarget.vy += 16 - effect->frame % 2 * 32;
        }
        if (++effect->frame == HADO_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
