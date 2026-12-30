// Included by reito.c and sekika.c.

// A spark that circles its place and rises.
void MagicDrawOrbitSpark(void) {
    SPARK_EFFECT* effect = CURRENT_EFFECT;
    SVECTOR pos;

    pos.vx = effect->pos.vx + (rcos(effect->angle) * effect->radius >> 12);
    pos.vz = effect->pos.vz + (rsin(effect->angle) * effect->radius >> 12);
    pos.vy = effect->pos.vy;
    BattleSetBillboardMatrix(&pos, 0x2000, 0);
    g_MagicSpark.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSpark, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vy -= 50;
        effect->angle += 0x100;
        effect->frame++;
        if (effect->frame == g_MagicSparkFrames) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
