// Draws the empty materia slots of a weapon or armor.
static void DrawEmptySlots(s32 x, s32 y, u8* slots) {
    RECT rect;
    s32 i;

    for (i = 0; i < NUM_MATERIA_ROW; i++) {
        if (slots[i] != SLOT_NONE && (slots[i] == SLOT_LINK_RIGHT || slots[i] == SLOT_GROWTH_LINK_RIGHT)) {
            SysMenuDrawTexturedRect(x + i * 16 - 8, y, 112, 48, 16, 16, 1, 0);
        }
    }
    for (i = 0; i < NUM_MATERIA_ROW; i++) {
        if (slots[i] != SLOT_NONE) {
            if (slots[i] >= SLOT_GROWTH) {
                SysMenuDrawTexturedRect(x + i * 16, y, 128, 48, 16, 16, 1, 0);
            } else {
                SysMenuDrawTexturedRect(x + i * 16, y, 112, 32, 16, 16, 1, 0);
            }
        }
    }
    setRECT(&rect, x - 2, y, 128, 11);
    SysMenuDrawScrollbarTrack(&rect);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(0), NULL);
}
