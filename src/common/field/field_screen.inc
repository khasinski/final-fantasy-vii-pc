// Fades, walkmesh locks and screen effects

s32 OpcodeFuncFade(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("fade", 8);
    }
    g_FieldStatePtr->fadeType = GET_PARAM_U8(7);
    switch (g_FieldStatePtr->fadeType) {
    case FFT_INSTANT:
        break;
    case FFT_INV4_TO_FIELD_SUB:
    case FFT_STANDARD_TO_FIELD_ADD:
    case FFT_INSTANT_INV1_SUB_HOLD_FIELD:
    case FFT_INSTANT_STANDARD_ADD_HOLD_FIELD:
        g_FieldStatePtr->fadeAdjust = GET_PARAM_U8(8) + 1;
        break;
    case FFT_FIELD_TO_INV4_SUB:
    case FFT_FIELD_TO_STANDARD_ADD:
    case FFT_INSTANT_INV1_SUB_HOLD_COLOR:
    case FFT_INSTANT_STANDARD_ADD_HOLD_COLOR:
        g_FieldStatePtr->fadeAdjust = GET_PARAM_U8(8);
        break;
    }
    g_FieldStatePtr->fadeSpeed = GET_PARAM_U8(6);
    g_FieldStatePtr->fadeRed = FieldEventReadMemoryU8(1, 3);
    g_FieldStatePtr->fadeGreen = FieldEventReadMemoryU8(2, 4);
    g_FieldStatePtr->fadeBlue = FieldEventReadMemoryU8(4, 5);
    PC_INC(9);
    return 0;
}

s32 OpcodeFuncNfade(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("nfade", 8);
    }
    g_FieldStatePtr->fadeType = GET_PARAM_U8(3);
    g_FieldStatePtr->nFadeRedTarget = FieldEventReadMemoryU8(1, 4);
    g_FieldStatePtr->nFadeGreenTarget = FieldEventReadMemoryU8(2, 5);
    g_FieldStatePtr->nFadeBlueTarget = FieldEventReadMemoryU8(3, 6);
    g_FieldStatePtr->fadeAdjust = 0;
    g_FieldStatePtr->fadeSpeed = FieldEventReadMemoryS16(4, 7);
    PC_INC(9);
    return 0;
}

s32 OpcodeFuncFadew(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("fadew", 0);
    }
    switch (g_FieldStatePtr->fadeType) {
    case FFT_INSTANT:
    case FFT_INSTANT_BLACK:
        PC_INC(1);
        return 0;
    case FFT_INV4_TO_FIELD_SUB:
    case FFT_STANDARD_TO_FIELD_ADD:
    case FFT_INSTANT_INV1_SUB_HOLD_FIELD:
    case FFT_INSTANT_STANDARD_ADD_HOLD_FIELD:
        if (g_FieldStatePtr->fadeAdjust == 0) {
            PC_INC(1);
            return 0;
        }
        return 1;
    case FFT_FIELD_TO_INV4_SUB:
    case FFT_FIELD_TO_STANDARD_ADD:
    case FFT_INSTANT_INV1_SUB_HOLD_COLOR:
    case FFT_INSTANT_STANDARD_ADD_HOLD_COLOR:
        if (g_FieldStatePtr->fadeAdjust >= 255) {
            PC_INC(1);
            return 0;
        }
        return 1;
    }

    if (g_FieldStatePtr->fadeAdjust == g_FieldStatePtr->fadeSpeed) {
        PC_INC(1);
        return 0;
    }
    return 1;
}

s32 OpcodeFuncIdlck(void) {
    s16 triangleId;
    s16 byteIndex;
    s16 bitIndex;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("idlck", 3);
    }
    GET_PARAM_16(triangleId, 1);
    byteIndex = triangleId / 8;
    bitIndex = triangleId % 8;
    if (GET_PARAM_U8(3)) {
        g_FieldStatePtr->blockedAccesses[byteIndex] |= 1 << bitIndex;
    } else {
        g_FieldStatePtr->blockedAccesses[byteIndex] &= ~(1 << bitIndex);
    }
    PC_INC(4);
    return 0;
}

s32 OpcodeFuncGwcol(void) {
    s16 color;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("gwcol", 6);
    }
    color = FieldEventReadMemoryU8(1, 3);
    color *= 3;
    FieldEventWriteMemoryU8(2, 4, g_MenuColors[color]);
    FieldEventWriteMemoryU8(3, 5, g_MenuColors[color + 1]);
    FieldEventWriteMemoryU8(4, 6, g_MenuColors[color + 2]);
    PC_INC(7);
    return 0;
}

s32 OpcodeFuncSwcol(void) {
    s16 color;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("swcol", 6);
    }
    color = FieldEventReadMemoryU8(1, 3);
    color *= 3;
    g_MenuColors[color] = FieldEventReadMemoryU8(2, 4);
    g_MenuColors[color + 1] = FieldEventReadMemoryU8(3, 5);
    g_MenuColors[color + 2] = FieldEventReadMemoryU8(4, 6);
    PC_INC(7);
    return 0;
}

s32 OpcodeFuncLstmp(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("lstmp", 2);
    }
    FieldEventWriteMemoryS16(2, 2, g_FieldStatePtr->prevFieldId);
    PC_INC(3);
    return 0;
}

s32 OpcodeFuncShake(void) {
    u8 axisMask;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("shake", 7);
    }
    axisMask = GET_PARAM_U8(3);
    if (axisMask & SHAKE_X) {
        g_FieldStatePtr->shakeX.enabled = 1;
        g_FieldStatePtr->shakeX.amplitude = FieldEventReadMemoryU8(1, 4);
        g_FieldStatePtr->shakeX.numStepsPerSegment = FieldEventReadMemoryU8(2, 5);
    } else {
        g_FieldStatePtr->shakeX.enabled = 0;
    }
    if (axisMask & SHAKE_Y) {
        g_FieldStatePtr->shakeY.enabled = 1;
        g_FieldStatePtr->shakeY.amplitude = FieldEventReadMemoryU8(3, 6);
        g_FieldStatePtr->shakeY.numStepsPerSegment = FieldEventReadMemoryU8(4, 7);
    } else {
        g_FieldStatePtr->shakeY.enabled = 0;
    }
    PC_INC(8);
    return 0;
}
