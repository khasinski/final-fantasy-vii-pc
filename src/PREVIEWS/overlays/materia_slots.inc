// Draws the materia slots of a weapon or armor with the materia in them.
static void DrawMateriaSlots(s32 x, s32 y, u8* slots, Materia* materia) {
    RECT rect;
    s32 i;

    for (i = 0; i < NUM_MATERIA_ROW; i++) {
        if (slots[i] != SLOT_NONE && (slots[i] == SLOT_LINK_RIGHT || slots[i] == SLOT_GROWTH_LINK_RIGHT)) {
            SysMenuDrawTexturedRect(x + i * 16 - 8, y, 112, 48, 16, 16, 1, 0);
        }
    }
    for (i = 0; i < NUM_MATERIA_ROW; i++) {
        if (slots[i] != SLOT_NONE) {
            if (materia[i].materiaId != MATERIA_NONE) {
                SysMenuDrawTexturedRect(x + i * 16, y, 128, 32, 16, 16, SysMenuGetMateriaColor(materia[i].materiaId),
                                        1);
            }
            if (slots[i] >= SLOT_GROWTH) {
                SysMenuDrawTexturedRect(x + i * 16, y, 128, 48, 16, 16, 1, 0);
            } else {
                SysMenuDrawTexturedRect(x + i * 16, y, 112, 32, 16, 16, 1, 0);
            }
        }
    }
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(1), NULL);
    setRECT(&rect, x - 2, y, 128, 11);
    SysMenuDrawScrollbarTrack(&rect);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(0), NULL);
}
