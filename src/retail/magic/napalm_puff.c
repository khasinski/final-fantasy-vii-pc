// Included by napalm.c and rocket.c.
extern SpriteRenderDesc g_MagicPuff;
extern SpriteAnim* g_MagicPuffAnims[];
extern s16 g_MagicPuffSizes[];
SpriteRenderDesc g_MagicDust;
s32 g_MagicDustFrames;

void MagicDrawPuff(void) {
    MagicNapalmEffect* effect = CURRENT_EFFECT;

    BattleSetBillboardMatrix(&effect->pos, g_MagicPuffSizes[effect->type], 0);
    g_MagicPuff.frameIndex = effect->frame;
    g_MagicPuff.frames = g_MagicPuffAnims[effect->type];
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicPuff, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (PUFF_DRIFTS(effect->type)) {
            effect->pos.vx += effect->velocity.vx;
            effect->pos.vy += effect->velocity.vy;
            effect->pos.vz += effect->velocity.vz;
        }
        effect->frame++;
        if (effect->frame == g_MagicPuffAnims[effect->type]->frameCount) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawDust(void) {
    MagicNapalmEffect* effect = CURRENT_DETACHED;

    BattleSetBillboardMatrix(&effect->pos, 0x1800, 0);
    g_MagicDust.frameIndex = effect->frame;
    g_MagicDust.color.r = g_MagicDust.color.g = g_MagicDust.color.b = 0x40 - effect->frame * 4;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicDust, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
        if (effect->frame >= g_MagicDustFrames) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
