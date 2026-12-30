// Included by the files that draw a broken model, behind their AddShardsFT3 and AddShardsFT4. SHARDS_WORK is the type
// of their work area.
void* MagicAddShards(SHARDS_WORK* work, s32 frame) {
    u8* pool = MODEL_POOL(work->model);
    void* list = pool + *work->model;

    work->tpage = *(u32*)list & 0xFFFF0000;
    work->faces = 0;
    SetSpadStack(SPAD_STACK);
    list = AddShardsFT3(work, pool, list, frame);
    AddShardsFT4(work, pool, list, frame);
    ResetSpadStack();
    return work->prim;
}
