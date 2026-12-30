// Included by bushin2_pool.c and pink_start.c.

// Draws the drops until the attack is over.
void MagicUpdateDrops(void) {
    EffectSlot* effect = (EffectSlot*)CURRENT_EFFECT; // the two files have different types for the slots
    MagicDrop* drop = g_MagicDrops;

    for (g_MagicDropIndex = 0; g_MagicDropIndex < DROP_COUNT; g_MagicDropIndex++, drop++) {
        if (drop->startFrame == 1) {
            MagicDrawDrop();
            if (drop->startFrame == EFFECT_DONE) {
                drop->frame = 0;
                drop->startFrame = 0;
            }
        }
    }
    if (g_MagicDone == 1) {
        effect->startFrame = EFFECT_DONE;
    }
}

// Marks all drops as free and starts their task.
void MagicInitDrops(void) {
    MagicDrop* drop = g_MagicDrops;
    s16 i;

    for (i = 0; i < DROP_COUNT; i++) {
        drop->startFrame = drop->frame = 0;
        drop++;
    }
    BattleEffectRegister(MagicUpdateDrops);
}

// The index of a free drop. When there is none, a sound plays and the result is not set.
s16 MagicAddDrop(void) {
    MagicDrop* drop = g_MagicDrops;
    s16 i;

    for (i = 0; i < DROP_COUNT; i++, drop++) {
        if (drop->startFrame == 0) {
            drop->startFrame = 1;
            return i;
        }
    }
    BattlePlaySoundAtActor(SFX_CURE, -1, AKAO_PAN_CENTER);
    return 0;
}
