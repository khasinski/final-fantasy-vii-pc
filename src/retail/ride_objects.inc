// The free places in the list of objects. Included by jet/jet_object.c and highway/highway_object.c, see ride.h.

// Free an object and its node.
inline void RideObjectFree(RIDE_OBJECT* object) {
    if (object->index != -1) {
        g_RideObjectCount--;
        RideNodeFree(object->node);
        RideObjectIndexFree(object->index);
        object->index = -1;
        object->active = 0;
    }
}

s16 RideObjectIndexAlloc(void) {
    s16 index;

    index = g_RideNextFreeObject;
    g_RideNextFreeObject = g_RideObjectFreeList[index];

    return index;
}

void RideObjectIndexFree(s16 index) {
    g_RideObjectFreeList[index] = g_RideNextFreeObject;
    g_RideNextFreeObject = index;
}
