// Background groups

s32 OpcodeFuncBgon(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("bgon", 3);
    }
    g_FieldStatePtr->backgroundGroupStates[FieldEventReadMemoryU8(1, 2)] |= 1 << FieldEventReadMemoryU8(2, 3);
    PC_INC(4);
    return 0;
}

s32 OpcodeFuncBgoff(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("bgoff", 3);
    }
    g_FieldStatePtr->backgroundGroupStates[FieldEventReadMemoryU8(1, 2)] &= ~(1 << FieldEventReadMemoryU8(2, 3));
    PC_INC(4);
    return 0;
}

s32 OpcodeFuncBgclr(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("bgclr", 3);
    }
    g_FieldStatePtr->backgroundGroupStates[FieldEventReadMemoryU8(2, 2)] = 0;
    PC_INC(3);
    return 0;
}

// BGROL and BGROL2 shift, they do not rotate: past either end nothing of the group is shown.
s32 OpcodeFuncBgrol(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("bgrol", 3);
    }
    g_FieldStatePtr->backgroundGroupStates[FieldEventReadMemoryU8(2, 2)] <<= 1;
    PC_INC(3);
    return 0;
}

s32 OpcodeFuncBgrol2(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("bgrol", 3);
    }
    g_FieldStatePtr->backgroundGroupStates[FieldEventReadMemoryU8(2, 2)] >>= 1;
    PC_INC(3);
    return 0;
}

// Movie playback

s32 OpcodeFuncPmvie(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("pmvie", 1);
    }
    if (g_MovieLock) {
        PC_INC(2);
        return 0;
    }
    switch (g_FieldStatePtr->eventCmd) {
    case EVTCMD_LOAD_MOVIE:
        switch (g_FieldStatePtr->eventCmdState) {
        case EVTCMDST_ACTIVE:
            break;
        case EVTCMDST_DONE:
            g_FieldStatePtr->eventCmd = EVTCMD_NONE;
            g_FieldStatePtr->eventCmdState = EVTCMDST_IDLE;
            PC_INC(2);
            return 0;
        }
        break;
    case EVTCMD_NONE:
        g_FieldStatePtr->eventCmd = EVTCMD_LOAD_MOVIE;
        g_FieldStatePtr->eventCmdParam = GET_PARAM_U8(1);
        g_FieldStatePtr->eventCmdState = EVTCMDST_IDLE;
        break;
    }
    return 1;
}

s32 OpcodeFuncMovie(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("movie", 0);
    }
    g_PosCursorDisabled = 1;
    if (g_MovieLock) {
        g_LockedMovieFrame = 0;
        PC_INC(1);
        return 0;
    }
    switch (g_FieldStatePtr->eventCmd) {
    case EVTCMD_PLAY_MOVIE:
        switch (g_FieldStatePtr->eventCmdState) {
        case EVTCMDST_ACTIVE:
            return 1;
        case EVTCMDST_DONE:
            g_FieldStatePtr->eventCmd = EVTCMD_NONE;
            g_FieldStatePtr->eventCmdState = EVTCMDST_IDLE;
            PC_INC(1);
            return 0;
        }
        break;
    case EVTCMD_ABORT_MOVIE:
        PC_INC(1);
        return 0;
    case EVTCMD_NONE:
        g_FieldStatePtr->eventCmd = EVTCMD_PLAY_MOVIE;
        g_FieldStatePtr->eventCmdState = EVTCMDST_IDLE;
        break;
    }
    return 1;
}

s32 OpcodeFuncMvief(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("mvief", 2);
    }
    if (g_MovieLock) {
        FieldEventWriteMemoryS16(2, 2, g_LockedMovieFrame);
        g_LockedMovieFrame++;
        PC_INC(3);
        return 0;
    }
    FieldEventWriteMemoryS16(2, 2, g_FieldStatePtr->currentMovieFrame);
    PC_INC(3);
    return 0;
}

s32 OpcodeFuncMpjpo(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("mpjpo", 0);
    }
    g_FieldStatePtr->mapJumpDisabled = GET_PARAM_U8(1);
    PC_INC(2);
    return 0;
}

// Camera scrolling

s32 OpcodeFuncScr2d(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("scr2d", 5);
    }
    g_FieldStatePtr->cameraScrollMode = SCRL_TO_COORDS_INSTANT;
    g_FieldStatePtr->cameraScrollTargetX = FieldEventReadMemoryS16(1, 2);
    g_FieldStatePtr->cameraScrollTargetY = FieldEventReadMemoryS16(2, 4);
    g_FieldStatePtr->cameraScrollState = SCRLST_INIT;
    PC_INC(6);
    return 0;
}

s32 OpcodeFuncScrlc(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("scrlc", 0);
    }
    g_FieldStatePtr->cameraScrollMode = GET_PARAM_U8(4);
    g_FieldStatePtr->cameraScrollTargetId = g_FieldStatePtr->pcModelId;
    g_FieldStatePtr->cameraScrollNumSteps = FieldEventReadMemoryS16(2, 2);
    g_FieldStatePtr->cameraScrollState = SCRLST_INIT;
    PC_INC(5);
    return 0;
}

s32 OpcodeFuncScrla(void) {
    u8 entityId;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("scrla", 0);
    }
    entityId = GET_PARAM_U8(4);
    if (g_EntityToModel[entityId] != NO_MODEL) {
        g_FieldStatePtr->cameraScrollMode = GET_PARAM_U8(5);
        g_FieldStatePtr->cameraScrollTargetId = g_EntityToModel[entityId];
        g_FieldStatePtr->cameraScrollNumSteps = FieldEventReadMemoryS16(2, 2);
        g_FieldStatePtr->cameraScrollState = SCRLST_INIT;
    }
    PC_INC(6);
    return 0;
}

s32 OpcodeFuncScrlp(void) {
    s32 charId;
    s16 entityId;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("scrlp", 0);
    }
    charId = FIELD_PARTY(GET_PARAM_U8(4));
    GET_CHAR_ENTITY(entityId, charId);
    // Bug: NO_ENTITY is not tested, it reads behind the end of the table.
    if (g_EntityToModel[entityId] != NO_MODEL) {
        g_FieldStatePtr->cameraScrollMode = GET_PARAM_U8(5);
        g_FieldStatePtr->cameraScrollTargetId = g_EntityToModel[entityId];
        g_FieldStatePtr->cameraScrollNumSteps = FieldEventReadMemoryS16(2, 2);
        g_FieldStatePtr->cameraScrollState = SCRLST_INIT;
    }
    PC_INC(6);
    return 0;
}

s32 OpcodeFuncScrcc(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("scrcc", 0);
    }
    g_FieldStatePtr->cameraScrollMode = SCRL_OFF;
    g_FieldStatePtr->cameraScrollTargetId = g_FieldStatePtr->pcModelId;
    g_FieldStatePtr->cameraScrollState = SCRLST_INIT;
    PC_INC(1);
    return 0;
}

s32 OpcodeFuncScr2dc(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("scr2dc", 8);
    }
    g_FieldStatePtr->cameraScrollMode = SCRL_TO_COORDS_SMOOTH;
    g_FieldStatePtr->cameraScrollTargetX = FieldEventReadMemoryS16(1, 3);
    g_FieldStatePtr->cameraScrollTargetY = FieldEventReadMemoryS16(2, 5);
    g_FieldStatePtr->cameraScrollNumSteps = FieldEventReadMemoryS16(4, 7);
    g_FieldStatePtr->cameraScrollState = SCRLST_INIT;
    PC_INC(9);
    return 0;
}

s32 OpcodeFuncScr2dl(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("scr2dl", 8);
    }
    g_FieldStatePtr->cameraScrollMode = SCRL_TO_COORDS_LINEAR;
    g_FieldStatePtr->cameraScrollTargetX = FieldEventReadMemoryS16(1, 3);
    g_FieldStatePtr->cameraScrollTargetY = FieldEventReadMemoryS16(2, 5);
    g_FieldStatePtr->cameraScrollNumSteps = FieldEventReadMemoryS16(4, 7);
    g_FieldStatePtr->cameraScrollState = SCRLST_INIT;
    PC_INC(9);
    return 0;
}

s32 OpcodeFuncScrlw(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("scrlw", 0);
    }
    if (g_FieldStatePtr->cameraScrollState == SCRLST_DONE) {
        switch (g_FieldStatePtr->cameraScrollMode) {
        case SCRL_TO_ENTITY_INSTANT:
        case SCRL_TO_ENTITY_LINEAR:
        case SCRL_TO_ENTITY_SMOOTH:
            g_FieldStatePtr->cameraScrollMode = SCRL_TO_ENTITY_INSTANT;
            break;
        case SCRL_TO_COORDS_LINEAR:
        case SCRL_TO_COORDS_SMOOTH:
            g_FieldStatePtr->cameraScrollMode = SCRL_TO_COORDS_INSTANT;
            break;
        }
        g_FieldStatePtr->cameraScrollState = SCRLST_INIT;
        PC_INC(1);
        return 0;
    }
    return 1;
}

// Palette transfers and colour operations

static void FieldEventRectClear(RECT* rect);

// StoreImage reads a row of VRAM into RAM. LoadImage sends it back. Lengths encode count minus one.
s32 OpcodeFuncStpal(void) {
    RECT rect;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("stpal", 4);
    }
    FieldEventRectClear(&rect);
    rect.y = FieldEventReadMemoryU8(1, 2) + PALETTE_VRAM_Y;
    rect.x = 0;
    rect.w = GET_PARAM_U8(4) + 1;
    rect.h = 1;
    StoreImage(&rect, (u32*)&g_FieldPaletteBuffer[FieldEventReadMemoryU8(2, 3)][0]);
    PC_INC(5);
    return 0;
}

s32 OpcodeFuncStpls(void) {
    RECT rect;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("stpls", 4);
    }
    FieldEventRectClear(&rect);
    rect.y = GET_PARAM_U8(1) + PALETTE_VRAM_Y;
    rect.x = GET_PARAM_U8(3);
    rect.w = GET_PARAM_U8(4) + 1;
    rect.h = 1;
    StoreImage(&rect, (u32*)&g_FieldPaletteBuffer[GET_PARAM_U8(2)][rect.x]);
    PC_INC(5);
    return 0;
}

s32 OpcodeFuncLdpal(void) {
    RECT rect;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("ldpal", 4);
    }
    FieldEventRectClear(&rect);
    rect.y = FieldEventReadMemoryU8(2, 3) + PALETTE_VRAM_Y;
    rect.x = 0;
    rect.w = GET_PARAM_U8(4) + 1;
    rect.h = 1;
    LoadImage(&rect, (u32*)&g_FieldPaletteBuffer[FieldEventReadMemoryU8(1, 2)][0]);
    PC_INC(5);
    return 0;
}

s32 OpcodeFuncLdpls(void) {
    RECT rect;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("ldpls", 4);
    }
    FieldEventRectClear(&rect);
    rect.y = GET_PARAM_U8(2) + PALETTE_VRAM_Y;
    rect.x = GET_PARAM_U8(3);
    rect.w = GET_PARAM_U8(4) + 1;
    rect.h = 1;
    LoadImage(&rect, (u32*)&g_FieldPaletteBuffer[GET_PARAM_U8(1)][rect.x]);
    PC_INC(5);
    return 0;
}

static void FieldEventRectClear(RECT* rect) { rect->h = rect->w = rect->y = rect->x = 0; }

s32 OpcodeFuncCppal(void) {
    s16 i, len;
    u8 src, dst;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("cppal", 4);
    }
    len = GET_PARAM_U8(4) + 1;
    src = FieldEventReadMemoryU8(1, 2);
    dst = FieldEventReadMemoryU8(2, 3);
    for (i = 0; i < len; i++) {
        g_FieldPaletteBuffer[dst][i] = g_FieldPaletteBuffer[src][i];
    }
    PC_INC(5);
    return 0;
}

s32 OpcodeFuncCppal2(void) {
    s16 len;
    s16 srcOffs, dstOffs;
    u8 src, dst;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("cppal", 7);
    }
    len = FieldEventReadMemoryU8(4, 7) + 1;
    src = GET_PARAM_U8(3);
    dst = GET_PARAM_U8(4);
    srcOffs = FieldEventReadMemoryU8(1, 5);
    dstOffs = FieldEventReadMemoryU8(2, 6);
    len += srcOffs;
    for (; srcOffs < len; srcOffs++, dstOffs++) {
        g_FieldPaletteBuffer[dst][dstOffs] = g_FieldPaletteBuffer[src][srcOffs];
    }
    PC_INC(8);
    return 0;
}

s32 OpcodeFuncRtpal(void) {
    s16 rotation, end;
    s16 srcIndex, dstIndex;
    u8 src, dst;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("rtpal", 6);
    }
    end = GET_PARAM_U8(6) + 1;
    src = FieldEventReadMemoryU8(1, 3);
    dst = FieldEventReadMemoryU8(2, 4);
    rotation = FieldEventReadMemoryU8(4, 5);
    // Bug: "end" is the count already, so both loops copy one colour too many
    for (srcIndex = 0, dstIndex = rotation; dstIndex <= end; srcIndex++, dstIndex++) {
        g_FieldPaletteBuffer[dst][dstIndex] = g_FieldPaletteBuffer[src][srcIndex];
    }
    for (srcIndex = end - rotation, dstIndex = 0; srcIndex <= end; srcIndex++, dstIndex++) {
        g_FieldPaletteBuffer[dst][dstIndex] = g_FieldPaletteBuffer[src][srcIndex];
    }
    PC_INC(7);
    return 0;
}

s32 OpcodeFuncRtpal2(void) {
    s16 start, end, rotation;
    s16 srcIndex, dstIndex;
    u8 src, dst;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("rtpal", 7);
    }
    end = FieldEventReadMemoryU8(4, 7) + 1;
    src = GET_PARAM_U8(3);
    dst = GET_PARAM_U8(4);
    start = FieldEventReadMemoryU8(1, 5);
    rotation = FieldEventReadMemoryU8(2, 6);
    end += start;
    // Bug: one colour too many as in RTPAL, and the first loop writes from "rotation", not "start + rotation"
    for (srcIndex = start, dstIndex = rotation; dstIndex <= end; srcIndex++, dstIndex++) {
        g_FieldPaletteBuffer[dst][dstIndex] = g_FieldPaletteBuffer[src][srcIndex];
    }
    for (srcIndex = end - rotation, dstIndex = start; srcIndex <= end; srcIndex++, dstIndex++) {
        g_FieldPaletteBuffer[dst][dstIndex] = g_FieldPaletteBuffer[src][srcIndex];
    }
    PC_INC(8);
    return 0;
}

// Each colour packs three 5-bit channels beneath COLOR_STP. Unlike SAMPLER, a nonzero
// source that becomes zero gets COLOR_STP so that the resulting black stays visible.
#define COLOR_CHANNEL_MAX 0x1F

#define SIGN_EXTEND(delta)                                                                                             \
    if (delta & 0x80) {                                                                                                \
        delta ^= 0xFF00;                                                                                               \
    }
#define CLAMP_COLOR(color)                                                                                             \
    if (color > COLOR_CHANNEL_MAX) {                                                                                   \
        color = COLOR_CHANNEL_MAX;                                                                                     \
    }                                                                                                                  \
    if (color < 0) {                                                                                                   \
        color = 0;                                                                                                     \
    }
#define LIMIT_COLOR(color)                                                                                             \
    if (color >= COLOR_CHANNEL_MAX + 1) {                                                                              \
        color = COLOR_CHANNEL_MAX;                                                                                     \
    }

s32 OpcodeFuncAdpal(void) {
    s16 i, count;
    s16 red, green, blue;
    s16 redDelta, greenDelta, blueDelta;
    u8 src, dst;
    u16 color;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("adpal", 8);
    }
    count = GET_PARAM_U8(9) + 1;
    src = FieldEventReadMemoryU8(1, 4);
    dst = FieldEventReadMemoryU8(2, 5);
    blueDelta = FieldEventReadMemoryU8(3, 6);
    greenDelta = FieldEventReadMemoryU8(4, 7);
    redDelta = FieldEventReadMemoryU8(5, 8);
    SIGN_EXTEND(blueDelta);
    SIGN_EXTEND(greenDelta);
    SIGN_EXTEND(redDelta);
    for (i = 0; i < count; i++) {
        color = g_FieldPaletteBuffer[src][i];
        red = (color & COLOR_CHANNEL_MAX) + redDelta;
        CLAMP_COLOR(red);
        green = ((color >> 5) & COLOR_CHANNEL_MAX) + greenDelta;
        CLAMP_COLOR(green);
        blue = ((color >> 10) & COLOR_CHANNEL_MAX) + blueDelta;
        CLAMP_COLOR(blue);
        g_FieldPaletteBuffer[dst][i] = (blue << 10) | (green << 5) | red | (color & COLOR_STP);
        if (g_FieldPaletteBuffer[dst][i] == 0) {
            if (color) {
                g_FieldPaletteBuffer[dst][i] = COLOR_STP;
            }
        }
    }
    PC_INC(10);
    return 0;
}

s32 OpcodeFuncAdpal2(void) {
    s16 i, start, count;
    s16 red, green, blue;
    s16 redDelta, greenDelta, blueDelta;
    u8 src, dst;
    u16 color;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("adpal", 8);
    }
    count = FieldEventReadMemoryU8(6, 10) + 1;
    src = GET_PARAM_U8(4);
    dst = GET_PARAM_U8(5);
    start = FieldEventReadMemoryU8(1, 6);
    blueDelta = FieldEventReadMemoryU8(2, 7);
    greenDelta = FieldEventReadMemoryU8(3, 8);
    redDelta = FieldEventReadMemoryU8(4, 9);
    SIGN_EXTEND(blueDelta);
    SIGN_EXTEND(greenDelta);
    SIGN_EXTEND(redDelta);
    count += start;
    for (i = start; i < count; i++) {
        color = g_FieldPaletteBuffer[src][i];
        red = (color & COLOR_CHANNEL_MAX) + redDelta;
        CLAMP_COLOR(red);
        green = ((color >> 5) & COLOR_CHANNEL_MAX) + greenDelta;
        CLAMP_COLOR(green);
        blue = ((color >> 10) & COLOR_CHANNEL_MAX) + blueDelta;
        CLAMP_COLOR(blue);
        g_FieldPaletteBuffer[dst][i] = (blue << 10) | (green << 5) | red | (color & COLOR_STP);
        if (g_FieldPaletteBuffer[dst][i] == 0) {
            if (color) {
                g_FieldPaletteBuffer[dst][i] = COLOR_STP;
            }
        }
    }
    PC_INC(11);
    return 0;
}

s32 OpcodeFuncMppal(void) {
    s16 i, count;
    u16 red, green, blue;
    u16 redScale, greenScale, blueScale;
    u8 src, dst;
    u16 color;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("mppal", 8);
    }
    count = GET_PARAM_U8(9) + 1;
    src = FieldEventReadMemoryU8(1, 4);
    dst = FieldEventReadMemoryU8(2, 5);
    blueScale = FieldEventReadMemoryU8(3, 6);
    greenScale = FieldEventReadMemoryU8(4, 7);
    redScale = FieldEventReadMemoryU8(5, 8);
    // Each component doubles before scaling. Green and blue also include the top bit
    // of the preceding component. At a scale of 64 the extra bit disappears in the shift.
    // Bug: the masks of green and blue also take in the highest bit of the component below. MPPAL2 has the same.
    for (i = 0; i < count; i++) {
        color = g_FieldPaletteBuffer[src][i];
        if (color) {
            red = (color << 1) & 0x3E;
            red = (redScale * red) >> 7;
            green = (color >> 4) & 0x3F;
            green = (greenScale * green) >> 7;
            blue = (color >> 9) & 0x3F;
            blue = (blueScale * blue) >> 7;
            LIMIT_COLOR(blue);
            LIMIT_COLOR(green);
            LIMIT_COLOR(red);
            g_FieldPaletteBuffer[dst][i] = (blue << 10) | (green << 5) | red | (color & COLOR_STP);
            if (!g_FieldPaletteBuffer[dst][i]) {
                g_FieldPaletteBuffer[dst][i] = COLOR_STP;
            }
        }
    }
    PC_INC(10);
    return 0;
}

s32 OpcodeFuncMppal2(void) {
    s16 i, start, count;
    u16 red, green, blue;
    u16 redScale, greenScale, blueScale;
    u8 src, dst;
    u16 color;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("mppal", 8);
    }
    count = FieldEventReadMemoryU8(6, 10) + 1;
    src = GET_PARAM_U8(4);
    dst = GET_PARAM_U8(5);
    start = FieldEventReadMemoryU8(1, 6);
    blueScale = FieldEventReadMemoryU8(2, 7);
    greenScale = FieldEventReadMemoryU8(3, 8);
    redScale = FieldEventReadMemoryU8(4, 9);
    count += start;
    for (i = start; i < count; i++) {
        color = g_FieldPaletteBuffer[src][i];
        if (color) {
            red = (color << 1) & 0x3E;
            red = (redScale * red) >> 7;
            green = (color >> 4) & 0x3F;
            green = (greenScale * green) >> 7;
            blue = (color >> 9) & 0x3F;
            blue = (blueScale * blue) >> 7;
            LIMIT_COLOR(blue);
            LIMIT_COLOR(green);
            LIMIT_COLOR(red);
            g_FieldPaletteBuffer[dst][i] = (blue << 10) | (green << 5) | red | (color & COLOR_STP);
            if (!g_FieldPaletteBuffer[dst][i]) {
                g_FieldPaletteBuffer[dst][i] = COLOR_STP;
            }
        }
    }
    PC_INC(11);
    return 0;
}
