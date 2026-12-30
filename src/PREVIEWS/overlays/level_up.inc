// BATRES and JoinParty include these helpers after the code that uses them.
// Each overlay has a private copy and shares the declarations in menu/levelup.h.

// The first index of g_StatGrowthRolls
enum { ROLLS_STAT, ROLLS_HP, ROLLS_MP };

static void GrowStat(LevelUpRow* p, s32 stat);
static void GrowMaxHp(LevelUpRow* p);
static void GrowMaxMp(LevelUpRow* p);

static void LoadLevelUpRow(LevelUpRow* p, SavePartyMember* c) {
    p->charId = c->char_id;
    p->level = c->level;
    p->baseStat[STAT_STRENGTH] = c->strength;
    p->baseStat[STAT_VITALITY] = c->vitality;
    p->baseStat[STAT_MAGIC] = c->magic;
    p->baseStat[STAT_SPIRIT] = c->spirit;
    p->baseStat[STAT_DEXTERITY] = c->dexterity;
    p->baseStat[STAT_LUCK] = c->luck;
    p->baseStat[ROW_HP] = c->hp_base;
    p->baseStat[ROW_MP] = c->mp_base;
    p->expBeforeGain = c->exp;
}

static void StoreLevelUpRow(LevelUpRow* p, SavePartyMember* c) {
    c->level = p->level;
    c->strength = p->stat[STAT_STRENGTH];
    c->vitality = p->stat[STAT_VITALITY];
    c->magic = p->stat[STAT_MAGIC];
    c->spirit = p->stat[STAT_SPIRIT];
    c->dexterity = p->stat[STAT_DEXTERITY];
    c->luck = p->stat[STAT_LUCK];
    c->hp_base = p->stat[ROW_HP];
    c->mp_base = p->stat[ROW_MP];
    c->exp = p->exp;
    c->exp_to_next_level = p->nextLevelThreshold - p->exp;
    c->level_progress_bar = 0;
    if (p->nextLevelThreshold != p->currentLevelThreshold) {
        c->level_progress_bar =
            (p->exp - p->currentLevelThreshold) * LEVEL_BAR_WIDTH / (p->nextLevelThreshold - p->currentLevelThreshold);
    }
    if (p->level >= MAX_LEVEL) {
        c->exp_to_next_level = 0;
        c->level_progress_bar = LEVEL_BAR_WIDTH;
    }
}

static void InitLevelUpRow(LevelUpRow* p) {
    s32 i;

    p->curve = g_CharacterTable[p->charId].curve;
    for (i = 0; i < LEN(p->stat); i++) {
        if (p->baseStat[i] == 0) {
            p->baseStat[i] = 1;
        }
        p->stat[i] = p->baseStat[i];
    }
    for (i = 0; i < LEN(p->levelThresholds); i++) {
        p->levelThresholds[i] = 0;
    }
}

// The opening threshold stays fixed for the results animation. The other two follow the character
// through each level gained and determine the progress bar in the save.
static void GiveExp(LevelUpRow* p) {
    s32 thresholdCount = 0;
    s32 i;
    u32 threshold;

    p->exp = p->expBeforeGain + p->expGain;
    if (p->exp > MAX_EXP) {
        p->exp = MAX_EXP;
    }
    p->initialLevelThreshold = SelectGrowthTierAndCalcExp(p, p->level - 1);
    p->currentLevelThreshold = p->initialLevelThreshold;
    while ((s16)p->level < MAX_LEVEL) {
        threshold = SelectGrowthTierAndCalcExp(p, p->level);
        p->nextLevelThreshold = threshold;
        if (thresholdCount < LEN(p->levelThresholds)) {
            p->levelThresholds[thresholdCount] = threshold;
            thresholdCount++;
        }
        if (p->exp < threshold) {
            break;
        }
        // Each growth roll consumes one random byte, in stat order, then HP and MP.
        for (i = 0; i < ROW_HP; i++) {
            GrowStat(p, i);
        }
        GrowMaxHp(p);
        GrowMaxMp(p);
        p->level++;
        p->currentLevelThreshold = threshold;
    }
}

// Returns total EXP required to advance past level. Sets the tier for the stat, HP and MP rolls.
// The original applies the destination threshold's multiplier to the whole sum, even across earlier tiers.
static s32 SelectGrowthTierAndCalcExp(LevelUpRow* p, s32 level) {
    s32 sum = 0;
    s32 i;

    p->growthTier = 0;
    if (level != 0) {
        if (level <= 60) {
            p->growthTier = (level - 1) / 10;
        } else {
            p->growthTier = (level - 61) / 20 + 6;
        }
    }
    for (i = 1; i <= level; i++) {
        sum += g_StatGrowthCurves[p->curve[CURVE_EXP]][p->growthTier].mul * i * i / 10;
    }
    return sum;
}

// Column of g_StatGrowthRolls: how far a stat is behind its curve, plus a random number from 1 to 8.
static s32 RollGrowthRank(s32 difference) {
    s32 value;

    value = difference + (SysGetRandomByteFromTable() & 7) + 1;
    if (value < 0) {
        value = 0;
    } else if (value >= sizeof(g_StatGrowthRolls[0]) / sizeof(g_StatGrowthRolls[0][0])) { // LEN would compare signed
        value = LEN(g_StatGrowthRolls[0]) - 1;
    }
    return value;
}

static s32 CalcStatGrowth(LevelUpRow* p, s32 level, s32 stat) {
    return g_StatGrowthCurves[p->curve[stat]][p->growthTier].mul * level / 100 +
           g_StatGrowthCurves[p->curve[stat]][p->growthTier].add;
}

static s32 CalcHpGrowth(LevelUpRow* p, s32 level) {
    return g_StatGrowthCurves[p->curve[ROW_HP]][p->growthTier].mul * level +
           g_StatGrowthCurves[p->curve[ROW_HP]][p->growthTier].add * 40;
}

static s32 CalcMpGrowth(LevelUpRow* p, s32 level) {
    return g_StatGrowthCurves[p->curve[ROW_MP]][p->growthTier].mul * level / 10 +
           g_StatGrowthCurves[p->curve[ROW_MP]][p->growthTier].add * 2;
}

static void GrowStat(LevelUpRow* p, s32 stat) {
    s32 value;

    value = p->stat[stat] +
            g_StatGrowthRolls[ROLLS_STAT][RollGrowthRank(CalcStatGrowth(p, p->level + 1, stat) - p->stat[stat])];
    if (value > 100) {
        value = 100;
    }
    p->stat[stat] = value;
}

static void GrowMaxHp(LevelUpRow* p) {
    s32 cur;
    s32 next;
    s32 value;

    cur = CalcHpGrowth(p, p->level);
    next = CalcHpGrowth(p, p->level + 1);
    value = p->stat[ROW_HP] +
            (next - cur) * g_StatGrowthRolls[ROLLS_HP][RollGrowthRank(cur * 100 / p->stat[ROW_HP] - 100)] / 100;
    if (value > MAX_HP) {
        value = MAX_HP;
    }
    p->stat[ROW_HP] = value;
}

static void GrowMaxMp(LevelUpRow* p) {
    s32 cur;
    s32 next;
    s32 value;

    cur = CalcMpGrowth(p, p->level);
    next = CalcMpGrowth(p, p->level + 1);
    value = p->stat[ROW_MP] +
            (next - cur) * g_StatGrowthRolls[ROLLS_MP][RollGrowthRank(cur * 100 / p->stat[ROW_MP] - 100)] / 100;
    if (value > MAX_MP) {
        value = MAX_MP;
    }
    p->stat[ROW_MP] = value;
}
