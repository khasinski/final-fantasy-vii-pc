// The event debugger, up to FieldDebugPrintValue

#define ACTOR_PAGE_ON (g_DebugCtrlPageOn | (g_DebugActorFlags & DEBUG_PAGE))
// One finished row of DebugUpdateActor: into the page and into the window, whichever are on
#define SHOW_ROW(row)                                                                                                  \
    if (ACTOR_PAGE_ON) {                                                                                               \
        SetStrToDebugRow(pageId, row, g_DebugText);                                                                    \
    }                                                                                                                  \
    if (g_DebugActorFlags & DEBUG_WINDOW) {                                                                            \
        DebugPrintToFieldWindow(g_DebugText);                                                                          \
    }
#define SHOW_ROW_COLOR(row, color)                                                                                     \
    if (ACTOR_PAGE_ON) {                                                                                               \
        SetStrToDebugRow(pageId, row, g_DebugText);                                                                    \
        SetDebugStrRowColor(pageId, row, color);                                                                       \
    }                                                                                                                  \
    if (g_DebugActorFlags & DEBUG_WINDOW) {                                                                            \
        DebugPrintToFieldWindow(g_DebugText);                                                                          \
    }

// Actor, opcode and operand debug pages

#ifndef NO_EVENT_DEBUGGER
void DebugUpdateActor(s16 pageId, s16 entityId) {
    if (pageId == DEBUG_PAGE_ACTOR) {
        if (!(g_DebugActorFlags & DEBUG_TRACED_ONLY) || g_DebugActorTraced[entityId]) {
            g_DebugLastActor = entityId;
            if (g_DebugActorTraced[entityId]) {
                FieldDebugPageSetColor(DEBUG_PAGE_ACTOR, 127, 1, 127);
            } else {
                FieldDebugPageSetColor(DEBUG_PAGE_ACTOR, 7, 15, 31);
            }
            FieldDebugStringCopy(g_DebugText, g_FieldDebugActorLabel);
        } else {
            return;
        }
    } else {
        FieldDebugStringCopy(g_DebugText, "ctrl:");
    }

    FieldDebugStringConcat(g_DebugText, GET_ENTITY_NAME(entityId));
    SHOW_ROW(0);
    FieldDebugStringCopy(g_DebugText, "RqLv=");
    FieldDebugStringHex1(g_FieldScriptPriority[entityId], g_DebugMessageBuffer);
    FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
    FieldDebugStringConcat(g_DebugText, " Tg=");

    switch (g_FieldSavedScriptIds[entityId][g_FieldScriptPriority[entityId]]) {
    case SCRIPT_MAIN:
        FieldDebugStringConcat(g_DebugText, "dft");
        break;
    case SCRIPT_TALK:
        FieldDebugStringConcat(g_DebugText, "tlk");
        break;
    case SCRIPT_PUSH:
        FieldDebugStringConcat(g_DebugText, "psh");
        break;
    default:
        FieldDebugStringHex2(g_FieldSavedScriptIds[entityId][g_FieldScriptPriority[entityId]], g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        break;
    }

    SHOW_ROW(1);

    if (g_EntityToModel[entityId] == NO_MODEL) {
        if (g_EntityToLine[entityId] == g_EntityToModel[entityId]) {
            FieldDebugStringCopy(g_DebugText, "Abst");
            if (ACTOR_PAGE_ON) {
                SetDebugStrRowColor(pageId, 2, 6);
            }
        } else {
            FieldDebugStringCopy(g_DebugText, "line=");
            FieldDebugStringHex2(g_EntityToLine[entityId], g_DebugMessageBuffer);
            FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
            if (g_FieldLines[g_EntityToLine[entityId]].isActive) {
                FieldDebugStringConcat(g_DebugText, " on");
            } else {
                FieldDebugStringConcat(g_DebugText, " off");
            }
            if (ACTOR_PAGE_ON) {
                SetDebugStrRowColor(pageId, 2, 3);
            }
        }
    } else {
        FieldDebugStringCopy(g_DebugText, "man=");
        FieldDebugStringHex2(g_EntityToModel[entityId], g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, " dir=");
        FieldDebugStringHex2(ENTITY_MODEL(entityId).dir, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        if (ACTOR_PAGE_ON) {
            SetDebugStrRowColor(pageId, 2, 2);
        }
    }
    SHOW_ROW(2);

    if (g_EntityToModel[entityId] != NO_MODEL) {
        FieldDebugStringCopy(g_DebugText, "X=");
        FieldDebugStringHex4(FROM_FIXED(ENTITY_MODEL(entityId).posX), g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, " Y=");
        FieldDebugStringHex4(FROM_FIXED(ENTITY_MODEL(entityId).posY), g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        SHOW_ROW_COLOR(3, 1);
        FieldDebugStringCopy(g_DebugText, "Z=");
        FieldDebugStringHex4(FROM_FIXED(ENTITY_MODEL(entityId).posZ), g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, " I=");
        FieldDebugStringHex4(ENTITY_MODEL(entityId).posI, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        SHOW_ROW(4);
        FieldDebugStringHex1(g_FieldModelAnimStatus[g_EntityToModel[entityId]], g_DebugText);
        FieldDebugStringConcat(g_DebugText, "am");
        FieldDebugStringHex2(ENTITY_MODEL(entityId).activeAnimId, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, ".");
        FieldDebugStringHex4(ENTITY_MODEL(entityId).animCurrentFrame, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, ".");
        FieldDebugStringHex2(ENTITY_MODEL(entityId).animLastFrame, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        SHOW_ROW_COLOR(5, 7);
        if (ENTITY_MODEL(entityId).visible) {
            FieldDebugStringCopy(g_DebugText, "V");
        } else {
            FieldDebugStringCopy(g_DebugText, ".");
        }
        if (ENTITY_MODEL(entityId).talkOff) {
            FieldDebugStringConcat(g_DebugText, ".");
        } else {
            FieldDebugStringConcat(g_DebugText, "T");
        }
        if (ENTITY_MODEL(entityId).solidOff) {
            FieldDebugStringConcat(g_DebugText, ".");
        } else {
            FieldDebugStringConcat(g_DebugText, "S");
        }
        FieldDebugStringConcat(g_DebugText, ":TR");
        FieldDebugStringHex2(ENTITY_MODEL(entityId).talkRange, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, ".SR");
        FieldDebugStringHex2(ENTITY_MODEL(entityId).solidRange, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        SHOW_ROW(6);
        FieldDebugStringCopy(g_DebugText, "MS");
        FieldDebugStringHex4(ENTITY_MODEL(entityId).moveSpeed, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, " AS");
        FieldDebugStringHex4(ENTITY_MODEL(entityId).animSpeed, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        SHOW_ROW_COLOR(7, 7);
    } else if (g_EntityToLine[entityId] != g_EntityToModel[entityId]) {
        FieldDebugStringCopy(g_DebugText, "AX");
        FieldDebugStringHex4(g_FieldLines[g_EntityToLine[entityId]].pos.x1, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, " AY");
        FieldDebugStringHex4(g_FieldLines[g_EntityToLine[entityId]].pos.y1, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        SHOW_ROW(3);
        FieldDebugStringCopy(g_DebugText, "AZ");
        FieldDebugStringHex4(g_FieldLines[g_EntityToLine[entityId]].pos.z1, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        SHOW_ROW(4);
        FieldDebugStringCopy(g_DebugText, "BX");
        FieldDebugStringHex4(g_FieldLines[g_EntityToLine[entityId]].pos.x2, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, " BY");
        FieldDebugStringHex4(g_FieldLines[g_EntityToLine[entityId]].pos.y2, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        SHOW_ROW(5);
        FieldDebugStringCopy(g_DebugText, "BZ");
        FieldDebugStringHex4(g_FieldLines[g_EntityToLine[entityId]].pos.z2, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        SHOW_ROW(6);
        SetStrToDebugRow(pageId, 7, "");
    } else if (ACTOR_PAGE_ON) {
        SetStrToDebugRow(pageId, 3, "");
        SetStrToDebugRow(pageId, 4, "");
        SetStrToDebugRow(pageId, 5, "");
        SetStrToDebugRow(pageId, 6, "");
        SetStrToDebugRow(pageId, 7, "");
    }
    if (pageId != DEBUG_PAGE_ACTOR) {
        FieldDebugStringCopy(g_DebugText, "SX");
        FieldDebugStringHex4(g_CameraScrollX, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, " SY");
        FieldDebugStringHex4(g_CameraScrollY, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        SHOW_ROW_COLOR(8, 3);
        FieldDebugStringCopy(g_DebugText, "B-R    X=");
        FieldDebugStringHex4(g_WalkmeshTriangles[g_FieldEntity[g_FieldState.pcModelId].posI * 3].vx,
                             g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        SHOW_ROW_COLOR(9, 2);
        FieldDebugStringCopy(g_DebugText, "Y=");
        FieldDebugStringHex4(g_WalkmeshTriangles[g_FieldEntity[g_FieldState.pcModelId].posI * 3].vy,
                             g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, " Z=");
        FieldDebugStringHex4(g_WalkmeshTriangles[g_FieldEntity[g_FieldState.pcModelId].posI * 3].vz,
                             g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        SHOW_ROW(10);
        FieldDebugStringCopy(g_DebugText, "R-G    X=");
        FieldDebugStringHex4(g_WalkmeshTriangles[g_FieldEntity[g_FieldState.pcModelId].posI * 3 + 1].vx,
                             g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        SHOW_ROW_COLOR(11, 4);
        FieldDebugStringCopy(g_DebugText, "Y=");
        FieldDebugStringHex4(g_WalkmeshTriangles[g_FieldEntity[g_FieldState.pcModelId].posI * 3 + 1].vy,
                             g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, " Z=");
        FieldDebugStringHex4(g_WalkmeshTriangles[g_FieldEntity[g_FieldState.pcModelId].posI * 3 + 1].vz,
                             g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        SHOW_ROW(12);
        FieldDebugStringCopy(g_DebugText, "G-B    X=");
        FieldDebugStringHex4(g_WalkmeshTriangles[g_FieldEntity[g_FieldState.pcModelId].posI * 3 + 2].vx,
                             g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        SHOW_ROW_COLOR(13, 3);
        FieldDebugStringCopy(g_DebugText, "Y=");
        FieldDebugStringHex4(g_WalkmeshTriangles[g_FieldEntity[g_FieldState.pcModelId].posI * 3 + 2].vy,
                             g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, " Z=");
        FieldDebugStringHex4(g_WalkmeshTriangles[g_FieldEntity[g_FieldState.pcModelId].posI * 3 + 2].vz,
                             g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        SHOW_ROW(14);
        FieldDebugStringCopy(g_DebugText, "Offset X=");
        FieldDebugStringHex4(ENTITY_MODEL(entityId).offsetX, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        SHOW_ROW_COLOR(15, 2);
        FieldDebugStringCopy(g_DebugText, "Y=");
        FieldDebugStringHex4(ENTITY_MODEL(entityId).offsetY, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, " Z=");
        FieldDebugStringHex4(ENTITY_MODEL(entityId).offsetZ, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        SHOW_ROW(16);
        FieldDebugStringCopy(g_DebugText, "SF");
        FieldDebugStringHex4(Savemap.memory_bank_1[0] | (Savemap.memory_bank_1[1] << 8), g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        if (g_FieldStatePtr->characterLock) {
            if (g_CharacterLock) {
                FieldDebugStringConcat(g_DebugText, ".");
            } else {
                FieldDebugStringConcat(g_DebugText, "/");
            }
        } else if (g_CharacterLock) {
            FieldDebugStringConcat(g_DebugText, "+");
        } else {
            FieldDebugStringConcat(g_DebugText, "*");
        }
        FieldDebugStringConcat(g_DebugText, "B");
        FieldDebugStringHex1(Savemap.partyID[0], g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        FieldDebugStringHex1(Savemap.partyID[1], g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        FieldDebugStringHex1(Savemap.partyID[2], g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        if (g_FieldStatePtr->battlesDisabled) {
            FieldDebugStringConcat(g_DebugText, ">");
        } else {
            FieldDebugStringConcat(g_DebugText, "*");
        }
        SHOW_ROW_COLOR(17, 6);
        FieldDebugStringCopy(g_DebugText, "DP ");
        FieldDebugStringHex4((uintptr_t)g_FieldModelDataEnd >> 16, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, " ");
        FieldDebugStringHex4((uintptr_t)g_FieldModelDataEnd & 0xFFFF, g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        if (g_FieldMusicLock) {
            FieldDebugStringConcat(g_DebugText, "M");
        }
        if (ACTOR_PAGE_ON) {
            SetStrToDebugRow(pageId, 18, g_DebugText);
            if (g_FieldModelDataEnd >= (u8*)FIELD_LOAD_BUFFER) {
                if (Savemap.memory_bank_1[PLAY_FRAMES] & 0x10) {
                    SetDebugStrRowColor(pageId, 18, 5);
                } else {
                    SetDebugStrRowColor(pageId, 18, 3);
                }
            }
            // This always replaces the colour set above: how much is left below FIELD_LOAD_BUFFER
            if (g_FieldModelDataEnd >= (u8*)PSX_RAM(0x801AE000)) {
                SetDebugStrRowColor(pageId, 18, 5);
            } else if (g_FieldModelDataEnd >= (u8*)PSX_RAM(0x801AB000)) {
                SetDebugStrRowColor(pageId, 18, 4);
            } else if (g_FieldModelDataEnd >= (u8*)PSX_RAM(0x801A8000)) {
                SetDebugStrRowColor(pageId, 18, 1);
            } else if (g_FieldModelDataEnd >= (u8*)PSX_RAM(0x801A4000)) {
                SetDebugStrRowColor(pageId, 18, 3);
            } else if (g_FieldModelDataEnd >= (u8*)PSX_RAM(0x801A0000)) {
                SetDebugStrRowColor(pageId, 18, 2);
            } else if (g_FieldModelDataEnd >= (u8*)PSX_RAM(0x80198000)) {
                SetDebugStrRowColor(pageId, 18, 0);
            } else {
                SetDebugStrRowColor(pageId, 18, 7);
            }
        }
        if (g_DebugActorFlags & DEBUG_WINDOW) {
            DebugPrintToFieldWindow(g_DebugText);
        }
        FieldDebugStringHex1(FIELD_PARTY(0), g_DebugMessageBuffer);
        FieldDebugStringCopy(g_DebugText, g_DebugMessageBuffer);
        FieldDebugStringHex1(FIELD_PARTY(1), g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        FieldDebugStringHex1(FIELD_PARTY(2), g_DebugMessageBuffer);
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        if (Savemap.phs_visibility_mask & (1 << CHAR_CLOUD)) {
            FieldDebugStringConcat(g_DebugText, "C");
        } else {
            FieldDebugStringConcat(g_DebugText, ".");
        }
        if (Savemap.phs_visibility_mask & (1 << CHAR_BARRET)) {
            FieldDebugStringConcat(g_DebugText, "B");
        } else {
            FieldDebugStringConcat(g_DebugText, ".");
        }
        if (Savemap.phs_visibility_mask & (1 << CHAR_TIFA)) {
            FieldDebugStringConcat(g_DebugText, "T");
        } else {
            FieldDebugStringConcat(g_DebugText, ".");
        }
        if (Savemap.phs_visibility_mask & (1 << CHAR_AERITH)) {
            FieldDebugStringConcat(g_DebugText, "E");
        } else {
            FieldDebugStringConcat(g_DebugText, ".");
        }
        if (Savemap.phs_visibility_mask & (1 << CHAR_RED)) {
            FieldDebugStringConcat(g_DebugText, "R");
        } else {
            FieldDebugStringConcat(g_DebugText, ".");
        }
        if (Savemap.phs_visibility_mask & (1 << CHAR_YUFFIE)) {
            FieldDebugStringConcat(g_DebugText, "Y");
        } else {
            FieldDebugStringConcat(g_DebugText, ".");
        }
        if (Savemap.phs_visibility_mask & (1 << CHAR_CAITSITH)) {
            FieldDebugStringConcat(g_DebugText, "K");
        } else {
            FieldDebugStringConcat(g_DebugText, ".");
        }
        if (Savemap.phs_visibility_mask & (1 << CHAR_VINCENT)) {
            FieldDebugStringConcat(g_DebugText, "V");
        } else {
            FieldDebugStringConcat(g_DebugText, ".");
        }
        if (Savemap.phs_visibility_mask & (1 << CHAR_CID)) {
            FieldDebugStringConcat(g_DebugText, "D");
        } else {
            FieldDebugStringConcat(g_DebugText, ".");
        }
        if (Savemap.phs_visibility_mask & (1 << CHAR_YOUNGCLOUD)) {
            FieldDebugStringConcat(g_DebugText, "U");
        } else {
            FieldDebugStringConcat(g_DebugText, ".");
        }
        if (Savemap.phs_visibility_mask & (1 << CHAR_SEPHIROTH)) {
            FieldDebugStringConcat(g_DebugText, "F");
        } else {
            FieldDebugStringConcat(g_DebugText, ".");
        }
        SHOW_ROW_COLOR(19, 0);
    }
}

// Shows the name of the opcode and the first numParams bytes behind its number.
static void DebugPrintOpcode(const char* name, s32 numParams) {
    s32 param;
    s32 end;
    s32 left;

    left = numParams;
    if (!(g_DebugActorFlags & DEBUG_TRACED_ONLY) || g_DebugActorTraced[g_CurrentEntity] != 0) {
        FieldDebugStringCopy(g_DebugText, g_FieldDebugWordLabel);
        FieldDebugStringConcat(g_DebugText, name);
        if (g_DebugLevel & DEBUG_PAGE) {
            SetStrToDebugRow(DEBUG_PAGE_WORD, 0, g_DebugText);
        }
        if (g_DebugLevel & DEBUG_WINDOW) {
            DebugPrintToFieldWindow(g_DebugText);
        }
        for (end = left + 1; left != 0; left--) {
            FieldDebugStringCopy(g_DebugText, "arg");
            param = end - left;
            FieldDebugStringHex1(param, g_DebugMessageBuffer);
            FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
            FieldDebugStringConcat(g_DebugText, "=");
            FieldDebugStringHex2(GET_PARAM_U8(param), g_DebugMessageBuffer);
            FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
            if (g_DebugLevel & DEBUG_PAGE) {
                SetStrToDebugRow(DEBUG_PAGE_WORD, param, g_DebugText);
            }
            if (g_DebugLevel & DEBUG_WINDOW) {
                DebugPrintToFieldWindow(g_DebugText);
            }
        }
    }
}

void FieldDebugPrintValue(const char* str, s32 value, s32 digits) {
    if (!(g_DebugActorFlags & DEBUG_TRACED_ONLY) || g_DebugActorTraced[g_CurrentEntity]) {
        FieldDebugStringCopy(g_DebugText, str);
        switch (digits) {
        case 1:
            FieldDebugStringHex1(value, g_DebugMessageBuffer);
            break;
        case 2:
            FieldDebugStringHex2(value, g_DebugMessageBuffer);
            break;
        case 4:
            FieldDebugStringHex4(value, g_DebugMessageBuffer);
            break;
        default:
            FieldDebugStringCopy(g_DebugMessageBuffer, "");
            break;
        }
        FieldDebugStringConcat(g_DebugText, g_DebugMessageBuffer);
        if (g_DebugLevel & DEBUG_PAGE) {
            AddStrNextDebugRow(DEBUG_PAGE_VALUES, g_DebugText);
        }
        if (g_DebugLevel & DEBUG_WINDOW) {
            DebugPrintToFieldWindow(g_DebugText);
        }
    }
}
#endif
