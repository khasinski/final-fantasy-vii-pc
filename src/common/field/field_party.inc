// Party membership and field models

static void SetPcModel(void) {
    if (FIELD_PARTY(0) != CHAR_EMPTY && g_CharIdToEntity[FIELD_PARTY(0)] != NO_ENTITY &&
        g_EntityToModel[g_CharIdToEntity[FIELD_PARTY(0)]] != NO_MODEL) {
        g_FieldStatePtr->pcModelId = g_EntityToModel[g_CharIdToEntity[FIELD_PARTY(0)]];
    }
}

s32 OpcodeFuncPc(void) {
    u8 charId;
    s32 i;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("pc", 1);
    }

    charId = GET_PARAM_U8(1);
    g_CharIdToEntity[charId] = g_CurrentEntity;

    for (i = 0; i < NUM_PARTY; i++) {
        if (FIELD_PARTY(i) == charId) {
            if (i != 0) {
                THIS_MODEL.visible = 0;
                THIS_MODEL.solidOff = 1;
                THIS_MODEL.talkOff = 1;
            } else {
                g_FieldStatePtr->pcModelId = THIS_MODEL_ID;
            }

            PC_INC(2);
            return 0;
        }
    }

    g_CharIdToEntity[charId] = g_CurrentEntity;

    THIS_MODEL.visible = 0;
    THIS_MODEL.solidOff = 1;
    THIS_MODEL.talkOff = 1;

    PC_INC(2);
    return 0;
}

static void PartyFromBank2ToSave(s32 changed);

s32 OpcodeFuncPrtyp(void) {
    s32 i;
    u8 charId;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("prtyp", 1);
    }

    charId = GET_PARAM_U8(1);
    for (i = 0; i < NUM_PARTY; i++) {
        if (FIELD_PARTY(i) == charId) {
            PC_INC(2);
            SetPcModel();
            PartyFromBank2ToSave(0);
            return 0;
        }
    }

    for (i = 0; i < NUM_PARTY; i++) {
        if (FIELD_PARTY(i) == CHAR_EMPTY) {
            ADD_PARTY_MEMBER(i, charId);

            if (g_DebugLevel & DEBUG_ANY) {
                FieldDebugPrintValue("p+ ef=", g_CharIdToEntity[charId], 2);
            }
            PC_INC(2);
            SetPcModel();
            PartyFromBank2ToSave(1);
            return 0;
        }
    }

    ADD_PARTY_MEMBER(2, charId);
    if (g_DebugLevel & DEBUG_ANY) {
        FieldDebugPrintValue("p+ lf=", g_CharIdToEntity[charId], 2);
    }
    PC_INC(2);
    SetPcModel();
    PartyFromBank2ToSave(1);
    return 0;
}

s32 OpcodeFuncPrtym(void) {
    s32 i;
    u8 charId;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("prtym", 1);
    }

    charId = GET_PARAM_U8(1);

    for (i = 0; i < NUM_PARTY; i++) {
        if (FIELD_PARTY(i) == charId) {
            FIELD_PARTY(i) = CHAR_EMPTY;
            PartyFromBank2ToSave(1);
            SetPcModel();
            PC_INC(2);
            return 0;
        }
    }

    PartyFromBank2ToSave(1);
    SetPcModel();
    PC_INC(2);
    return 0;
}

static void PartyReplace(u8* newParty);

s32 OpcodeFuncPrtye(void) {
    u8 newParty[NUM_PARTY];
    s32 i;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("prtye", 3);
    }

    for (i = 0; i < NUM_PARTY; i++) {
        newParty[i] = GET_PARAM_U8(1 + i);
    }

    PartyReplace(newParty);
    PC_INC(4);
    return 0;
}

s32 OpcodeFuncSptye(void) {
    u8 newParty[NUM_PARTY];
    s32 i;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("sptye", 5);
    }

    for (i = 0; i < NUM_PARTY; i++) {
        newParty[i] = FieldEventReadMemoryU8(1 + i, 3 + i);
    }

    PartyReplace(newParty);
    PC_INC(6);
    return 0;
}

s32 OpcodeFuncGptye(void) {
    s32 i;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("gptye", 5);
    }

    for (i = 0; i < NUM_PARTY; i++) {
        FieldEventWriteMemoryU8(1 + i, 3 + i, FIELD_PARTY(i));
    }
    PC_INC(6);
    return 0;
}

// The party: the savemap has one, the scripts another one in bank 2 (FIELD_PARTY). These functions keep them the same.

// Partial replace of bank 2 party with newParty.
// Any free slots in newParty are taken up by members of bank 2 party.
// The result is then transferred to main party in save.
static void PartyReplace(u8* newParty) {
    s32 i, j;

    // Remove requested members from old party.
    for (i = 0; i < NUM_PARTY; i++) {
        if (newParty[i] != CHAR_EMPTY) {
            for (j = 0; j < NUM_PARTY; j++) {
                if (newParty[i] == FIELD_PARTY(j)) {
                    FIELD_PARTY(j) = CHAR_EMPTY;
                }
            }
        }
    }

    // Add remaining members of old party to empty slots in new party.
    for (i = 0; i < NUM_PARTY; i++) {
        if (FIELD_PARTY(i) != CHAR_EMPTY) {
            for (j = 0; j < NUM_PARTY; j++) {
                if (newParty[j] == CHAR_EMPTY) {
                    newParty[j] = FIELD_PARTY(i);
                    j = NUM_PARTY;
                }
            }
        }
    }

    // Overwrite old party with new party.
    for (i = 0; i < NUM_PARTY; i++) {
        // Convert forced empty slots to regular empty slots.
        if (newParty[i] == CHAR_FORCE_EMPTY) {
            newParty[i] = CHAR_EMPTY;
        }

        ADD_PARTY_MEMBER(i, newParty[i]);
    }

    PartyFromBank2ToSave(1);
    SetPcModel();
}

// Compares two sets of parties and returns which members don't exist in both.
static void PartyCompare(u8* party1, u8* party2, u8* party2Only, u8* party1Only) {
    s32 i, j, k;

    for (i = 0; i < NUM_PARTY; i++) {
        party2Only[i] = CHAR_EMPTY;
        party1Only[i] = CHAR_EMPTY;
    }

    k = 0;
    for (i = 0; i < NUM_PARTY; i++) {
        for (j = 0; j < NUM_PARTY; j++) {
            if (party2[i] == party1[j]) {
                goto foundInParty1; // a break and a test of j give other code, here and below
            }
        }
        party2Only[k++] = party2[i];
    foundInParty1:;
    }

    k = 0;
    for (i = 0; i < NUM_PARTY; i++) {
        for (j = 0; j < NUM_PARTY; j++) {
            if (party1[i] == party2[j]) {
                goto foundInParty2;
            }
        }
        party1Only[k++] = party1[i];
    foundInParty2:;
    }
}

static void PartyRemove(u8* party, u8* toRemove);
static void PartyAdd(u8* party, u8* toAdd);

// Transfers party from bank 2 to save while preserving order in save of
// characters existing in both parties. The parameter is not used.
static void PartyFromBank2ToSave(s32 changed) {
    u8 notInSave[NUM_PARTY];
    u8 notInBank2[NUM_PARTY];

    PartyCompare(Savemap.partyID, &FIELD_PARTY(0), notInSave, notInBank2);
    PartyRemove(Savemap.partyID, notInBank2);
    PartyAdd(Savemap.partyID, notInSave);
    g_PartyUpdatedByFieldScript = 1;
}

// Transfers party from save to bank 2 while preserving order in bank 2 of
// characters existing in both parties.
void PartyFromSaveToBank2(void) {
    u8 notInBank2[NUM_PARTY];
    u8 notInSave[NUM_PARTY];

    PartyCompare(&FIELD_PARTY(0), Savemap.partyID, notInBank2, notInSave);
    PartyRemove(&FIELD_PARTY(0), notInSave);
    PartyAdd(&FIELD_PARTY(0), notInBank2);
}

static void PartyRemove(u8* party, u8* toRemove) {
    s32 i, j;

    for (i = 0; i < NUM_PARTY; i++) {
        for (j = 0; j < NUM_PARTY; j++) {
            if (toRemove[i] == party[j]) {
                party[j] = CHAR_EMPTY;
            }
        }
    }
}

// Adds characters from toAdd to the first free slots in party.
static void PartyAdd(u8* party, u8* toAdd) {
    s32 i, j;

    for (i = 0; i < NUM_PARTY; i++) {
        for (j = 0; j < NUM_PARTY; j++) {
            if (party[j] == CHAR_EMPTY) {
                party[j] = toAdd[i];
                break;
            }
        }
    }
}

s32 OpcodeFuncPrtyq(void) {
    s32 i;
    u8 charId;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("prtyq", 2);
    }

    charId = GET_PARAM_U8(1);

    for (i = 0; i < NUM_PARTY; i++) {
        if (FIELD_PARTY(i) == charId) {
            if (g_DebugLevel & DEBUG_ANY) {
                FieldDebugPrintValue("prty=TRUE", 0, 0);
            }
            PC_INC(3);
            return 0;
        }
    }

    if (g_DebugLevel & DEBUG_ANY) {
        FieldDebugPrintValue("prty=FALSE", 0, 0);
    }
    PC_INC(GET_PARAM_U8(2) + 2);
    return 0;
}

s32 OpcodeFuncMembq(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("membq", 2);
    }

    if ((1 << GET_PARAM_U8(1)) & Savemap.phs_visibility_mask) {
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("memb=TRUE", 0, 0);
        }
        PC_INC(3);
        return 0;
    }

    if (g_DebugLevel & DEBUG_ANY) {
        FieldDebugPrintValue("memb=FALSE", 0, 0);
    }
    PC_INC(GET_PARAM_U8(2) + 2);
    return 0;
}

s32 OpcodeFuncMmbPlusMinus(void) {
    s16 i;
    s16 charId;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("mmb+-", 3);
    }

    charId = GET_PARAM_U8(2);

    if (GET_PARAM_U8(1)) {
        Savemap.phs_visibility_mask |= 1 << charId;
    } else {
        Savemap.phs_visibility_mask &= ~(1 << charId);
        // Unlike PRTYM this does not change the party of the savemap.
        for (i = 0; i < NUM_PARTY; i++) {
            if (FIELD_PARTY(i) == charId) {
                FIELD_PARTY(i) = CHAR_EMPTY;
            }
        }
    }

    PC_INC(3);
    return 0;
}

s32 OpcodeFuncMmblk(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("mmblk", 3);
    }

    Savemap.phs_locking_mask |= 1 << GET_PARAM_U8(1);
    PC_INC(2);
    return 0;
}

s32 OpcodeFuncMmbuk(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("mmbuk", 3);
    }

    Savemap.phs_locking_mask &= ~(1 << GET_PARAM_U8(1));
    PC_INC(2);
    return 0;
}

s32 OpcodeFuncSolid(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("solid", 1);
    }

    if (THIS_MODEL_ID != NO_MODEL) {
        THIS_MODEL.solidOff = GET_PARAM_U8(1);
    }
    PC_INC(2);
    return 0;
}

s32 OpcodeFuncVwoft(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("vwoft", 6);
    }
    if (GET_PARAM_U8(6) == OMODE_INSTANT) {
        g_FieldStatePtr->viewOffset = FieldEventReadMemoryS16(1, 2);
        g_FieldStatePtr->viewOffsetNumSteps = 0;
        g_FieldStatePtr->viewOffsetCurrentStep = 0;
        g_FieldStatePtr->viewOffsetMode = OMODE_INSTANT;
        g_FieldStatePtr->viewOffsetStart = 0;
        g_FieldStatePtr->viewOffsetTarget = 0;
        PC_INC(7);
        return 0;
    }
    g_FieldStatePtr->viewOffsetStart = g_FieldStatePtr->viewOffset;
    g_FieldStatePtr->viewOffsetTarget = FieldEventReadMemoryS16(1, 2);
    g_FieldStatePtr->viewOffsetNumSteps = FieldEventReadMemoryS16(2, 4);
    g_FieldStatePtr->viewOffsetMode = GET_PARAM_U8(6);
    g_FieldStatePtr->viewOffsetCurrentStep = 0;
    PC_INC(7);
    return 0;
}

// Joining and splitting the party

static s32 FieldEventJoinUpdate(s16 entityId, s16 numSteps);

s32 OpcodeFuncJoin(void) {
    s16 i;
    s16 partyChar2, partyChar3;
    s16 done2, done3;
    s16 charId;
    s16 pcEntity;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("join", 1);
    }
    g_EntityForSplitJoin = g_CurrentEntity;
    partyChar2 = FIELD_PARTY(1);
    if (partyChar2 != CHAR_EMPTY) {
        done2 = FieldEventJoinUpdate(g_CharIdToEntity[partyChar2], GET_PARAM_U8(1));
    } else {
        done2 = 1;
    }
    partyChar3 = FIELD_PARTY(2);
    if (partyChar3 != CHAR_EMPTY) {
        done3 = FieldEventJoinUpdate(g_CharIdToEntity[partyChar3], GET_PARAM_U8(1));
    } else {
        done3 = 1;
    }

    if (done2 && done3) {
        for (i = 0; i < NUM_PARTY; i++) {
            charId = FIELD_PARTY(i);
            if (charId == CHAR_EMPTY) {
                continue;
            }
            g_EntitySplitJoinState[g_CharIdToEntity[charId]] = SPLIT_JOIN_NONE;
            if (i == 0 && HAS_MODEL(g_CharIdToEntity[charId])) {
                g_FieldEntityPtr[g_EntityToModel[g_CharIdToEntity[charId]]].solidOff = 0;
            }
        }
        g_FieldStatePtr->characterLock = g_CharacterLock;
        g_EntityForSplitJoin = NO_ENTITY;
        PC_INC(2);
        return 0;
    }

    g_FieldStatePtr->characterLock = 1;
    if (FIELD_PARTY(0) != CHAR_EMPTY) {
        pcEntity = g_CharIdToEntity[FIELD_PARTY(0)];
        if (HAS_MODEL(pcEntity)) {
            g_EntitySplitJoinState[pcEntity] = SPLIT_JOIN_MOVE;
            ENTITY_MODEL(pcEntity).scriptedMoveMode = SMODE_NONE;
            ENTITY_MODEL(pcEntity).actionState = ACTION_START;
            ENTITY_MODEL(pcEntity).solidOff = 1;
        }
    }
    return 1;
}

static s32 FieldEventSplitUpdate(s16 entityId, s16 x, s16 y, u8 direction, s16 numSteps);

s32 OpcodeFuncSplit(void) {
    s16 i;
    s16 partyChar2, partyChar3; // later: this member is done. Variables of their own, as in JOIN, give other registers
    s16 charId;
    s16 pcEntity;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("split", 8);
    }
    g_EntityForSplitJoin = g_CurrentEntity;
    partyChar2 = FIELD_PARTY(1);
    if (partyChar2 == CHAR_EMPTY) {
        partyChar2 = 1;
    } else {
        partyChar2 =
            FieldEventSplitUpdate(g_CharIdToEntity[partyChar2], FieldEventReadMemoryS16(1, 4),
                                  FieldEventReadMemoryS16(2, 6), FieldEventReadMemoryU8(3, 8), GET_PARAM_U8(14));
    }
    partyChar3 = FIELD_PARTY(2);
    if (partyChar3 == CHAR_EMPTY) {
        partyChar3 = 1;
    } else {
        partyChar3 =
            FieldEventSplitUpdate(g_CharIdToEntity[partyChar3], FieldEventReadMemoryS16(4, 9),
                                  FieldEventReadMemoryS16(5, 11), FieldEventReadMemoryU8(6, 13), GET_PARAM_U8(14));
    }

    // From here on as in JOIN, except for the size of the opcode
    if (partyChar2 && partyChar3) {
        for (i = 0; i < NUM_PARTY; i++) {
            charId = FIELD_PARTY(i);
            if (charId == CHAR_EMPTY) {
                continue;
            }
            g_EntitySplitJoinState[g_CharIdToEntity[charId]] = SPLIT_JOIN_NONE;
            if (i == 0 && HAS_MODEL(g_CharIdToEntity[charId])) {
                g_FieldEntityPtr[g_EntityToModel[g_CharIdToEntity[charId]]].solidOff = 0;
            }
        }
        g_FieldStatePtr->characterLock = g_CharacterLock;
        g_EntityForSplitJoin = NO_ENTITY;
        PC_INC(15);
        return 0;
    }

    g_FieldStatePtr->characterLock = 1;
    if (FIELD_PARTY(0) != CHAR_EMPTY) {
        pcEntity = g_CharIdToEntity[FIELD_PARTY(0)];
        if (HAS_MODEL(pcEntity)) {
            g_EntitySplitJoinState[pcEntity] = SPLIT_JOIN_MOVE;
            ENTITY_MODEL(pcEntity).scriptedMoveMode = SMODE_NONE;
            ENTITY_MODEL(pcEntity).actionState = ACTION_START;
            ENTITY_MODEL(pcEntity).solidOff = 1;
        }
    }
    return 1;
}

static s32 FieldEventSplitJoinEndMove(s16 entityId);
static void FieldEventSplitJoinSetTurn(s16 entityId, u8 startDirection, u8 endDirection);
static s32 FieldEventSplitJoinEndTurn(s16 entityId);
static void FieldEventSplitJoinSetMove(s16 entityId, s16 x, s16 y, s16 numSteps, s16 copyPcPos);

static s32 FieldEventJoinUpdate(s16 entityId, s16 numSteps) {
    VECTOR start, target;
    s32 distance;
    s16 pcEntity;

    if (FIELD_PARTY(0) == CHAR_EMPTY) {
        return 1;
    }
    pcEntity = g_CharIdToEntity[FIELD_PARTY(0)];
    if (g_DebugLevel & DEBUG_ANY) {
        FieldDebugPrintValue("join p0=", pcEntity, 2);
    }
    if (g_DebugLevel & DEBUG_ANY) {
        FieldDebugPrintValue("join p1=", entityId, 2);
    }
    if (!HAS_MODEL(pcEntity) || !HAS_MODEL(entityId)) {
        return 1;
    }

    switch (g_EntitySplitJoinState[entityId]) {
    case SPLIT_JOIN_NONE:
        start.vx = FROM_FIXED(ENTITY_MODEL(entityId).posX);
        start.vy = FROM_FIXED(ENTITY_MODEL(entityId).posY);
        start.vz = FROM_FIXED(ENTITY_MODEL(entityId).posZ);
        target.vx = FROM_FIXED(ENTITY_MODEL(pcEntity).posX);
        target.vy = FROM_FIXED(ENTITY_MODEL(pcEntity).posY);
        target.vz = FROM_FIXED(ENTITY_MODEL(pcEntity).posZ);
        FieldEventSplitJoinSetTurn(entityId, ENTITY_MODEL(entityId).dir,
                                   FieldEntityDirByVec(&start, &target, &distance));
        g_EntitySplitJoinState[entityId] = SPLIT_JOIN_TURN;
        break;
    case SPLIT_JOIN_MOVE:
        if (FieldEventSplitJoinEndMove(entityId)) {
            ENTITY_MODEL(entityId).solidOff = 1;
            ENTITY_MODEL(entityId).talkOff = 1;
            ENTITY_MODEL(entityId).visible = 0;
            g_EntitySplitJoinState[entityId] = SPLIT_JOIN_DONE;
            return 1;
        }
        break;
    case SPLIT_JOIN_TURN:
        if (FieldEventSplitJoinEndTurn(entityId)) {
            FieldEventSplitJoinSetMove(entityId, FROM_FIXED(ENTITY_MODEL(pcEntity).posX),
                                       FROM_FIXED(ENTITY_MODEL(pcEntity).posY), numSteps, 0);
            g_EntitySplitJoinState[entityId] = SPLIT_JOIN_MOVE;
            if (g_DebugLevel & DEBUG_ANY) {
                FieldDebugPrintValue("end setmove", 0, 0);
            }
        }
        break;
    case SPLIT_JOIN_DONE:
        return 1;
    }
    return 0;
}

static s32 FieldEventSplitUpdate(s16 entityId, s16 x, s16 y, u8 direction, s16 numSteps) {
    if (g_DebugLevel & DEBUG_ANY) {
        FieldDebugPrintValue("split p1=", entityId, 2);
    }
    if (!HAS_MODEL(entityId)) {
        return 1;
    }

    switch (g_EntitySplitJoinState[entityId]) {
    case SPLIT_JOIN_NONE:
        FieldEventSplitJoinSetMove(entityId, x, y, numSteps, 1);
        g_EntitySplitJoinState[entityId] = SPLIT_JOIN_MOVE;
        break;
    case SPLIT_JOIN_MOVE:
        if (FieldEventSplitJoinEndMove(entityId)) {
            ENTITY_MODEL(entityId).solidOff = 0;
            ENTITY_MODEL(entityId).talkOff = 0;
            FieldEventSplitJoinSetTurn(entityId, ENTITY_MODEL(entityId).dir, direction);
            g_EntitySplitJoinState[entityId] = SPLIT_JOIN_TURN;
        }
        break;
    case SPLIT_JOIN_TURN:
        if (FieldEventSplitJoinEndTurn(entityId)) {
            g_EntitySplitJoinState[entityId] = SPLIT_JOIN_DONE;
            return 1;
        }
        break;
    case SPLIT_JOIN_DONE:
        return 1;
    }
    return 0;
}

static void FieldEventSplitJoinSetMove(s16 entityId, s16 x, s16 y, s16 numSteps, s16 copyPcPos) {
    VECTOR start, target;
    s32 distance;
    FieldModel* model;
    s32 entryId;
    FieldModelAnimation* anims;
    s16 pcEntity;

    if (FIELD_PARTY(0) == CHAR_EMPTY) {
        return;
    }
    pcEntity = g_CharIdToEntity[FIELD_PARTY(0)];
    if (!HAS_MODEL(pcEntity)) {
        return;
    }

    if (g_DebugLevel & DEBUG_ANY) {
        FieldDebugPrintValue("set move x=", x, 4);
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("set move y=", y, 4);
        }
    }
    ENTITY_MODEL(entityId).visible = 1;
    ENTITY_MODEL(entityId).solidOff = 1;
    ENTITY_MODEL(entityId).talkOff = 1;
    if (copyPcPos) {
        ENTITY_MODEL(entityId).posX = ENTITY_MODEL(pcEntity).posX;
        ENTITY_MODEL(entityId).posY = ENTITY_MODEL(pcEntity).posY;
        ENTITY_MODEL(entityId).posZ = ENTITY_MODEL(pcEntity).posZ;
        ENTITY_MODEL(entityId).posI = ENTITY_MODEL(pcEntity).posI;
    }
    ENTITY_MODEL(entityId).actionArg = 0;
    ENTITY_MODEL(entityId).dirLock = 0;
    ENTITY_MODEL(entityId).moveEndX = TO_FIXED(x);
    ENTITY_MODEL(entityId).moveEndY = TO_FIXED(y);
    g_SplitJoinOrigMoveSpeed[g_EntityToModel[entityId]] = ENTITY_MODEL(entityId).moveSpeed;
    start.vx = FROM_FIXED(ENTITY_MODEL(entityId).posX);
    start.vy = FROM_FIXED(ENTITY_MODEL(entityId).posY);
    start.vz = FROM_FIXED(ENTITY_MODEL(entityId).posZ);
    target.vx = x;
    target.vy = y;
    target.vz = FROM_FIXED(ENTITY_MODEL(entityId).posZ);
    FieldEntityDirByVec(&start, &target, &distance);

    ENTITY_MODEL(entityId).moveSpeed = (distance << 8) / numSteps;
    if (ENTITY_MODEL(entityId).moveSpeed > FIELD_SCALE_ONE * 3) {
        if (ENTITY_MODEL(entityId).activeAnimId != ANIM_RUN) {
            START_ANIM(ENTITY_MODEL(entityId), g_EntityToModel[entityId], ANIM_RUN);
        }
    } else if (ENTITY_MODEL(entityId).activeAnimId != ANIM_WALK) {
        START_ANIM(ENTITY_MODEL(entityId), g_EntityToModel[entityId], ANIM_WALK);
    }
    g_FieldModelAnimStatus[g_EntityToModel[entityId]] = ANIMSTATUS_SCRIPTED_LOOP;
    ENTITY_MODEL(entityId).scriptedMoveMode = SMODE_WALK;
    ENTITY_MODEL(entityId).actionState = ACTION_START;
}

static s32 FieldEventSplitJoinEndMove(s16 entityId) {
    if (ENTITY_MODEL(entityId).actionState != ACTION_DONE) {
        return 0;
    }
    if (g_DebugLevel & DEBUG_ANY) {
        FieldDebugPrintValue("end move", 0, 0);
    }
    ENTITY_MODEL(entityId).scriptedMoveMode = SMODE_NONE;
    ENTITY_MODEL(entityId).actionState = ACTION_START;
    g_FieldModelAnimStatus[g_EntityToModel[entityId]] = ANIMSTATUS_DEFAULT_LOOP;
    ENTITY_MODEL(entityId).moveSpeed = g_SplitJoinOrigMoveSpeed[g_EntityToModel[entityId]];
    return 1;
}

static void FieldEventSplitJoinSetTurn(s16 entityId, u8 startDirection, u8 endDirection) {
    s16 start, end, diff;

    if (g_DebugLevel & DEBUG_ANY) {
        FieldDebugPrintValue("set turn=", endDirection, 2);
    }
    if (g_EntityToModel[entityId] == NO_MODEL) {
        return;
    }
    ENTITY_MODEL(entityId).turnStart = startDirection;
    ENTITY_MODEL(entityId).turnType = OMODE_SMOOTH;
    ENTITY_MODEL(entityId).turnStep = 0;
    ENTITY_MODEL(entityId).turnSteps = 16;
    ENTITY_MODEL(entityId).turnEnd = endDirection;
    end = ENTITY_MODEL(entityId).turnEnd;
    start = ENTITY_MODEL(entityId).turnStart;
    diff = end - start;
    if (diff < 0) {
        diff = ~diff + 1;
    }
    if (diff > FULL_TURN / 2) {
        if (end > start) {
            ENTITY_MODEL(entityId).turnEnd = end - FULL_TURN;
        } else {
            ENTITY_MODEL(entityId).turnEnd = end + FULL_TURN;
        }
    }
}

static s32 FieldEventSplitJoinEndTurn(s16 entityId) {
    if (g_EntityToModel[entityId] == NO_MODEL) {
        return 1;
    }
    if (ENTITY_MODEL(entityId).turnType == OMODE_DONE) {
        if (g_DebugLevel & DEBUG_ANY) {
            FieldDebugPrintValue("end turn", 0, 0);
        }
        ENTITY_MODEL(entityId).turnType = OMODE_INSTANT;
        ENTITY_MODEL(entityId).turnStep = 0;
        ENTITY_MODEL(entityId).turnSteps = 0;
        return 1;
    }
    return 0;
}
