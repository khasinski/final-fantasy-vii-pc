// Included by jammer2_start.c and daionpa.c.

#define WAVE_FRAME 30
#define PULSE_FRAME 54
#define PUFFS_START 57
#define PUFFS_END 64
#define HIT_FRAME 60
#define ATTACK_FRAMES 70

// Rings fly from the caster to the middle of the targets, then glints and puffs or bursts light up around each target.
void MagicUpdateAttack(void) {
    SVECTOR offset;
    SVECTOR rotation;
    MATRIX matrix;
    s32 flag;
    MagicJammerEffect* effect = CURRENT_EFFECT;
    MagicJammerEffect* child;
    s16 angle;
    s16 i;
    s16 j;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame < RING_SPAWN_FRAMES) {
        for (i = 0; i < 2; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRing)];
            child->pos.vx = effect->pos.vx;
            child->pos.vy = effect->pos.vy;
            child->pos.vz = effect->pos.vz;
            child->velocity.vx = (effect->velocity.vx - effect->pos.vx) / RING_FLIGHT;
            child->velocity.vy = (effect->velocity.vy - effect->pos.vy) / RING_FLIGHT;
            child->velocity.vz = (effect->velocity.vz - effect->pos.vz) / RING_FLIGHT;
            angle = rand() % 4096;
            offset.vx = (rcos(angle) * 100) >> 12;
            offset.vy = (rsin(angle) * 100) >> 12;
            offset.vz = 0;
            rotation.vx = rotation.vz = 0;
            rotation.vy = child->yaw =
                ratan2(effect->velocity.vx - effect->pos.vx, effect->velocity.vz - effect->pos.vz);
            RotMatrixYXZ(&rotation, &matrix);
            matrix.t[0] = child->velocity.vx;
            matrix.t[1] = child->velocity.vy;
            matrix.t[2] = child->velocity.vz;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&offset, &child->velocity, &flag);
            child->kind = rand() % RING_KINDS;
        }
    }
    if (effect->frame == WAVE_FRAME) {
        BattleEffectRegister(MagicDrawScreenWave);
#ifdef RETAIL_JP
        BattleStartStageFade(0x1000, 10);
        g_BattleStageTint.color.r = 0;
        g_BattleStageTint.color.g = ATTACK_GREEN;
        g_BattleStageTint.color.b = ATTACK_BLUE;
#endif
#ifdef ATTACK_WAVE_SOUND
        BattlePlaySoundAtActor(ATTACK_WAVE_SOUND, -1, AKAO_PAN_CENTER);
#endif
    }
    if (effect->frame == PULSE_FRAME) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_MagicTargets >> i) & 1) {
                child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPulse)];
                BattleGetPartPosition(i, FIRST_BONE(i), &child->pos);
            }
        }
        BattlePlaySoundAtActor(0x189, -1, AKAO_PAN_CENTER);
    }
    if (effect->frame >= PUFFS_START && effect->frame < PUFFS_END) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_MagicTargets >> i) & 1) {
                for (j = 0; j < 2; j++) {
                    child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPuff)];
                    BattleGetPartPosition(i, FIRST_BONE(i), &child->pos);
                    child->pos.vx += rand() % (PUFF_SPREAD * 2) - PUFF_SPREAD;
                    child->pos.vy += rand() % (PUFF_SPREAD * 2) - PUFF_SPREAD;
                    child->pos.vz += rand() % (PUFF_SPREAD * 2) - PUFF_SPREAD;
                    child->kind = rand() % ATTACK_PUFF_KINDS;
                    child->scale = rand() % 3 * 0x800 + 0x1000;
                    angle = rand() % 4096;
                    offset.vx = (rcos(angle) * 60) >> 12;
                    offset.vy = (rsin(angle) * 60) >> 12;
                    offset.vz = 0;
                    rotation.vx = rotation.vz = 0;
                    rotation.vy = rand() % 4096;
                    RotMatrixYXZ(&rotation, &matrix);
                    matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
                    SetRotMatrix(&matrix);
                    SetTransMatrix(&matrix);
                    RotTransSV(&offset, &child->velocity, &flag);
                }
            }
        }
    }
    if (effect->frame == HIT_FRAME) {
        for (i = 0; i < NUM_BATTLE_ACTOR; i++) {
            if ((g_MagicTargets >> i) & 1) {
                BattleQueueTargetImpact(i);
            }
        }
    }
    if (++effect->frame == ATTACK_FRAMES) {
        BattleStartStageFade(0, 10);
        effect->startFrame = EFFECT_DONE;
    }
}
