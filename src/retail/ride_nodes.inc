// The nodes of the scene, models with their places. Included by jet/jet_node.c and highway/highway_node.c, see ride.h.

RideNode g_RideNodeListHeads[RIDE_NODE_DEPTHS];
RideNode g_RideNodeListTails[RIDE_NODE_DEPTHS];
RideNode g_RideNodePool[RIDE_NODES];
s16 g_RideNodeFreeList[RIDE_NODES];
s16 g_RideNextFreeNode;
RideNode g_RideRootNode;

void RideNodesInit(void) {
    s32 i;

    RideNodeInit(&g_RideRootNode, 0);
    g_RideRootNode.depth = 0;
    g_RideNextFreeNode = 0;
    for (i = 0; i < LEN(g_RideNodeFreeList); i++) {
        g_RideNodeFreeList[i] = i + 1;
    }
    for (i = 0; i < LEN(g_RideNodeListHeads); i++) {
        g_RideNodeListHeads[i].prev = NULL;
        g_RideNodeListHeads[i].next = &g_RideNodeListTails[i];
        g_RideNodeListTails[i].prev = &g_RideNodeListHeads[i];
        g_RideNodeListTails[i].next = NULL;
    }
}

void RideNodeInit(RideNode* node, s16 index) {
    node->m.m[0][0] = 0x1000;
    node->m.m[1][1] = 0x1000;
    node->m.m[2][2] = 0x1000;
    node->m.t[0] = 0;
    node->m.t[1] = 0;
    node->m.t[2] = 0;
    node->m.m[0][1] = 0;
    node->m.m[0][2] = 0;
    node->m.m[1][0] = 0;
    node->m.m[1][2] = 0;
    node->m.m[2][0] = 0;
    node->m.m[2][1] = 0;
    node->parent = &g_RideRootNode;
    node->index = index;
    node->prev = NULL;
    node->next = NULL;
}

// The callers pass 0, 0 and 1 for the unused parameters.
RideNode* RideNodeAlloc(s16 modelId, s32 unused1, s32 unused2, s32 unused3, RideNode* parent, s32 x, s32 y, s32 z,
                        s16 rotX, s16 rotY, s16 rotZ) {
    SVECTOR rot;
    RideNode* node;
    s16 index;

    index = RideNodeIndexAlloc();
    node = &g_RideNodePool[index];
    RideNodeLink(node, parent);
    node->model = g_RideModelTable[modelId];
    // The two games store these in a different order: with the options of either game the other order does not match.
#ifdef RIDE_HIGHWAY
    node->index = index;
    node->modelId = modelId;
#else
    node->modelId = modelId;
    node->index = index;
#endif
    setVector(&rot, rotX, rotY, rotZ);
    RotMatrix(&rot, &node->m);
    node->m.t[0] = x;
    node->m.t[1] = y;
    node->m.t[2] = z;
    return node;
}

#ifdef RIDE_HIGHWAY
// Nothing calls it.
void RideNodeSetTransform(RideNode* node, SVECTOR* rot, VECTOR* pos) {
    RotMatrixYXZ(rot, &node->m);
    node->m.t[0] = pos->vx;
    node->m.t[1] = pos->vy;
    node->m.t[2] = pos->vz;
}

// Like RideNodeAlloc, but with a VECTOR position and YXZ rotation.
RideNode* RideNodeAllocYXZ(s16 modelId, RideNode* parent, VECTOR* pos, SVECTOR* rot) {
    SVECTOR nodeRot; // Not used, but the frame has its room: RideNodeAlloc builds its rotation here.
    RideNode* node;
    s16 index;

    index = RideNodeIndexAlloc();
    node = &g_RideNodePool[index];
    RideNodeLink(node, parent);
    node->model = g_RideModelTable[modelId];
    node->modelId = modelId;
    node->index = index;
    RotMatrixYXZ(rot, &node->m);
    node->m.t[0] = pos->vx;
    node->m.t[1] = pos->vy;
    node->m.t[2] = pos->vz;
    return node;
}
#endif

void RideNodeFree(RideNode* node) {
    RideNodeUnlink(node);
    RideNodeIndexFree(node->index);
}

s16 RideNodeIndexAlloc(void) {
    s16 index;

    index = g_RideNextFreeNode;
    g_RideNextFreeNode = g_RideNodeFreeList[index];

    return index;
}

void RideNodeIndexFree(s16 index) {
    g_RideNodeFreeList[index] = g_RideNextFreeNode;
    g_RideNextFreeNode = index;
}

void RideNodeLink(RideNode* node, RideNode* parent) {
    s16 depth;

    node->parent = parent;
    depth = parent->depth + 1;
    node->depth = depth;
    node->prev = g_RideNodeListTails[depth].prev;
    node->next = node->prev->next;
    g_RideNodeListTails[depth].prev->next = node;
    g_RideNodeListTails[depth].prev = node;
}

void RideNodeUnlink(RideNode* node) {
    node->prev->next = node->next;
    node->next->prev = node->prev;
}
