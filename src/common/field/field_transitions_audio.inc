// Field transitions and battles

// 0x60 MJUMP encodes four little-endian words (map, X, Y, triangle) and a direction byte.
// Leave the PC on the instruction until the field loop acknowledges the change.
s32 OpcodeFuncMjump(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("mjump", 8);
    }

    switch (g_FieldStatePtr->eventCmd) {
    case EVTCMD_NONE:
        g_FieldStatePtr->eventCmd = EVTCMD_FIELD_MAP_CHANGE;
        g_FieldStatePtr->eventCmdState = EVTCMDST_IDLE;
        GET_PARAM_16(g_FieldStatePtr->eventCmdParam, 1);
        GET_PARAM_16(g_FieldStatePtr->pcPosX, 3);
        GET_PARAM_16(g_FieldStatePtr->pcPosY, 5);
        GET_PARAM_16(g_FieldStatePtr->pcPosI, 7);
        g_FieldStatePtr->pcDirection = GET_PARAM_U8(9);
        return 1;
    case EVTCMD_FIELD_MAP_CHANGE:
        if (g_FieldStatePtr->eventCmdState == EVTCMDST_DONE) {
            PC_INC(10);
            g_FieldStatePtr->eventCmd = EVTCMD_NONE;
            return 0;
        }
    }
    if (g_DebugLevel & DEBUG_ANY) {
        FieldDebugPrintValue("evt cmd=", g_FieldStatePtr->eventCmd, 2);
    }
    return 1;
}

s32 OpcodeFuncPmjmp(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("pmjmp", 8);
    }
    GET_PARAM_16(g_FieldPreloadMapId, 1);
    PC_INC(3);
    return 0;
}

s32 OpcodeFuncPmjmp2(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("pmjmp", 8);
    }
    if (g_FieldPreloadState == PRELOAD_DONE) {
        PC_INC(1);
        return 0;
    }
    return 1;
}

s32 OpcodeFuncMgame(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("mgame", 8);
    }

    switch (g_FieldStatePtr->eventCmd) {
    case EVTCMD_NONE:
        g_FieldStatePtr->eventCmd = EVTCMD_LOAD_MINIGAME;
        g_FieldStatePtr->eventCmdState = EVTCMDST_IDLE;
        // Set field map and PC position the minigame will exit to once it's done
        GET_PARAM_16(g_FieldStatePtr->eventCmdParam, 1);
        GET_PARAM_16(g_FieldStatePtr->pcPosX, 3);
        GET_PARAM_16(g_FieldStatePtr->pcPosY, 5);
        GET_PARAM_16(g_FieldStatePtr->pcPosI, 7);
        g_FieldStatePtr->pcDirection = GET_PARAM_U8(9);
        FIELD_MINIGAME(*g_FieldStatePtr) = GET_PARAM_U8(10);
        return 1;
    case EVTCMD_LOAD_MINIGAME:
        if (g_FieldStatePtr->eventCmdState == EVTCMDST_DONE) {
            PC_INC(11);
            g_FieldStatePtr->eventCmd = EVTCMD_NONE;
            return 0;
        }
        break;
    }
    return 1;
}

s32 OpcodeFuncBatle(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("batle", 3);
    }

    switch (g_FieldStatePtr->eventCmd) {
    case EVTCMD_NONE:
        DialogResetTextAll();
        g_FieldStatePtr->eventCmd = EVTCMD_ENTERING_BATTLE;
        g_FieldStatePtr->eventCmdParam = FieldEventReadMemoryS16(2, 2);
        g_FieldStatePtr->eventCmdState = EVTCMDST_IDLE;
        g_FieldEventReinit = 1;
        return 1;
    case EVTCMD_ENTERING_BATTLE:
        if (g_FieldStatePtr->eventCmdState == EVTCMDST_DONE) {
            PC_INC(4);
            g_FieldStatePtr->eventCmd = EVTCMD_NONE;
            g_FieldStatePtr->eventCmdState = EVTCMDST_IDLE;
            return 0;
        }
        break;
    }
    return 1;
}

// Music and sound commands

void FieldEventClearAkaoStruct(void) {
    s32 i;
    AkaoCmd* cmd;

    cmd = &g_AkaoCmd;
    cmd->opcode = 0;
    for (i = 0; i < 6; i++) {
        cmd->params[i] = 0;
    }
}

// AKAO selects the sound command in byte 4. The fifth argument uses nibble 6, skipping nibble 5.
// AKAO2 widens the first argument to 16 bits, moving all later arguments by one byte.
s32 OpcodeFuncAkao(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("akao", 3);
    }
    FieldEventClearAkaoStruct();
    g_AkaoCmd.opcode = GET_PARAM_U8(4);
    g_AkaoCmd.params[0] = FieldEventReadMemoryU8(1, 5);
    g_AkaoCmd.params[1] = FieldEventReadMemoryS16(2, 6);
    g_AkaoCmd.params[2] = FieldEventReadMemoryS16(3, 8);
    g_AkaoCmd.params[3] = FieldEventReadMemoryS16(4, 10);
    g_AkaoCmd.params[4] = FieldEventReadMemoryS16(6, 12);
    AkaoExec();
    PC_INC(14);
    return 0;
}

s32 OpcodeFuncAkao2(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("akao2", 3);
    }
    FieldEventClearAkaoStruct();
    g_AkaoCmd.opcode = GET_PARAM_U8(4);
    g_AkaoCmd.params[0] = FieldEventReadMemoryS16(1, 5);
    g_AkaoCmd.params[1] = FieldEventReadMemoryS16(2, 7);
    g_AkaoCmd.params[2] = FieldEventReadMemoryS16(3, 9);
    g_AkaoCmd.params[3] = FieldEventReadMemoryS16(4, 11);
    g_AkaoCmd.params[4] = FieldEventReadMemoryS16(6, 13);
    AkaoExec();
    PC_INC(15);
    return 0;
}

s32 OpcodeFuncSe(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("se", 3);
    }
    FieldEventClearAkaoStruct();
    g_AkaoCmd.opcode = AKAO_PLAY_SOUND;
    g_AkaoCmd.params[0] = FieldEventReadMemoryU8(2, 4);
    g_AkaoCmd.params[1] = FieldEventReadMemoryS16(1, 2);
    AkaoExec();
    PC_INC(5);
    return 0;
}

static s32 SetAndApplyAkao(void);

s32 OpcodeFuncMusic(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("music", 1);
    }
    FieldEventClearAkaoStruct();
    g_AkaoCmd.opcode = AKAO_PLAY_MUSIC;
    return SetAndApplyAkao();
}

s32 OpcodeFuncMusvt(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("musvt", 1);
    }
    FieldEventClearAkaoStruct();
    g_AkaoCmd.opcode = AKAO_PLAY_MUSIC_SAVE_CURR;
    return SetAndApplyAkao();
}

s32 OpcodeFuncMusvm(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("musvm", 1);
    }
    FieldEventClearAkaoStruct();
    g_AkaoCmd.opcode = AKAO_PLAY_MUSIC_SWAP_SAVED;
    return SetAndApplyAkao();
}

s32 OpcodeFuncCmusc(void) {
    u32 result;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("cmusc", 5);
    }
    FieldEventClearAkaoStruct();
    g_AkaoCmd.opcode = GET_PARAM_U8(3);
    g_AkaoCmd.params[1] = FieldEventReadMemoryS16(3, 4);
    g_AkaoCmd.params[2] = FieldEventReadMemoryS16(4, 6);
    result = SetAndApplyAkao();
    PC_INC(6);
    return result;
}

static u32 GetExtraBlockOffset(s16 extraId); // music or tutorial

static s32 SetAndApplyAkao(void) {
    // Index of the song among the extra blocks of the script file, which are the songs and tutorials of the map.
    u8 akaoId;

    if (g_FieldMusicLock == 0) {
        akaoId = GET_PARAM_U8(1);
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("music=", akaoId, 2);
        }
        g_AkaoCmd.params[0] = (uintptr_t)(FIELD_SCRIPT_BYTES + GetExtraBlockOffset(akaoId));
        g_FieldStatePtr->nextFieldMusic = (u8*)g_AkaoCmd.params[0];
        AkaoExec();
    }
    PC_INC(2);
    return 0;
}

static u32 GetExtraBlockOffset(s16 extraId) {
    u8* entry;
    u32 offset;

    entry = extraId * 4 + g_FieldScripts->numEntities * ENTITY_NAME_SIZE + FIELD_SCRIPT_BYTES;
    offset = entry[sizeof(FieldScriptHeader)];
    offset |= entry[sizeof(FieldScriptHeader) + 1] << 8;
    offset |= entry[sizeof(FieldScriptHeader) + 2] << 16;
    offset |= entry[sizeof(FieldScriptHeader) + 3] << 24;
    return offset;
}

s32 OpcodeFuncBmusc(void) {
    u8 akaoId;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("bmusc", 1);
    }
    if (g_FieldMusicLock == 0) {
        akaoId = GET_PARAM_U8(1);
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("bmusic=", akaoId, 2);
        }
        g_FieldStatePtr->nextBattleMusic = FIELD_SCRIPT_BYTES + GetExtraBlockOffset(akaoId);
    } else {
        g_FieldStatePtr->nextBattleMusic = NULL;
    }
    PC_INC(2);
    return 0;
}

s32 OpcodeFuncFmusc(void) {
    u8 akaoId;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("fmusc", 1);
    }
    if (g_FieldMusicLock == 0) {
        akaoId = GET_PARAM_U8(1);
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("bmusic=", akaoId, 2); // bug: the text is that of BMUSC
        }
        g_FieldStatePtr->nextFieldMusic = FIELD_SCRIPT_BYTES + GetExtraBlockOffset(akaoId);
    } else {
        g_FieldStatePtr->nextFieldMusic = NULL;
    }
    PC_INC(2);
    return 0;
}

s32 OpcodeFuncTutor(void) {
    u8 tutorialId;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("tutor", 1);
    }

    if (g_FieldStatePtr->eventCmd == EVTCMD_NONE) {
        g_FieldStatePtr->eventCmd = EVTCMD_PARTY_MENU;
        g_FieldStatePtr->eventCmdParam = 1; // Tells party menu module to start tutorial.
        g_FieldStatePtr->eventCmdState = EVTCMDST_IDLE;
        g_FieldEventReinit = 1;
        tutorialId = GET_PARAM_U8(1);
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("data=", tutorialId, 2);
        }
        g_MenuTutorial = (GetExtraBlockOffset(tutorialId) + FIELD_SCRIPT_BYTES);
        return 1;
    }

    if (g_FieldStatePtr->eventCmd == EVTCMD_PARTY_MENU) {
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("evt result=", g_FieldStatePtr->eventCmdState, 2);
        }
        if (g_FieldStatePtr->eventCmdState == EVTCMDST_DONE) {
            g_FieldStatePtr->eventCmd = EVTCMD_NONE;
            g_FieldStatePtr->eventCmdState = EVTCMDST_IDLE;
            PC_INC(2);
            return 0;
        }
    }
    return 1;
}

// 0xF5  MULCK blocks MUSIC, MUSVT, MUSVM and CMUSC. BMUSC and FMUSC clear the next song while locked.
s32 OpcodeFuncMulck(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("mulck", 1);
    }
    g_FieldMusicLock = GET_PARAM_U8(1);
    PC_INC(2);
    return 0;
}

s32 OpcodeFuncBgmovie(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("bgmovie", 1);
    }
    g_FieldStatePtr->backgroundMovieEnabled = GET_PARAM_U8(1);
    PC_INC(2);
    return 0;
}

s32 OpcodeFuncScrlo(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("scrlo", 1);
    }
    g_FieldStatePtr->scrloSet = GET_PARAM_U8(1);
    PC_INC(2);
    return 0;
}

// 0x0E  DSKCG requests the disc-change screen if needed and waits for EVTCMDST_DONE.
s32 OpcodeFuncDskcg(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("dskcg", 1);
    }
    switch (g_FieldStatePtr->eventCmd) {
    case EVTCMD_NONE:
        g_FieldStatePtr->eventCmd = EVTCMD_CD_CHANGE;
        Savemap.memory_bank_4[BANK4_DISC_NUMBER] = GET_PARAM_U8(1);
        return 1;
    case EVTCMD_CD_CHANGE:
        if (g_FieldStatePtr->eventCmdState == EVTCMDST_DONE) {
            g_FieldStatePtr->eventCmd = EVTCMD_NONE;
            PC_INC(2);
            return 0;
        }
        return 1;
    default:
        return 1;
    }
}

// Player control and field state

// 0x33  UC locks player control with 1 and releases it with 0. Release restores the default animation.
s32 OpcodeFuncUc(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("uc", 1);
    }
    g_CharacterLock = g_FieldStatePtr->characterLock = GET_PARAM_U8(1);
    if (g_CharacterLock == 0) {
        g_FieldModelAnimStatus[g_FieldStatePtr->pcModelId] = ANIMSTATUS_DEFAULT_LOOP;
    }
    PC_INC(2);
    return 0;
}

s32 OpcodeFuncBtlon(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("btlon", 1);
    }
    g_FieldStatePtr->battlesDisabled = GET_PARAM_U8(1);
    PC_INC(2);
    return 0;
}

s32 OpcodeFuncMpdsp(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("mpdsp", 1);
    }
    g_FieldStatePtr->mapDisplayDisabled = GET_PARAM_U8(1);
    PC_INC(2);
    return 0;
}

s32 OpcodeFuncMvcam(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("mvcam", 1);
    }
    g_FieldStatePtr->movieCamDisabled = GET_PARAM_U8(1);
    PC_INC(2);
    return 0;
}

s32 OpcodeFuncGmovr(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("gmovr", 0);
    }
    g_FieldStatePtr->eventCmd = EVTCMD_GAME_OVER;
    g_FieldStatePtr->eventCmdState = EVTCMDST_IDLE;
    return 1;
}

// 0xBF  CC gives control to the requested entity if it has a model.
s32 OpcodeFuncCc(void) {
    u8 entityId;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("cc", 1);
    }
    entityId = GET_PARAM_U8(1);
    if (g_EntityToModel[entityId] != NO_MODEL) {
        g_FieldStatePtr->pcModelId = g_EntityToModel[entityId];
    }
    PC_INC(2);
    return 0;
}
