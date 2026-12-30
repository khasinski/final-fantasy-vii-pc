// Included by jet/jet_object.c and highway/highway_camera.c, see ride.h.
// RIDE_PATH_X takes X as it is in the file in JET and turns it round in HIGHWAY.

// The place on a path at a position, a 16.16 number of points. Y and Z are turned round unless keepYZ is set.
void RidePathSample(u32 pathPosition, SVECTOR* path, VECTOR* position, u8 keepYZ) {
    SVECTOR seg[2];
    VECTOR delta;
    s32 idx;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 frac;

    idx = pathPosition >> 16;
    frac = pathPosition & 0xFFFF;
    seg[0].vx = path[idx].vx;
    seg[0].vy = path[idx].vy;
    seg[0].vz = path[idx].vz;
    seg[1].vx = path[idx + 1].vx;
    seg[1].vy = path[idx + 1].vy;
    seg[1].vz = path[idx + 1].vz;
    dx = seg[1].vx - seg[0].vx;
    dy = seg[1].vy - seg[0].vy;
    dz = seg[1].vz - seg[0].vz;
    delta.vx = dx;
    delta.vy = dy;
    delta.vz = dz;
    delta.vx = delta.vx * frac;
    delta.vy = delta.vy * frac;
    delta.vz = delta.vz * frac;
    delta.vx = delta.vx >> 16;
    delta.vy = delta.vy >> 16;
    delta.vz = delta.vz >> 16;
    if (!keepYZ) {
        position->vx = RIDE_PATH_X(path[idx].vx, delta.vx);
        position->vy = -path[idx].vy - delta.vy;
        position->vz = -path[idx].vz - delta.vz;
    } else {
        position->vx = RIDE_PATH_X(path[idx].vx, delta.vx);
        position->vy = path[idx].vy + delta.vy;
        position->vz = path[idx].vz + delta.vz;
    }
}
