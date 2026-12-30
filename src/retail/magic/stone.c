// Included by saikyo_wave.c and tbreath_blast.c.

extern SpriteRenderDesc g_MagicStone;
extern SpriteRenderDesc g_MagicImpactExact;

// A stone that rises and gets dark. There are 16 kinds. Where the animation has only seven, the original read on into the
// one behind it: two kinds show nothing, the others are the puffs of the hit.
void MagicDrawStone(void) {
    STONE_EFFECT* effect = CURRENT_EFFECT;
    SpriteAnim* frames;
    s32 kind;

    BattleSetBillboardMatrix(&effect->pos, 0x2000, 0);
    frames = g_MagicStone.frames;
    kind = effect->kind;
    if (kind >= frames->frameCount) {
        kind -= frames->frameCount + 2;
        g_MagicStone.frames = g_MagicImpactExact.frames;
    }
    g_MagicStone.frameIndex = kind;
    g_MagicStone.color.r = g_MagicStone.color.g = g_MagicStone.color.b = 128 - effect->frame * 8;
    if (kind >= 0) {
        g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicStone, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    }
    g_MagicStone.frames = frames;
    if (!g_BattlePaused) {
        effect->pos.vy -= 300;
        if (++effect->frame == 15) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
