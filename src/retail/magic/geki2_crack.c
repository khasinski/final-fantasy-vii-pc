// Included by geki2_wave.c and geki2_jp.c.

void MagicDrawTube(void) {
    MATRIX view;
    MATRIX matrix;
    MagicQuakeEffect* effect = CURRENT_EFFECT;

    RotMatrixYXZ(&g_MagicTubeRotation, &matrix);
    g_MagicTubeScale.vx = g_MagicTubeScale.vz = effect->frame << 9;
    ScaleMatrix(&matrix, &g_MagicTubeScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicTube.color = 128 - effect->frame * 6;
    g_MagicTube.model = g_MagicTubeModels[effect->frame % 4];
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicTube, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == 15) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
