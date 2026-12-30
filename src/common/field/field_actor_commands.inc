// Model assignment and animation

// 0xA1  CHAR assigns the next model slot to this entity. The operand sets the unread charId.
s32 OpcodeFuncChar(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("char", 1);
    }
    THIS_MODEL_ID = g_FieldModelCount++;
    THIS_MODEL.charId = GET_PARAM_U8(1);
    THIS_MODEL.visible = 1;
    THIS_MODEL.entityId = g_CurrentEntity;
    PC_INC(2);
    return 0;
}

// 0xA2  DFANM sets the default loop and releases a held frame. Operand 2 divides the base speed.
s32 OpcodeFuncDfanm(void) {
    u8 modelIdx;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("dfanm", 2);
    }
    if (THIS_MODEL_ID != NO_MODEL) {
        g_FieldModelAnimId[THIS_MODEL_ID] = GET_PARAM_U8(1);
        g_FieldModelDefaultAnimSpeed[THIS_MODEL_ID] = g_FieldModelBaseAnimSpeed[THIS_MODEL_ID] / GET_PARAM_U8(2);
        modelIdx = THIS_MODEL_ID;
        if (g_FieldModelAnimStatus[modelIdx] == ANIMSTATUS_HOLD_FRAME) {
            g_FieldModelAnimStatus[modelIdx] = ANIMSTATUS_DEFAULT_LOOP;
        }
    }
    PC_INC(3);
    return 1;
}

// 0xDC  CCANM selects the idle, walk or run animation. The second operand is ignored.
s32 OpcodeFuncCcanm(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("ccanm", 3);
    }
    switch (GET_PARAM_U8(3)) {
    case CCANM_IDLE:
        g_FieldStatePtr->idleAnimId = GET_PARAM_U8(1);
        break;
    case CCANM_WALK:
        g_FieldStatePtr->walkAnimId = GET_PARAM_U8(1);
        break;
    case CCANM_RUN:
        g_FieldStatePtr->runAnimId = GET_PARAM_U8(1);
        break;
    }
    PC_INC(4);
    return 0;
}

// Start at frame zero. Operand 1 selects the animation and operand 2 divides its base speed.
static void StartModelAnimation(void) {
    FieldModelAnimation* anims;
    FieldModel* model;

    THIS_MODEL.activeAnimId = GET_PARAM_U8(1);
    THIS_MODEL.animSpeed = g_FieldModelBaseAnimSpeed[THIS_MODEL_ID] / GET_PARAM_U8(2);
    THIS_MODEL.animCurrentFrame = 0;

    model = &MODEL_LIST(g_FieldModelData)[g_FieldModelLoaderData[THIS_MODEL_ID].modelEntryIndex];
    anims = GET_ANIMATIONS(model);
    THIS_MODEL.animLastFrame = anims[g_FieldEntity[THIS_MODEL_ID].activeAnimId].frameCount - 1;
}

// 0xA3/0xAE  ANIME1 waits for the end of playback. ANIME2 continues immediately. Both restore the default loop.
s32 OpcodeFuncAnime(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("anime", 2);
    }

    if (THIS_MODEL_ID == NO_MODEL) {
        PC_INC(3);
        return 0;
    }

    switch (g_FieldModelAnimStatus[THIS_MODEL_ID]) {
    case ANIMSTATUS_DEFAULT_LOOP:
    case ANIMSTATUS_SCRIPTED_LOOP:
    case ANIMSTATUS_HOLD_FRAME:
        StartModelAnimation();
        if (g_FieldCurrentOpcode == OPCODE_ANIME2) {
            g_FieldModelAnimStatus[THIS_MODEL_ID] = ANIMSTATUS_PLAY_ONCE_THEN_RESET;
            PC_INC(3);
            return 0;
        }
        g_FieldModelAnimStatus[THIS_MODEL_ID] = ANIMSTATUS_PLAY_ONCE_SYNC;
        break;
    case ANIMSTATUS_PLAY_ONCE_SYNC_DONE:
        g_FieldModelAnimStatus[THIS_MODEL_ID] = ANIMSTATUS_DEFAULT_LOOP;
        PC_INC(3);
        return 0;
    }
    return 1;
}

// 0xAF/0xBA  ANIM!1 continues immediately. ANIM!2 waits. Both hold the last frame.
s32 OpcodeFuncAnimEx(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("anim!", 2);
    }

    if (THIS_MODEL_ID == NO_MODEL) {
        PC_INC(3);
        return 0;
    }

    switch (g_FieldModelAnimStatus[THIS_MODEL_ID]) {
    case ANIMSTATUS_DEFAULT_LOOP:
    case ANIMSTATUS_SCRIPTED_LOOP:
    case ANIMSTATUS_HOLD_FRAME:
        StartModelAnimation();
        if (g_FieldCurrentOpcode == OPCODE_ANIM_EX1) {
            g_FieldModelAnimStatus[THIS_MODEL_ID] = ANIMSTATUS_PLAY_ONCE_THEN_HOLD;
            PC_INC(3);
            return 0;
        }
        g_FieldModelAnimStatus[THIS_MODEL_ID] = ANIMSTATUS_PLAY_ONCE_SYNC;
        break;
    case ANIMSTATUS_PLAY_ONCE_SYNC_DONE:
        g_FieldModelAnimStatus[THIS_MODEL_ID] = ANIMSTATUS_HOLD_FRAME;
        PC_INC(3);
        return 0;
    }
    return 1;
}

// 0xB0 CANIM1 continues immediately. 0xBB CANIM2 waits. Both divide the frame range by speed.
s32 OpcodeFuncCanim(void) {
    FieldModel* model;
    FieldModelAnimation* anims;
    s16 animationLastFrame;
    s16 requestedLastFrame;
    s16 speed;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("canim", 4);
    }

    if (THIS_MODEL_ID == NO_MODEL) {
        PC_INC(5);
        return 0;
    }

    switch (g_FieldModelAnimStatus[THIS_MODEL_ID]) {
    case ANIMSTATUS_DEFAULT_LOOP:
    case ANIMSTATUS_SCRIPTED_LOOP:
    case ANIMSTATUS_HOLD_FRAME: {
        speed = GET_PARAM_U8(4);
        THIS_MODEL.activeAnimId = GET_PARAM_U8(1);
        THIS_MODEL.animSpeed = g_FieldModelBaseAnimSpeed[THIS_MODEL_ID] / speed;
        THIS_MODEL.animCurrentFrame = (GET_PARAM_U8(2) / speed) << ANIM_FRAME_SHIFT;

        model = &MODEL_LIST(g_FieldModelData)[g_FieldModelLoaderData[THIS_MODEL_ID].modelEntryIndex];
        anims = GET_ANIMATIONS(model);
        animationLastFrame = anims[g_FieldEntity[THIS_MODEL_ID].activeAnimId].frameCount - 1;
        requestedLastFrame = GET_PARAM_U8(3) / speed;
        if (animationLastFrame < requestedLastFrame) {
            THIS_MODEL.animLastFrame = animationLastFrame;
        } else {
            THIS_MODEL.animLastFrame = requestedLastFrame;
        }

        if (g_FieldCurrentOpcode == OPCODE_CANIM1) {
            g_FieldModelAnimStatus[THIS_MODEL_ID] = ANIMSTATUS_PLAY_ONCE_THEN_RESET;
            PC_INC(5);
            return 0;
        }
        g_FieldModelAnimStatus[THIS_MODEL_ID] = ANIMSTATUS_PLAY_ONCE_SYNC;
        break;
    }
    case ANIMSTATUS_PLAY_ONCE_SYNC_DONE:
        g_FieldModelAnimStatus[THIS_MODEL_ID] = ANIMSTATUS_DEFAULT_LOOP;
        PC_INC(5);
        return 0;
    }
    return 1;
}

// 0xB1 CANM!1 and 0xBC CANM!2 hold the last frame after playback. Only CANM!2 waits.
s32 OpcodeFuncCanmEx(void) {
    FieldModel* model;
    FieldModelAnimation* animations;
    s16 animationLastFrame;
    s16 requestedLastFrame;
    s16 speed;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("canm!", 4);
    }

    if (THIS_MODEL_ID == NO_MODEL) {
        PC_INC(5);
        return 0;
    }

    switch (g_FieldModelAnimStatus[THIS_MODEL_ID]) {
    case ANIMSTATUS_DEFAULT_LOOP:
    case ANIMSTATUS_SCRIPTED_LOOP:
    case ANIMSTATUS_HOLD_FRAME: {
        speed = GET_PARAM_U8(4);
        THIS_MODEL.activeAnimId = GET_PARAM_U8(1);
        THIS_MODEL.animSpeed = g_FieldModelBaseAnimSpeed[THIS_MODEL_ID] / speed;
        // Bug: not divided by the speed, unlike the last frame and the first one of CANIM
        THIS_MODEL.animCurrentFrame = GET_PARAM_U8(2) << ANIM_FRAME_SHIFT;

        model = &MODEL_LIST(g_FieldModelData)[g_FieldModelLoaderData[THIS_MODEL_ID].modelEntryIndex];
        animations = GET_ANIMATIONS(model);
        animationLastFrame = animations[g_FieldEntity[THIS_MODEL_ID].activeAnimId].frameCount - 1;
        requestedLastFrame = GET_PARAM_U8(3) / speed;
        if (animationLastFrame < requestedLastFrame) {
            THIS_MODEL.animLastFrame = animationLastFrame;
        } else {
            THIS_MODEL.animLastFrame = requestedLastFrame;
        }

        if (g_FieldCurrentOpcode == OPCODE_CANM_EX1) {
            g_FieldModelAnimStatus[THIS_MODEL_ID] = ANIMSTATUS_PLAY_ONCE_THEN_HOLD;
            PC_INC(5);
            return 0;
        }
        g_FieldModelAnimStatus[THIS_MODEL_ID] = ANIMSTATUS_PLAY_ONCE_SYNC;
        break;
    }
    case ANIMSTATUS_PLAY_ONCE_SYNC_DONE:
        g_FieldModelAnimStatus[THIS_MODEL_ID] = ANIMSTATUS_HOLD_FRAME;
        PC_INC(5);
        return 0;
    }
    return 1;
}

s32 OpcodeFuncAnimw(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("animw", 0);
    }

    if (THIS_MODEL_ID == NO_MODEL) {
        PC_INC(1);
        return 0;
    }

    switch (g_FieldModelAnimStatus[THIS_MODEL_ID]) {
    case ANIMSTATUS_PLAY_ONCE_SYNC:
    case ANIMSTATUS_PLAY_ONCE_THEN_RESET:
    case ANIMSTATUS_PLAY_ONCE_THEN_HOLD:
        return 1;
    case ANIMSTATUS_PLAY_ONCE_SYNC_DONE:
        g_FieldModelAnimStatus[THIS_MODEL_ID] = ANIMSTATUS_DEFAULT_LOOP;
        break;
    }

    PC_INC(1);
    return 0;
}

s32 OpcodeFuncAnimb(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("animb", 0);
    }

    if (THIS_MODEL_ID != NO_MODEL) {
        THIS_MODEL.animLastFrame = THIS_MODEL.animCurrentFrame >> ANIM_FRAME_SHIFT;
        g_FieldModelAnimStatus[THIS_MODEL_ID] = ANIMSTATUS_HOLD_FRAME;
    }
    PC_INC(1);
    return 0;
}

// Movement, facing and model coordinates

// Last frame of the current animation of a model. Needs entryId, model and anims.
#define SET_LAST_FRAME(modelId)                                                                                        \
    entryId = g_FieldModelLoaderData[modelId].modelEntryIndex;                                                         \
    model = &MODEL_LIST(g_FieldModelData)[entryId];                                                                        \
    anims = GET_ANIMATIONS(model);                                                                                     \
    g_FieldEntityPtr[modelId].animLastFrame = anims[g_FieldEntity[modelId].activeAnimId].frameCount - 1

// Starts walking or running: the animation from its first frame, at normal speed.
#define START_ANIM(entity, modelId, animId)                                                                            \
    (entity).activeAnimId = animId;                                                                                    \
    g_FieldEntityPtr[modelId].animSpeed = ANIM_SPEED_ONE;                                                                \
    g_FieldEntityPtr[modelId].animCurrentFrame = 0;                                                                      \
    SET_LAST_FRAME(modelId)

s32 OpcodeFuncMove(void) {
    FieldEntity* entity;
    FieldModel* model;
    FieldModelAnimation* anims;
    s32 entryId;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("move", 5);
    }

    if (THIS_MODEL_ID == NO_MODEL) {
        PC_INC(6);
        return 0;
    }

    THIS_MODEL.actionArg = 0;
    THIS_MODEL.dirLock = 0;
    THIS_MODEL.moveEndX = TO_FIXED(FieldEventReadMemoryS16(1, 2));
    THIS_MODEL.moveEndY = TO_FIXED(FieldEventReadMemoryS16(2, 4));
    entity = &THIS_MODEL;
    if (g_FieldStatePtr->currentFieldScale * 3 < entity->moveSpeed) {
        if (entity->activeAnimId != ANIM_RUN) {
            START_ANIM(*entity, THIS_MODEL_ID, ANIM_RUN);
        }
    } else {
        if (entity->activeAnimId != ANIM_WALK) {
            START_ANIM(*entity, THIS_MODEL_ID, ANIM_WALK);
        }
    }
    g_FieldModelAnimStatus[THIS_MODEL_ID] = ANIMSTATUS_SCRIPTED_LOOP;

    if (THIS_MODEL.scriptedMoveMode == SMODE_WALK) {
        switch (THIS_MODEL.actionState) {
        case ACTION_RUNNING:
            return 1;
        case ACTION_DONE:
            THIS_MODEL.scriptedMoveMode = SMODE_NONE;
            THIS_MODEL.actionState = ACTION_START;
            g_FieldModelAnimStatus[THIS_MODEL_ID] = ANIMSTATUS_DEFAULT_LOOP;
            PC_INC(6);
            return 0;
        }
    }
    THIS_MODEL.scriptedMoveMode = SMODE_WALK;
    THIS_MODEL.actionState = ACTION_START;
    return 1;
}

s32 OpcodeFuncFmove(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("fmove", 5);
    }

    if (THIS_MODEL_ID == NO_MODEL) {
        PC_INC(6);
        return 0;
    }

    THIS_MODEL.actionArg = 0;
    THIS_MODEL.dirLock = 0;
    THIS_MODEL.moveEndX = TO_FIXED(FieldEventReadMemoryS16(1, 2));
    THIS_MODEL.moveEndY = TO_FIXED(FieldEventReadMemoryS16(2, 4));

    if (THIS_MODEL.scriptedMoveMode == SMODE_WALK) {
        switch (THIS_MODEL.actionState) {
        case ACTION_RUNNING:
            return 1;
        case ACTION_DONE:
            THIS_MODEL.scriptedMoveMode = SMODE_NONE;
            THIS_MODEL.actionState = ACTION_START;
            PC_INC(6);
            return 0;
        }
    }
    THIS_MODEL.scriptedMoveMode = SMODE_WALK;
    THIS_MODEL.actionState = ACTION_START;
    return 1;
}

s32 OpcodeFuncCmove(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("cmove", 5);
    }

    if (THIS_MODEL_ID == NO_MODEL) {
        PC_INC(6);
        return 0;
    }

    THIS_MODEL.actionArg = 0;
    THIS_MODEL.dirLock = 1;
    THIS_MODEL.moveEndX = TO_FIXED(FieldEventReadMemoryS16(1, 2));
    THIS_MODEL.moveEndY = TO_FIXED(FieldEventReadMemoryS16(2, 4));

    if (THIS_MODEL.scriptedMoveMode == SMODE_WALK) {
        switch (THIS_MODEL.actionState) {
        case ACTION_RUNNING:
            return 1;
        case ACTION_DONE:
            THIS_MODEL.dirLock = 0;
            THIS_MODEL.scriptedMoveMode = SMODE_NONE;
            THIS_MODEL.actionState = ACTION_START;
            PC_INC(6);
            return 0;
        }
    }
    THIS_MODEL.scriptedMoveMode = SMODE_WALK;
    THIS_MODEL.actionState = ACTION_START;
    return 1;
}

s32 OpcodeFuncFcfix(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("fcfix", 1);
    }

    if (THIS_MODEL_ID != NO_MODEL) {
        THIS_MODEL.dirLock = GET_PARAM_U8(1);
    }
    PC_INC(2);
    return 0;
}

s32 OpcodeFuncJump(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("jump", 8);
    }

    if (THIS_MODEL_ID == NO_MODEL) {
        PC_INC(11);
        return 0;
    }

    if (THIS_MODEL.scriptedMoveMode == SMODE_JUMP) {
        switch (THIS_MODEL.actionState) {
        case ACTION_RUNNING:
            return 1;
        case ACTION_DONE:
            THIS_MODEL.scriptedMoveMode = SMODE_NONE;
            THIS_MODEL.actionState = ACTION_START;
            PC_INC(11);
            return 0;
        }
    }

    THIS_MODEL.scriptedMoveMode = SMODE_JUMP;
    THIS_MODEL.actionState = ACTION_START;
    THIS_MODEL.moveEndX = TO_FIXED(FieldEventReadMemoryS16(1, 3));
    THIS_MODEL.moveEndY = TO_FIXED(FieldEventReadMemoryS16(2, 5));
    THIS_MODEL.moveEndI = FieldEventReadMemoryS16(3, 7);
    THIS_MODEL.moveSteps = FieldEventReadMemoryS16(4, 9);
    return 1;
}

s32 OpcodeFuncLader(void) {
    u8 modelId;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("lader", 8);
    }

    modelId = THIS_MODEL_ID;
    if (modelId == NO_MODEL) {
        PC_INC(15);
        return 0;
    }

    switch (g_FieldEntityPtr[modelId].scriptedMoveMode) {
    case SMODE_LADDER_V:
    case SMODE_LADDER_H:
        switch (g_FieldEntityPtr[modelId].actionState) {
        case ACTION_RUNNING:
            return 1;
        case ACTION_DONE:
            g_FieldEntityPtr[modelId].scriptedMoveMode = SMODE_NONE;
            THIS_MODEL.actionState = ACTION_START;
            PC_INC(15);
            return 0;
        }
        break;
    }

    switch (GET_PARAM_U8(11)) {
    case LADDER_VERTICAL:
        THIS_MODEL.scriptedMoveMode = SMODE_LADDER_V;
        THIS_MODEL.actionArg = 0;
        break;
    case LADDER_VERTICAL_FLIPPED:
        THIS_MODEL.scriptedMoveMode = SMODE_LADDER_V;
        THIS_MODEL.actionArg = 1;
        break;
    case LADDER_HORIZONTAL:
        THIS_MODEL.scriptedMoveMode = SMODE_LADDER_H;
        THIS_MODEL.actionArg = 0;
        break;
    case LADDER_HORIZONTAL_FLIPPED:
        THIS_MODEL.scriptedMoveMode = SMODE_LADDER_H;
        THIS_MODEL.actionArg = 1;
        break;
    }
    THIS_MODEL.actionState = ACTION_START;
    THIS_MODEL.moveEndX = TO_FIXED(FieldEventReadMemoryS16(1, 3));
    THIS_MODEL.moveEndY = TO_FIXED(FieldEventReadMemoryS16(2, 5));
    THIS_MODEL.moveEndZ = TO_FIXED(FieldEventReadMemoryS16(3, 7));
    THIS_MODEL.moveEndI = FieldEventReadMemoryS16(4, 9);
    THIS_MODEL.activeAnimId = GET_PARAM_U8(12);
    THIS_MODEL.animSpeed = g_FieldModelBaseAnimSpeed[THIS_MODEL_ID] / GET_PARAM_U8(14);
    THIS_MODEL.animCurrentFrame = 0;
    {
        FieldModel* entry = &MODEL_LIST(g_FieldModelData)[g_FieldModelLoaderData[THIS_MODEL_ID].modelEntryIndex];
        FieldModelAnimation* anims = GET_ANIMATIONS(entry);
        THIS_MODEL.animLastFrame = anims[g_FieldEntity[THIS_MODEL_ID].activeAnimId].frameCount - 1;
    }
    g_FieldModelAnimStatus[THIS_MODEL_ID] = ANIMSTATUS_DEFAULT_LOOP;
    THIS_MODEL.dir = GET_PARAM_U8(13);
    return 1;
}

static s32 FieldMoveToEntityUpdate(u8 entityId);

s32 OpcodeFuncPmova(void) {
    u8 entityId;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("pmova", 1);
    }
    // Nobody looks for NO_ENTITY, here and in PDIRA, PTURA and PXYZI: g_EntityToModel has no model for it.
    GET_CHAR_ENTITY(entityId, FIELD_PARTY(GET_PARAM_U8(1)));
    return FieldMoveToEntityUpdate(entityId);
}

s32 OpcodeFuncMova(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("mova", 1);
    }
    return FieldMoveToEntityUpdate(GET_PARAM_U8(1));
}

static s32 FieldMoveToEntityUpdate(u8 entityId) {
    FieldModel* model;
    FieldModelAnimation* anims;
    s32 entryId;
    u8 modelId;
    u8 targetModelId;

    if (THIS_MODEL_ID == NO_MODEL || (targetModelId = g_EntityToModel[entityId]) == NO_MODEL) {
        PC_INC(2);
        return 0;
    }

    THIS_MODEL.actionArg = g_FieldEntityPtr[targetModelId].solidRange;
    THIS_MODEL.dirLock = 0;
    THIS_MODEL.moveEndX = ENTITY_MODEL(entityId).posX;
    THIS_MODEL.moveEndY = ENTITY_MODEL(entityId).posY;

    if (THIS_MODEL.scriptedMoveMode == SMODE_WALK) {
        switch (THIS_MODEL.actionState) {
        case ACTION_RUNNING:
            if (g_FieldStatePtr->currentFieldScale * 3 < THIS_MODEL.moveSpeed) {
                if (THIS_MODEL.activeAnimId != ANIM_RUN) {
                    THIS_MODEL.activeAnimId = ANIM_RUN;
                    THIS_MODEL.animSpeed = ANIM_SPEED_ONE;
                    THIS_MODEL.animCurrentFrame = 0;

                    modelId = THIS_MODEL_ID;
                    SET_LAST_FRAME(modelId);
                }
            } else if (THIS_MODEL.activeAnimId != ANIM_WALK) {
                THIS_MODEL.activeAnimId = ANIM_WALK;
                THIS_MODEL.animSpeed = ANIM_SPEED_ONE;
                THIS_MODEL.animCurrentFrame = 0;

                modelId = THIS_MODEL_ID;
                SET_LAST_FRAME(modelId);
            }
            g_FieldModelAnimStatus[THIS_MODEL_ID] = ANIMSTATUS_SCRIPTED_LOOP;
            return 1;
        case ACTION_DONE:
            THIS_MODEL.scriptedMoveMode = SMODE_NONE;
            g_FieldModelAnimStatus[THIS_MODEL_ID] = ANIMSTATUS_DEFAULT_LOOP;
            PC_INC(2);
            return 0;
        }
    }
    THIS_MODEL.scriptedMoveMode = SMODE_WALK;
    THIS_MODEL.actionState = ACTION_START;
    return 1;
}

static s32 FieldEventSetDirByEntityId(s16 entityId);

s32 OpcodeFuncDira(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("dira", 1);
    }
    return FieldEventSetDirByEntityId(GET_PARAM_U8(1));
}

s32 OpcodeFuncPdira(void) {
    u8 entityId;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("pdira", 1);
    }
    GET_CHAR_ENTITY(entityId, FIELD_PARTY(GET_PARAM_U8(1)));
    return FieldEventSetDirByEntityId(entityId);
}

static s32 FieldEventSetDirByEntityId(s16 entityId) {
    VECTOR start;
    VECTOR target;
    s32 distance;

    if (THIS_MODEL_ID == NO_MODEL || g_EntityToModel[entityId] == NO_MODEL) {
        PC_INC(2);
        return 0;
    }
    start.vx = FROM_FIXED(THIS_MODEL.posX);
    start.vy = FROM_FIXED(THIS_MODEL.posY);
    start.vz = FROM_FIXED(THIS_MODEL.posZ);
    target.vx = FROM_FIXED(ENTITY_MODEL(entityId).posX);
    target.vy = FROM_FIXED(ENTITY_MODEL(entityId).posY);
    target.vz = FROM_FIXED(ENTITY_MODEL(entityId).posZ);
    if (start.vx == target.vx && start.vy == target.vy) {
        start.vx++;
    }
    THIS_MODEL.dir = FieldEntityDirByVec(&start, &target, &distance);
    THIS_MODEL.turnType = OMODE_INSTANT;
    THIS_MODEL.turnStep = 0;
    PC_INC(2);
    return 1;
}

static s32 FieldEntityTurnToEntity(s16 entityId);

s32 OpcodeFuncTura(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("tura", 3);
    }
    return FieldEntityTurnToEntity(GET_PARAM_U8(1));
}

s32 OpcodeFuncPtura(void) {
    u8 entityId;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("ptura", 3);
    }
    GET_CHAR_ENTITY(entityId, FIELD_PARTY(GET_PARAM_U8(1)));
    return FieldEntityTurnToEntity(entityId);
}

static s32 FieldEntityTurnToEntity(s16 entityId) {
    VECTOR start;
    VECTOR target;
    s32 distance;
    s16 diff;
    s16 magnitude;
    s16 end;
    s16 begin;

    if (THIS_MODEL_ID == NO_MODEL || g_EntityToModel[entityId] == NO_MODEL) {
        PC_INC(4);
        return 0;
    }
    if (THIS_MODEL.turnType == OMODE_DONE) {
        THIS_MODEL.turnType = OMODE_INSTANT;
        THIS_MODEL.turnStep = 0;
        THIS_MODEL.turnSteps = 0;
        PC_INC(4);
        return 0;
    }
    // Bug, also in TURN and TURNR: TurnStep is not set back, so a turn that replaces an unfinished one starts in the
    // middle
    if (THIS_MODEL.turnStep == 0 || THIS_MODEL.turnType != OMODE_SMOOTH || THIS_MODEL.turnSteps != GET_PARAM_U8(2)) {
        THIS_MODEL.turnStart = THIS_MODEL.dir;
        THIS_MODEL.turnType = OMODE_SMOOTH;
        THIS_MODEL.turnSteps = GET_PARAM_U8(2);
        start.vx = FROM_FIXED(THIS_MODEL.posX);
        start.vy = FROM_FIXED(THIS_MODEL.posY);
        start.vz = FROM_FIXED(THIS_MODEL.posZ);
        target.vx = FROM_FIXED(ENTITY_MODEL(entityId).posX);
        target.vy = FROM_FIXED(ENTITY_MODEL(entityId).posY);
        target.vz = FROM_FIXED(ENTITY_MODEL(entityId).posZ);
        if (start.vx == target.vx && start.vy == target.vy) {
            start.vx++;
        }
        THIS_MODEL.turnEnd = FieldEntityDirByVec(&start, &target, &distance);
        switch (GET_PARAM_U8(3)) {
        case TURN_SHORTEST:
            end = THIS_MODEL.turnEnd;
            begin = THIS_MODEL.turnStart;
            diff = end - begin;
            magnitude = diff;
            if (diff < 0) {
                magnitude = ~diff + 1; // "-diff" does not match, here and in the other turns
            }
            if (magnitude > FULL_TURN / 2) {
                if (end > begin) {
                    THIS_MODEL.turnEnd = end - FULL_TURN;
                } else {
                    THIS_MODEL.turnEnd = end + FULL_TURN;
                }
            }
            break;
        case TURN_LEFT:
            if (THIS_MODEL.dir < THIS_MODEL.turnEnd) {
                THIS_MODEL.turnEnd -= FULL_TURN;
            }
            break;
        case TURN_RIGHT:
            if (THIS_MODEL.turnEnd < THIS_MODEL.dir) {
                THIS_MODEL.turnEnd += FULL_TURN;
            }
            break;
        }
    }
    return 1;
}

s32 OpcodeFuncOfst(void) {
    if (THIS_MODEL_ID != NO_MODEL) {
        if (g_DebugLevel & DEBUG_ANY) {
            switch (GET_PARAM_U8(3)) {
            case OMODE_INSTANT:
                DebugPrintOpcode("ofstd", 5);
                break;
            case OMODE_LINEAR:
                DebugPrintOpcode("ofstl", 5);
                break;
            case OMODE_SMOOTH:
                DebugPrintOpcode("ofstc", 5);
                break;
            }
        }

        THIS_MODEL.offsetStep = 0;
        THIS_MODEL.offsetSteps = FieldEventReadMemoryS16(4, 10);
        THIS_MODEL.offsetEndX = FieldEventReadMemoryS16(1, 4);
        THIS_MODEL.offsetEndY = FieldEventReadMemoryS16(2, 6);
        THIS_MODEL.offsetEndZ = FieldEventReadMemoryS16(3, 8);

        if (THIS_MODEL.offsetType = GET_PARAM_U8(3)) {
            THIS_MODEL.offsetStartX = THIS_MODEL.offsetX;
            THIS_MODEL.offsetStartY = THIS_MODEL.offsetY;
            THIS_MODEL.offsetStartZ = THIS_MODEL.offsetZ;
        } else {
            THIS_MODEL.offsetX = THIS_MODEL.offsetEndX;
            THIS_MODEL.offsetY = THIS_MODEL.offsetEndY;
            THIS_MODEL.offsetZ = THIS_MODEL.offsetEndZ;
        }
    }
    PC_INC(12);
    return 0;
}

s32 OpcodeFuncOfstw(void) {
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("ofstw", 0);
    }
    if (THIS_MODEL_ID == NO_MODEL) {
        PC_INC(1);
        return 0;
    }
    if (THIS_MODEL.offsetType == OMODE_INSTANT || THIS_MODEL.offsetType == OMODE_DONE) {
        THIS_MODEL.offsetType = OMODE_INSTANT;
        THIS_MODEL.offsetStep = 0;
        THIS_MODEL.offsetSteps = 0;
        PC_INC(1);
        return 0;
    }
    return 1;
}

s32 OpcodeFuncTurnw(void) {
    if (THIS_MODEL_ID == NO_MODEL) {
        PC_INC(1);
        return 0;
    }
    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("turnw", 0);
    }

    switch (THIS_MODEL.turnType) {
    case OMODE_INSTANT:
        PC_INC(1);
        return 0;
    case OMODE_DONE:
        THIS_MODEL.turnType = OMODE_INSTANT;
        THIS_MODEL.turnStep = 0;
        THIS_MODEL.turnSteps = 0;
        PC_INC(1);
        return 0;
    default:
        return 1;
    }
}

s32 OpcodeFuncTurn(void) {
    s16 end;

    if (THIS_MODEL_ID != NO_MODEL) {
        if (g_DebugLevel & DEBUG_ANY) {
            switch (GET_PARAM_U8(5)) {
            case OMODE_LINEAR:
                DebugPrintOpcode("turn", 5);
                break;
            case OMODE_SMOOTH:
                DebugPrintOpcode("turnc", 5);
                break;
            }
        }
        if (THIS_MODEL.turnType == OMODE_DONE) {
            THIS_MODEL.turnType = OMODE_INSTANT;
            THIS_MODEL.turnStep = 0;
            THIS_MODEL.turnSteps = 0;
            PC_INC(6);
            return 0;
        }
        end = FieldEventReadMemoryS16(2, 2);
        if (THIS_MODEL.turnStep != 0 && end == THIS_MODEL.turnEnd && THIS_MODEL.turnType == GET_PARAM_U8(5) &&
            THIS_MODEL.turnSteps == GET_PARAM_U8(4)) {
            return 1;
        }
        THIS_MODEL.turnStart = THIS_MODEL.dir;
        THIS_MODEL.turnType = GET_PARAM_U8(5);
        THIS_MODEL.turnSteps = GET_PARAM_U8(4);
        THIS_MODEL.turnEnd = end;
    } else {
        PC_INC(6);
        return 0;
    }
    return 1;
}

s32 OpcodeFuncTurnr(void) {
    s16 diff;

    if (THIS_MODEL_ID != NO_MODEL) {
        if (g_DebugLevel & DEBUG_ANY) {
            switch (GET_PARAM_U8(5)) {
            case OMODE_LINEAR:
                if (GET_PARAM_U8(3)) {
                    DebugPrintOpcode("turnl", 5);
                } else {
                    DebugPrintOpcode("turnr", 5);
                }
                break;
            case OMODE_SMOOTH:
                if (GET_PARAM_U8(3)) {
                    DebugPrintOpcode("trnlc", 5);
                } else {
                    DebugPrintOpcode("trnrc", 5);
                }
                break;
            }
        }

        if (THIS_MODEL.turnType == OMODE_DONE) {
            THIS_MODEL.turnType = OMODE_INSTANT;
            THIS_MODEL.turnStep = 0;
            THIS_MODEL.turnSteps = 0;
            PC_INC(6);
            return 0;
        }
        if (THIS_MODEL.turnStep == 0 || THIS_MODEL.turnType != GET_PARAM_U8(5) ||
            THIS_MODEL.turnSteps != GET_PARAM_U8(4)) {
            THIS_MODEL.turnStart = THIS_MODEL.dir;
            THIS_MODEL.turnType = GET_PARAM_U8(5);
            THIS_MODEL.turnSteps = GET_PARAM_U8(4);
            THIS_MODEL.turnEnd = FieldEventReadMemoryU8(2, 2);
            switch (GET_PARAM_U8(3)) {
            case TURN_SHORTEST:
                diff = THIS_MODEL.turnEnd - THIS_MODEL.turnStart;
                if (diff < 0) {
                    diff = ~diff + 1;
                }
                if (diff > FULL_TURN / 2) {
                    if (THIS_MODEL.turnEnd > THIS_MODEL.turnStart) {
                        THIS_MODEL.turnEnd -= FULL_TURN;
                        return 1;
                    }
                    THIS_MODEL.turnEnd += FULL_TURN;
                }
                break;
            case TURN_LEFT:
                if (THIS_MODEL.dir < THIS_MODEL.turnEnd) {
                    THIS_MODEL.turnEnd -= FULL_TURN;
                }
                break;
            case TURN_RIGHT:
                if (THIS_MODEL.turnEnd < THIS_MODEL.dir) {
                    THIS_MODEL.turnEnd += FULL_TURN;
                }
                break;
            }
        }
    } else {
        PC_INC(6);
        return 0;
    }
    return 1;
}

s32 OpcodeFuncDir(void) {
    if (THIS_MODEL_ID != NO_MODEL) {
        if (g_DebugLevel & DEBUG_ANY) {
            DebugPrintOpcode("dir", 2);
        }
        THIS_MODEL.dir = FieldEventReadMemoryU8(2, 2);
        THIS_MODEL.turnType = OMODE_INSTANT;
        THIS_MODEL.turnStep = 0;
        PC_INC(3);
        return 1;
    }
    PC_INC(3);
    return 0;
}

s32 OpcodeFuncSlidr(void) {
    if (THIS_MODEL_ID != NO_MODEL) {
        if (g_DebugLevel & DEBUG_ANY) {
            DebugPrintOpcode("slidR", 2);
        }
        THIS_MODEL.solidRange = FieldEventReadMemoryU8(2, 2) * g_FieldStatePtr->currentFieldScale / FIELD_SCALE_ONE;
    }
    PC_INC(3);
    return 0;
}

s32 OpcodeFuncSldr2(void) {
    if (THIS_MODEL_ID != NO_MODEL) {
        if (g_DebugLevel & DEBUG_ANY) {
            DebugPrintOpcode("sldR2", 3);
        }
        THIS_MODEL.solidRange = FieldEventReadMemoryS16(2, 2) * g_FieldStatePtr->currentFieldScale / FIELD_SCALE_ONE;
    }
    PC_INC(4);
    return 0;
}

s32 OpcodeFuncTalkr(void) {
    if (THIS_MODEL_ID != NO_MODEL) {
        if (g_DebugLevel & DEBUG_ANY) {
            DebugPrintOpcode("talkR", 2);
        }
        THIS_MODEL.talkRange = FieldEventReadMemoryU8(2, 2) * g_FieldStatePtr->currentFieldScale / FIELD_SCALE_ONE;
    }
    PC_INC(3);
    return 0;
}

s32 OpcodeFuncTlkr2(void) {
    if (THIS_MODEL_ID != NO_MODEL) {
        if (g_DebugLevel & DEBUG_ANY) {
            DebugPrintOpcode("tlkR2", 3);
        }
        THIS_MODEL.talkRange = FieldEventReadMemoryS16(2, 2) * g_FieldStatePtr->currentFieldScale / FIELD_SCALE_ONE;
    }
    PC_INC(4);
    return 0;
}

s32 OpcodeFuncMsped(void) {
    if (THIS_MODEL_ID != NO_MODEL) {
        if (g_DebugLevel & DEBUG_ANY) {
            DebugPrintOpcode("msped", 3);
        }
        THIS_MODEL.moveSpeed = FieldEventReadMemoryS16(2, 2) * g_FieldStatePtr->currentFieldScale / FIELD_SCALE_ONE;
    }
    PC_INC(4);
    return 0;
}

s32 OpcodeFuncAsped(void) {
    s16 speed;
    u8 modelId;

    if (THIS_MODEL_ID != NO_MODEL) {
        if (g_DebugLevel & DEBUG_ANY) {
            DebugPrintOpcode("asped", 3);
        }
        speed = FieldEventReadMemoryS16(2, 2);
        modelId = THIS_MODEL_ID;
        g_FieldEntityPtr[modelId].animSpeed = speed;
        g_FieldModelBaseAnimSpeed[modelId] = speed;
    }
    PC_INC(4);
    return 0;
}

s32 OpcodeFuncGtdir(void) {
    u8 entityId = GET_PARAM_U8(2);

    if (g_EntityToModel[entityId] != NO_MODEL) {
        if (g_DebugLevel & DEBUG_ANY) {
            DebugPrintOpcode("gtdir", 3);
        }
        FieldEventWriteMemoryU8(2, 3, ENTITY_MODEL(entityId).dir);
    }
    PC_INC(4);
    return 0;
}

s32 OpcodeFuncPgtdr(void) {
    u8 partyId = GET_PARAM_U8(2);
    u8 charId;
    u8 entityId;

    if (partyId < NUM_PARTY) {
        charId = FIELD_PARTY(partyId);
        if (charId != CHAR_EMPTY) {
            entityId = g_CharIdToEntity[charId];
            if (entityId != NO_ENTITY && g_EntityToModel[entityId] != NO_MODEL) {
                if (g_DebugLevel & DEBUG_ANY) {
                    DebugPrintOpcode("pgtdr", 3);
                }
                FieldEventWriteMemoryU8(2, 3, ENTITY_MODEL(entityId).dir);
            }
        }
    }
    PC_INC(4);
    return 0;
}

s32 OpcodeFuncGetai(void) {
    u8 entityId = GET_PARAM_U8(2);

    if (g_EntityToModel[entityId] != NO_MODEL) {
        if (g_DebugLevel & DEBUG_ANY) {
            DebugPrintOpcode("getai", 3);
        }
        FieldEventWriteMemoryS16(2, 3, ENTITY_MODEL(entityId).posI);
    }
    PC_INC(4);
    return 0;
}

s32 OpcodeFuncGetaxy(void) {
    u8 entityId = GET_PARAM_U8(2);

    if (g_EntityToModel[entityId] != NO_MODEL) {
        if (g_DebugLevel & DEBUG_ANY) {
            DebugPrintOpcode("getaxy", 4);
        }
        FieldEventWriteMemoryS16(1, 3, FIXED_TO_S16(ENTITY_MODEL(entityId).posX));
        FieldEventWriteMemoryS16(2, 4, FIXED_TO_S16(ENTITY_MODEL(entityId).posY));
    }
    PC_INC(5);
    return 0;
}

s32 OpcodeFuncAxyzi(void) {
    u8 entityId = GET_PARAM_U8(3);

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("axyzi", 7);
    }
    if (g_EntityToModel[entityId] != NO_MODEL) {
        FieldEventWriteMemoryS16(1, 4, FIXED_TO_S16(ENTITY_MODEL(entityId).posX));
        FieldEventWriteMemoryS16(2, 5, FIXED_TO_S16(ENTITY_MODEL(entityId).posY));
        FieldEventWriteMemoryS16(3, 6, FIXED_TO_S16(ENTITY_MODEL(entityId).posZ));
        FieldEventWriteMemoryS16(4, 7, ENTITY_MODEL(entityId).posI);
    }
    PC_INC(8);
    return 0;
}

s32 OpcodeFuncPxyzi(void) {
    u8 partyId = GET_PARAM_U8(3);
    u8 charId;
    u8 entityId;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("pxyzi", 7);
    }
    if (partyId < NUM_PARTY) {
        charId = FIELD_PARTY(partyId);
        if (charId < NUM_CHARACTERS) {
            entityId = g_CharIdToEntity[charId];
            if (g_EntityToModel[entityId] != NO_MODEL) {
                FieldEventWriteMemoryS16(1, 4, FIXED_TO_S16(ENTITY_MODEL(entityId).posX));
                FieldEventWriteMemoryS16(2, 5, FIXED_TO_S16(ENTITY_MODEL(entityId).posY));
                FieldEventWriteMemoryS16(3, 6, FIXED_TO_S16(ENTITY_MODEL(entityId).posZ));
                FieldEventWriteMemoryS16(4, 7, ENTITY_MODEL(entityId).posI);
            }
        }
    }
    PC_INC(8);
    return 0;
}

// 0xA4  VISI shows the model only for a value of 1.
s32 OpcodeFuncVisi(void) {
    u8 modelId;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("visi", 1);
    }
    modelId = THIS_MODEL_ID;
    if (modelId != NO_MODEL) {
        g_FieldEntityPtr[modelId].visible = GET_PARAM_U8(1);
    }
    PC_INC(2);
    return 0;
}

// 0x7E  TLKON enables conversation only for a value of 0.
s32 OpcodeFuncTlkon(void) {
    u8 modelId;

    if (g_DebugLevel & DEBUG_ANY) {
        DebugPrintOpcode("tlkon", 1);
    }
    modelId = THIS_MODEL_ID;
    if (modelId != NO_MODEL) {
        g_FieldEntityPtr[modelId].talkOff = GET_PARAM_U8(1);
    }
    PC_INC(2);
    return 0;
}

s32 OpcodeFuncXyzi(void) {
    if (THIS_MODEL_ID != NO_MODEL) {
        if (g_DebugLevel & DEBUG_ANY) {
            DebugPrintOpcode("xyzi", 8);
        }
        THIS_MODEL.posX = TO_FIXED(FieldEventReadMemoryS16(1, 3));
        THIS_MODEL.posY = TO_FIXED(FieldEventReadMemoryS16(2, 5));
        THIS_MODEL.posZ = TO_FIXED(FieldEventReadMemoryS16(3, 7));
        THIS_MODEL.posI = FieldEventReadMemoryS16(4, 9);
    }
    PC_INC(11);
    return 1;
}

s32 OpcodeFuncXyz(void) {
    if (THIS_MODEL_ID != NO_MODEL) {
        if (g_DebugLevel & DEBUG_ANY) {
            DebugPrintOpcode("xyz", 8);
        }
        THIS_MODEL.posX = TO_FIXED(FieldEventReadMemoryS16(1, 3));
        THIS_MODEL.posY = TO_FIXED(FieldEventReadMemoryS16(2, 5));
        THIS_MODEL.posZ = TO_FIXED(FieldEventReadMemoryS16(3, 7));
    }
    PC_INC(9);
    return 1;
}

s32 OpcodeFuncXyi(void) {
    if (THIS_MODEL_ID != NO_MODEL) {
        if (g_DebugLevel & DEBUG_ANY) {
            DebugPrintOpcode("xyi", 8);
        }
        THIS_MODEL.posX = TO_FIXED(FieldEventReadMemoryS16(1, 3));
        THIS_MODEL.posY = TO_FIXED(FieldEventReadMemoryS16(2, 5));
        THIS_MODEL.posI = FieldEventReadMemoryS16(3, 7);
    }
    PC_INC(9);
    return 1;
}
