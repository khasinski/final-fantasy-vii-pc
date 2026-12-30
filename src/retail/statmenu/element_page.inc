#define NUM_ELEMENT_EFFECTS 4
#define NUM_STATUS_EFFECTS 2
#define PAGE_LINE_HEIGHT 14

// The names of the elements (page 1) and of the statuses (page 2). White: the effect of the row holds.
static void DrawElementPage(s32 x, s32 y) {
    s32 row;
    s32 i;
    s32 active;
    s32 index;
    s32 labelX;
    s32 labelY;
    s32 baseY;
    u8* label;

    switch (g_StatPage) {
    case 1:
        SysMenuDrawString(x - 16, y - 16, g_StatElementLabels[0], TEXT_CYAN);
        SysMenuDrawString(x, y, g_StatElementLabels[2], TEXT_CYAN);
        SysMenuDrawString(x, y + 34, g_StatElementLabels[4], TEXT_CYAN);
        SysMenuDrawString(x, y + 68, g_StatElementLabels[5], TEXT_CYAN);
        SysMenuDrawString(x, y + 102, g_StatElementLabels[6], TEXT_CYAN);
        for (row = 0, baseY = y; row < NUM_ELEMENT_EFFECTS; row++) {
            labelX = x + ELEMENT_MARGIN;
            for (i = 0, index = 0, labelY = baseY; i < NUM_ELEMENTS; i++, index += ELEMENT_NAME_SIZE) {
                u32 mask = 1U << i;

                // GCC only matches with a scope of its own around the switch.
                {
                    switch (row) {
                    case 0:
                        active = g_ActiveCharacters[g_StatPartySlot].physicalAttackElements & mask;
                        break;
                    case 1:
                        active = g_ActiveCharacters[g_StatPartySlot].halvedElements & mask;
                        break;
                    case 2:
                        active = g_ActiveCharacters[g_StatPartySlot].nullifiedElements & mask;
                        break;
                    case 3:
                        active = g_ActiveCharacters[g_StatPartySlot].absorbedElements & mask;
                        break;
                    }
                }
                label = g_StatElementNames[0] + index;
                if (SysGetSingleStringWidth(label) + labelX > 350) {
                    labelY += PAGE_LINE_HEIGHT;
                    labelX = x + ELEMENT_MARGIN;
                }
                SysMenuDrawString(labelX, labelY, label, active ? TEXT_WHITE : TEXT_GREY);
                labelX += 10 + SysGetSingleStringWidth(label);
            }
            baseY += 34;
        }
        break;
    case 2:
        x -= 16;
        y -= 2;
        SysMenuDrawString(x - 14, y - 14, g_StatElementLabels[1], TEXT_CYAN);
        SysMenuDrawString(x - 10, y, g_StatElementLabels[2], TEXT_CYAN);
        SysMenuDrawString(x - 10, y + 72, g_StatElementLabels[3], TEXT_CYAN);
        for (row = 0, baseY = y; row < NUM_STATUS_EFFECTS; row++) {
            labelX = x + STATUS_MARGIN;
#ifdef STAT_POLYS_FOR_IMMUNITIES
            if (row == 1) {
                SysMenuSavePoly();
                SysMenuSetPoly(g_StatStatusPolys[g_MenuRenderBufferIndex]);
            }
#endif
            for (i = 0, index = 0, labelY = baseY; i < NUM_STATUSES; i++, index += STATUS_NAME_SIZE) {
                u32 mask;

                if (i == STATUS_UNUSED) {
                    continue;
                }
                mask = 1U << i;
                switch (row) {
                case 0:
                    active = g_ActiveCharacters[g_StatPartySlot].physicalAttackStatuses & mask;
                    break;
                case 1:
                    active = g_ActiveCharacters[g_StatPartySlot].immuneStatuses & mask;
                    break;
                }
                label = (u8*)&g_StatStatusNames + index;
                if (SysGetSingleStringWidth(label) + labelX > STATUS_RIGHT) {
                    labelY += PAGE_LINE_HEIGHT;
                    labelX = x + STATUS_MARGIN;
                }
                SysMenuDrawString(labelX + STATUS_INDENT, labelY, label, active ? TEXT_WHITE : TEXT_GREY);
                labelX += 6 + SysGetSingleStringWidth(label);
            }
            baseY += 72;
        }
#ifdef STAT_POLYS_FOR_IMMUNITIES
        SysMenuRestorePoly();
#endif
        break;
    }
}
