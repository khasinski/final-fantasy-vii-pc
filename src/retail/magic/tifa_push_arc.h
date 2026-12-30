// The body of a function that the overlay holds twice; tifa_arc_trail.c defines PUSH_ARC, its name.

// Adds a point to a trail. After a large turn about the center, points on the arc from the last one come before it.
void PUSH_ARC(MagicTrail* trail, SVECTOR* points, SVECTOR* to, SVECTOR* center, s32 angleStep) {
    SVECTOR unused[3]; // the original reserves this space
    VECTOR from;
    VECTOR end;
    VECTOR axis;
    VECTOR arm;
    MATRIX matrix;
    s32 i;
    s32 count;
    s32 radius;
    s32 endRadius;
    s32 radiusStep;
    SVECTOR* last;

    if (trail->count != 0) {
        last = trail->points[trail->last];
        from.vx = last->vx - center->vx;
        from.vy = last->vy - center->vy;
        from.vz = last->vz - center->vz;
        radius = VectorNormal(&from, &from);
        radius = SquareRoot0(radius);
        end.vx = to->vx - center->vx;
        end.vy = to->vy - center->vy;
        end.vz = to->vz - center->vz;
        endRadius = VectorNormal(&end, &end);
        endRadius = SquareRoot0(endRadius);
        count = MagicGetRotationAxis(&from, &end, &axis) / angleStep;
        if (count >= 2) {
            if (count >= 4) {
                count--;
            }
            radiusStep = (endRadius - radius) / count;
            for (i = 1; i < count; i++) {
                MagicRotateAboutAxis(i * angleStep, &matrix, &axis);
                ApplyMatrixLV(&matrix, &from, &arm);
                radius += radiusStep;
                points[trail->write].vx = ((radius * arm.vx) >> 12) + center->vx;
                points[trail->write].vy = ((radius * arm.vy) >> 12) + center->vy;
                points[trail->write].vz = ((radius * arm.vz) >> 12) + center->vz;
                MagicTrailPush(trail, &points[trail->write]);
            }
        }
    }
    points[trail->write] = *to;
    MagicTrailPush(trail, &points[trail->write]);
}
