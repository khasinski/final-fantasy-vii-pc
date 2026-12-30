// Darkens the screen by the fade level and moves the level by step. Returns the
// new level, 0 (clear) to 255 (black).
static s32 MenuDoFade(s32 step) {
    RECT rect;

    setTile(g_PolyPtr.tile);
    SetSemiTrans(g_PolyPtr.tile, 1);
    g_PolyPtr.tile->x0 = 0;
    g_PolyPtr.tile->y0 = 0;
    g_PolyPtr.tile->w = 384;
    g_PolyPtr.tile->h = 232;
    g_PolyPtr.tile->r0 = g_MenuFadeLevel;
    g_PolyPtr.tile->g0 = g_MenuFadeLevel;
    g_PolyPtr.tile->b0 = g_MenuFadeLevel;
    AddPrim(g_CurrentOT, g_PolyPtr.tile++);
    setRECT(&rect, 0, 0, 255, 255);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(2), &rect);
    g_MenuFadeLevel += step;
    if (g_MenuFadeLevel < 0) {
        g_MenuFadeLevel = 0;
    }
    if (g_MenuFadeLevel > 255) {
        g_MenuFadeLevel = 255;
    }
    return g_MenuFadeLevel;
}
