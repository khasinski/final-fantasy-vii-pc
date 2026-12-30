//! PSYQ=3.3 CC1=2.6.3
#include "kujata.h"
#include "magic/event_files.h"

#define STAGE_FADE_FRAMES 5
#define COLOR_LERP_FRAMES 5
#define CRYSTAL_FRAMES (KUJATA_GATHER_FRAMES + KUJATA_ASSEMBLE_FRAMES)
#define GLINT_LEAD_FRAMES 15
#define FLAME_LEAD_FRAMES 25
#define TEXTURE_WAIT_FRAMES 25
#define DOME_LEAD_FRAMES 15
#define SUMMON_FRAMES 30
#define WAVE_LEAD_FRAMES 45
#define IMPACT_FRAMES 30

// slot->frame counts from the start of the summon. Each subtraction makes frame local to the next phase.
// The frame numbers below refer to the controller, whose first update is frame 0.
void MagicUpdateAttack(void) {
    KujataEffect* slot = CURRENT_EFFECT;
    KujataEffect* child;
    BattleEvent* event;
    s32* parts;
    s32 frame;
    s32 i;

    CompMatrix(&g_BattleWorldView.m, &g_MagicPlace, &g_MagicView);
    if (!g_BattlePaused) {
        frame = slot->frame;
        if (frame < STAGE_FADE_FRAMES) {
            if (frame == 0) {
                g_BattleStageTint.color.r = 0x40;
                g_BattleStageTint.color.g = 0x40;
                g_BattleStageTint.color.b = 0;
                BattleStartStageFade(0xA00, STAGE_FADE_FRAMES);
                BattleEffectRegister(MagicUpdateRamp);
            }
        } else if ((frame -= STAGE_FADE_FRAMES) < KUJATA_STRIKE_FRAMES) {
            // 5. Lightning branches above the targets. The flashes and gathering shards run in parallel.
            if (frame == 0) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicSpawnLightning)];
                child->state = KUJATA_BOLTS;
                BattleEffectRegister(MagicGatherCrystal);
                BattleEffectRegister(MagicSpawnFlashes);
            }
            if (frame == 5) {
                BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x26F, 0x270, 0x271);
            }
        } else if ((frame -= KUJATA_STRIKE_FRAMES) < KUJATA_SWAY_FRAMES) {
            // 15. Prepare one outward displacement per crystal face while the bolts still sway.
            if (frame == 0) {
                BattleEffectRegister(MagicCalcShardBurst);
            }
        } else if ((frame -= KUJATA_SWAY_FRAMES) < CRYSTAL_FRAMES) {
            // 65. MagicDrawCrystal takes over from MagicGatherCrystal and turns each shard into place.
            if (frame == KUJATA_GATHER_FRAMES) {
                MagicStartColorLerp(&g_MagicStageColors[0], COLOR_LERP_FRAMES);
                BattleEffectRegister(MagicDrawCrystal);
            }
        } else if ((frame -= CRYSTAL_FRAMES) < KUJATA_ICE_FRAMES) {
            if (frame == 10) {
                BattleEffectRegister(MagicSpawnIceRays);
                BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x272, 0x273, 0x274);
            }
            if (frame == 15) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawIceBurst)];
                child->pos.vx = 0;
                child->pos.vy = -1000;
                child->pos.vz = 0;
            }
        } else if ((frame -= KUJATA_ICE_FRAMES) < KUJATA_SHATTER_FRAMES) {
            // MagicDrawCrystal scatters the faces on its own.
        } else if ((frame -= KUJATA_SHATTER_FRAMES) < GLINT_LEAD_FRAMES) {
            // 120. Glints return to the ground and overlap the first pillars.
            if (frame == 0) {
                MagicStartColorLerp(&g_MagicStageColors[1], COLOR_LERP_FRAMES);
                BattleEffectRegister(MagicGatherGlints);
            }
        } else if ((frame -= GLINT_LEAD_FRAMES) < KUJATA_PILLAR_FRAMES) {
            if (frame == 0) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawWhirl)];
                child->pos.vx = child->pos.vy = child->pos.vz = 0;
                child->rot.vx = child->rot.vy = child->rot.vz = 0;
                BattleEffectRegister(MagicSpawnPillars);
                BattleEffectRegister(MagicSpawnFireFlashes);
            }
        } else if ((frame -= KUJATA_PILLAR_FRAMES) < FLAME_LEAD_FRAMES) {
            // 165. Load the final textures while the flames jump towards the summon.
            if (frame == 0) {
                MagicStartColorLerp(&g_MagicStageColors[2], COLOR_LERP_FRAMES);
                MagicResetSmoke();
                BattleEffectRegister(MagicSpawnFlames);
            }
            if (frame == 1) {
                BattleEffectRegister(MagicDrawSmoke);
            }
            if (frame == 0) {
                event = BattleEventQueuePush(BATTLE_EVENT_LOAD_FILE);
                event->u.file = EVENT_FILE_KUJATA1;
                event->buffer = g_MagicTimData;
            }
            if (frame == 15) {
                BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x275, 0x276, 0x277);
            }
        } else if ((frame -= FLAME_LEAD_FRAMES) < TEXTURE_WAIT_FRAMES) {
            if (frame == TEXTURE_WAIT_FRAMES - 1) {
                // The file begins with the offsets of its parts in words.
                BattleWaitCdrom();
                parts = (s32*)g_MagicTimData;
                for (i = 1; i < 3; i++) {
                    BattleSetLoadTimToVram(&g_MagicTimData[parts[i]], 0, 0, 0);
                }
            }
        } else if ((frame -= TEXTURE_WAIT_FRAMES) < DOME_LEAD_FRAMES) {
            // 215. The dome expands. Place the model in world space just before its shadow starts.
            if (frame == 0) {
                BattleEffectRegister(MagicDrawDome);
                BattleEffectRegister(MagicSpawnRays);
            }
            if (frame == DOME_LEAD_FRAMES - 1) {
                event = BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_START);
                SetRotMatrix(&g_MagicPlace);
                SetTransMatrix(&g_MagicPlace);
                RotTrans(&g_MagicBodyStart, &g_MagicBodyStartWork->pos, &g_MagicBodyStartWork->flag);
                event->pos.vx = g_MagicBodyStartWork->pos.vx;
                event->pos.vy = g_MagicBodyStartWork->pos.vy;
                event->pos.vz = g_MagicBodyStartWork->pos.vz;
                event->u.rotY = g_MagicPlaceAngle.vy + 0x800;
                g_BattleModels[EFFECT_MODEL_SLOT].scale = 0xD00;
            }
        } else if ((frame -= DOME_LEAD_FRAMES) < SUMMON_FRAMES) {
            if (frame == 0) {
                BattleEffectRegister(MagicDrawSummonShadow);
                BattleStartStageFade(0, 10);
            }
        } else if ((frame -= SUMMON_FRAMES) < WAVE_LEAD_FRAMES) {
            // 260. All enemies ride the ground wave. Only the selected targets receive the impact.
            if (frame == 0) {
                BattleEffectRegister(MagicUpdateWave);
                MagicAnimationRegister(ENEMY_TEAM_MASK, 0, 0, (void (*)())MagicStartFloatOnWave);
            }
            if (frame == 8) {
                MagicSpawnShake(120, 0, 20, 10);
                BattleAkaoCommand(AKAO_PLAY_THREE_SOUNDS, AKAO_PAN_CENTER, 0x278, 0x279, 0x27A);
            }
        }

        // The original always falls through here. Every earlier phase leaves frame below 45, so the first
        // non-negative result is at frame 305. A longer phase could queue an extra hit.
        frame -= WAVE_LEAD_FRAMES;
        if (frame < IMPACT_FRAMES) {
            if (frame == 0) {
                for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
                    if ((g_MagicTargetMask >> i) & 1) {
                        BattleQueueTargetImpact(i);
                    }
                }
            }
            if (frame == IMPACT_FRAMES - 2) {
                BattleEventQueuePush(BATTLE_EVENT_EFFECT_MODEL_END);
            }
        } else {
            g_BattleStageHideFlags = 0;
            slot->state = EFFECT_DONE;
        }
        slot->frame++;
    }
}
