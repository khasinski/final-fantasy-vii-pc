// Links an object to its parent and puts it at the origin of the parent, not turned and not scaled
static void EndingObjInit(EndingObj* parent, EndingObj* child) {
    // BUG: writes to address 4 for an object without a parent
    parent->child = child;
    child->parent = parent;
    child->scale.pad = 0x1000;
    child->scale.vz = 0x1000;
    child->scale.vy = 0x1000;
    child->scale.vx = 0x1000;
    child->pos.pad = 0;
    child->pos.vz = 0;
    child->pos.vy = 0;
    child->pos.vx = 0;
    child->rot.pad = 0;
    child->rot.vz = 0;
    child->rot.vy = 0;
    child->rot.vx = 0;
}

// Unused in the original.
static void EndingSetViewMatrix(MATRIX* m, SVECTOR* pos, SVECTOR* rot) {
    VECTOR unused; // Only the size of the stack frame shows it.

    RotMatrix(rot, m);
    gte_SetRotMatrix(m);
    gte_ldv0(pos);
    gte_rtv0();
    gte_stlvnl(m->t);
    m->t[0] = -m->t[0];
    m->t[1] = -m->t[1];
    m->t[2] = -m->t[2];
}

static void EndingLookAt(MATRIX* m, SVECTOR* eye, SVECTOR* target, VECTOR* up) {
    VECTOR d;
    VECTOR x;
    VECTOR y;
    VECTOR z;

    d.vx = target->vx - eye->vx;
    d.vy = target->vy - eye->vy;
    d.vz = target->vz - eye->vz;
    VectorNormal(&d, &z);

    if (z.vz == up->vz) {
        z.vz++;
    }

    gte_ldopv1(&z);
    gte_ldopv2(up);
    gte_op12();
    gte_stlvnl(&d);
    VectorNormal(&d, &x);

    gte_ldopv1(&z);
    gte_ldopv2(&x);
    gte_op12();
    gte_stlvnl(&d);
    VectorNormal(&d, &y);

    m->m[0][0] = x.vx;
    m->m[0][1] = x.vy;
    m->m[0][2] = x.vz;
    m->m[1][0] = y.vx;
    m->m[1][1] = y.vy;
    m->m[1][2] = y.vz;
    m->m[2][0] = z.vx;
    m->m[2][1] = z.vy;
    m->m[2][2] = z.vz;

    gte_SetRotMatrix(m);
    gte_ldv0(eye);
    gte_rtv0();
    gte_stlvnl(m->t);
    m->t[0] = -m->t[0];
    m->t[1] = -m->t[1];
    m->t[2] = -m->t[2];
}

// Unused in the original.
static void EndingLookAtNoNegate(MATRIX* m, SVECTOR* eye, SVECTOR* target, VECTOR* up) {
    VECTOR d;
    VECTOR x;
    VECTOR y;
    VECTOR z;

    d.vx = target->vx - eye->vx;
    d.vy = target->vy - eye->vy;
    d.vz = target->vz - eye->vz;
    VectorNormal(&d, &z);

    if (z.vz == up->vz) {
        z.vz++;
    }

    gte_ldopv1(&z);
    gte_ldopv2(up);
    gte_op12();
    gte_stlvnl(&d);
    VectorNormal(&d, &x);

    gte_ldopv1(&z);
    gte_ldopv2(&x);
    gte_op12();
    gte_stlvnl(&d);
    VectorNormal(&d, &y);

    m->m[0][0] = x.vx;
    m->m[0][1] = x.vy;
    m->m[0][2] = x.vz;
    m->m[1][0] = y.vx;
    m->m[1][1] = y.vy;
    m->m[1][2] = y.vz;
    m->m[2][0] = z.vx;
    m->m[2][1] = z.vy;
    m->m[2][2] = z.vz;

    gte_SetRotMatrix(m);
    gte_ldv0(eye);
    gte_rtv0();
    gte_stlvnl(m->t);
}

// Unused in the original.
static s32 EndingObjUpdateMatrix(EndingObj* obj) {
    s32 flag;

    RotMatrix(&obj->rot, &obj->mtx);
    obj->mtx.t[0] = obj->pos.vx;
    obj->mtx.t[1] = obj->pos.vy;
    obj->mtx.t[2] = obj->pos.vz;
    ScaleMatrix(&obj->mtx, &obj->scale);
    MulMatrix2(&obj->parent->mtx, &obj->mtx);
    SetRotMatrix(&obj->parent->mtx);
    SetTransMatrix(&obj->parent->mtx);
    RotTrans(&obj->pos, (VECTOR*)obj->mtx.t, &flag);

    return flag;
}

static s32 EndingObjUpdateMatrixYXZ(EndingObj* obj) {
    s32 flag;

    RotMatrixYXZ(&obj->rot, &obj->mtx);
    obj->mtx.t[0] = obj->pos.vx;
    obj->mtx.t[1] = obj->pos.vy;
    obj->mtx.t[2] = obj->pos.vz;
    ScaleMatrix(&obj->mtx, &obj->scale);
    MulMatrix2(&obj->parent->mtx, &obj->mtx);
    SetRotMatrix(&obj->parent->mtx);
    SetTransMatrix(&obj->parent->mtx);
    RotTrans(&obj->pos, (VECTOR*)obj->mtx.t, &flag);

    return flag;
}

// Writes to `out` the 20.12 step from `obj` toward `target` at `speed`. Returns 1 on the last step (-2 to 1
// units on each axis). Unused in the original.
static s32 EndingObjStepToward(EndingObj* obj, VECTOR* target, VECTOR* out, s32 speed) {
    VECTOR d;

    d.vx = target->vx - obj->pos.vx;
    d.vy = target->vy - obj->pos.vy;
    d.vz = target->vz - obj->pos.vz;

    VectorNormal(&d, out);

    if ((u32)(d.vx + 2) < 4 && (u32)(d.vy + 2) < 4 && (u32)(d.vz + 2) < 4) {
        out->vx = d.vx << 12;
        out->vy = d.vy << 12;
        out->vz = d.vz << 12;

        return 1;
    }

    if (speed == 0x1000) {
        return 0;
    }

    out->vx = (out->vx * speed) / 4096;
    out->vy = (out->vy * speed) / 4096;
    out->vz = (out->vz * speed) / 4096;

    return 0;
}
