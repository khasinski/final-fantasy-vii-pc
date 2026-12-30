// The list of the exchange screen always has the same cursor and has taller lines.
#ifdef EX_INV
#define INVENTORY_CURSOR EX_INV
#define INVENTORY_TOP 56
#define INVENTORY_HEIGHT 162
#define INVENTORY_STEP 4
static void MateriaExchangeDrawInventory(void) {
#else
#define INVENTORY_CURSOR g_MateriaMenuTables[state]
#define INVENTORY_TOP 97
#define INVENTORY_HEIGHT 121
#define INVENTORY_STEP 3
static void MateriaDrawInventory(s32 state) {
#endif
    RECT rect;
    s32 i;
    s32 rows;
    s32 color;
#ifdef EX_INV
    s32 x;
    s32 y;
#endif

    SysMenuSavePoly();
    SysMenuSetPoly(g_MateriaPolyBuffer[g_MenuRenderBufferIndex]);
    SysMenuDebugMark(10);
    setRECT(&rect, 0, 5, 364, 219);
    SysMenuSetDrawenv(&g_MenuDrawEnvs[g_MenuRenderBufferIndex], &rect);
#ifdef EX_INV
    x = 246;
    y = 59;
#endif
    rows = MATERIA_LIST_ROWS;
    if (INVENTORY_CURSOR.scrolling != 0) {
        rows = MATERIA_LIST_ROWS + 1;
    }
    for (i = 0; i < rows; i++) {
        if (Savemap.materia[i + INVENTORY_CURSOR.rowOffset] != MATERIA_EMPTY) {
#ifdef EX_INV
            SysMenuDrawString(x, i * 16 + y + INVENTORY_CURSOR.scrollAnimY * INVENTORY_STEP,
#else
            SysMenuDrawString(246, i * 12 + 98 + INVENTORY_CURSOR.scrollAnimY * INVENTORY_STEP,
#endif
                              SysGetMateriaName(MATERIA_ID(Savemap.materia[i + INVENTORY_CURSOR.rowOffset])),
                              TEXT_WHITE);
        }
    }
    g_MateriaScrollbar.visibleRows = MATERIA_LIST_ROWS;
    g_MateriaScrollbar.totalRows = MAX_MATERIA_COUNT;
    g_MateriaScrollbar.topRow = INVENTORY_CURSOR.rowOffset;
    g_MateriaScrollbar.track.x = 352;
    g_MateriaScrollbar.track.y = INVENTORY_TOP;
    g_MateriaScrollbar.track.w = 10;
    g_MateriaScrollbar.track.h = INVENTORY_HEIGHT;
    SysMenuDrawScrollbar(&g_MateriaScrollbar);
    for (i = 0; i < rows; i++) {
        color = SysMenuGetMateriaColor(MATERIA_ID(Savemap.materia[i + INVENTORY_CURSOR.rowOffset]));
        if (Savemap.materia[i + INVENTORY_CURSOR.rowOffset] != MATERIA_EMPTY) {
#ifdef EX_INV
            SysMenuDrawTexturedRect(x - 16,
                                    ExchangePosition(y, i * 16 - 1) + INVENTORY_CURSOR.scrollAnimY * INVENTORY_STEP,
#else
            SysMenuDrawTexturedRect(232, i * 12 + 98 + INVENTORY_CURSOR.scrollAnimY * INVENTORY_STEP,
#endif
                                    128, 32, 16, 16, color, 0);
        }
    }
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(1), NULL);
    setRECT(&rect, 0, INVENTORY_TOP, 364, INVENTORY_HEIGHT);
    SysMenuSetDrawenv(&g_MenuDrawEnvs[g_MenuRenderBufferIndex], &rect);
    SysMenuRestorePoly();
}

#undef INVENTORY_CURSOR
#undef INVENTORY_TOP
#undef INVENTORY_HEIGHT
#undef INVENTORY_STEP
