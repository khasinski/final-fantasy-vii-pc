// The body of a function that search and scope share. They define its differences: HIT_FRAME and HIT_SIGHT_TARGETS().

SVECTOR g_MagicDirection;

// Two pairs of beams swing about the line to the target.
void MagicUpdateSight(void) {
    MagicSightEffect* effect = CURRENT_EFFECT;
    MagicSightEffect* beam;
    SVECTOR unused[6]; // the original reserves this space
    s16 length;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        g_MagicDirection.vx = effect->targetPos.vx - effect->pos.vx;
        g_MagicDirection.vy = effect->targetPos.vy - effect->pos.vy;
        g_MagicDirection.vz = effect->targetPos.vz - effect->pos.vz;
        length = SquareRoot0(g_MagicDirection.vx * g_MagicDirection.vx + g_MagicDirection.vy * g_MagicDirection.vy +
                             g_MagicDirection.vz * g_MagicDirection.vz);
        for (i = 0; i < 4; i++) {
            beam = &g_BattleEffectSlots[BattleEffectRegister((void (*)(void))MagicDrawSight)];
            beam->pos.vx = effect->pos.vx;
            beam->pos.vy = effect->pos.vy;
            beam->pos.vz = effect->pos.vz;
            beam->targetPos.vy = ratan2(effect->targetPos.vx - effect->pos.vx, effect->targetPos.vz - effect->pos.vz);
            beam->index = i;
            beam->length = length;
            beam->scale = length * 0x1500 / 2800;
        }
    }
    if (effect->frame == HIT_FRAME) {
        HIT_SIGHT_TARGETS();
    }
    if (++effect->frame == 40) {
        effect->startFrame = EFFECT_DONE;
        BattleStartStageFade(0, 10);
    }
}
