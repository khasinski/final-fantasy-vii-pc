// The body of the two functions of sldfang_ribbon.c, which defines what differs between them:
// RIBBON_FUNCTION, RIBBON_LOOK (of g_MagicRibbonLooks), RIBBON_SHAPE, RIBBON_LONGEST (the points of the trail, when not
// all), RIBBON_SLOW_FRAMES (so long the trail gets one point between two places of the head, then three),
// RIBBON_FADE_START (from here on the trail gets shorter) and RIBBON_LAST_FRAME.
void RIBBON_FUNCTION(void) {
    MagicRibbonEffect* effect = CURRENT_EFFECT;
    MagicRibbonWork* work = RIBBON_WORK;
    MagicTrail* trail = &g_MagicTrails[effect->trail];
    SVECTOR* points = g_MagicTrailPoints[effect->trail];
    SVECTOR* point;
    s32 radius;
    s32 reach;
    s32 angle;
    s32 twist;
    s32 index;
    s32 next;
    s32 count;
    s32 i;
    s32 yaw;

    if (!g_BattlePaused) {
        BattleGetPartPosition(g_MagicCaster, g_BattleModels[g_MagicCaster].boneIndices[PART_HEAD], &work->newest);
        work->newest.vy = TRAIL_HEIGHT;
        index = trail->write - 1;
        if (index < 0) {
            index = TRAIL_LENGTH - 1;
        }
        work->previous = points[index];
        if (effect->frame < RIBBON_SLOW_FRAMES) {
            points[trail->write].vx = (work->newest.vx + work->previous.vx) >> 1;
            points[trail->write].vy = TRAIL_HEIGHT;
            points[trail->write].vz = (work->newest.vz + work->previous.vz) >> 1;
            MagicTrailPush(trail, &points[trail->write]);
        } else {
            work->middle.vx = (work->newest.vx + work->previous.vx) >> 1;
            work->middle.vy = TRAIL_HEIGHT;
            work->middle.vz = (work->newest.vz + work->previous.vz) >> 1;
            points[trail->write].vx = (work->middle.vx + work->previous.vx) >> 1;
            points[trail->write].vy = TRAIL_HEIGHT;
            points[trail->write].vz = (work->middle.vz + work->previous.vz) >> 1;
            MagicTrailPush(trail, &points[trail->write]);
            points[trail->write] = work->middle;
            MagicTrailPush(trail, &points[trail->write]);
            points[trail->write].vx = (work->middle.vx + work->newest.vx) >> 1;
            points[trail->write].vy = TRAIL_HEIGHT;
            points[trail->write].vz = (work->middle.vz + work->newest.vz) >> 1;
            MagicTrailPush(trail, &points[trail->write]);
        }
        points[trail->write] = work->newest;
        MagicTrailPush(trail, &points[trail->write]);
    }
    angle = effect->angle + effect->frame * g_MagicRibbonLooks[RIBBON_LOOK].spin;
    twist = g_MagicRibbonLooks[RIBBON_LOOK].twist;
    yaw = g_BattleModels[g_MagicCaster].rootRot.vy;
    work->angles.vx = 0;
    work->angles.vy = yaw;
    work->angles.vz = 0;
    RotMatrixYXZ(&work->angles, &work->turn);
    ApplyMatrixLV(&work->turn, &g_MagicBackward, &work->direction);
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    SetFarColor(g_MagicRibbonLooks[RIBBON_LOOK].far.r, g_MagicRibbonLooks[RIBBON_LOOK].far.g,
                g_MagicRibbonLooks[RIBBON_LOOK].far.b);
    work->color.word = work->faded.word = PRIM_WORD(g_MagicRibbonLooks[RIBBON_LOOK].color);
    count = trail->count - 1;
    radius = effect->radius;
    reach = effect->reach;
#ifdef RIBBON_LONGEST
    if (count > RIBBON_LONGEST - 1) {
        count = RIBBON_LONGEST - 1;
    }
#endif
    index = trail->write - 1;
    if (index < 0) {
        index = TRAIL_LENGTH - 1;
    }
    work->edges[0] = *trail->points[index];
    work->edges[0].vx += reach * work->direction.vx >> 12;
    work->edges[0].vy += reach * work->direction.vy >> 12;
    work->edges[0].vz += reach * work->direction.vz >> 12;
    MagicProjectEdge(work, &work->edges[0], &work->edges[0]);
    for (i = 1; i <= count; i++) {
        if (index < 0) {
            index = TRAIL_LENGTH - 1;
        }
        next = index - 1;
        if (next < 0) {
            next = TRAIL_LENGTH - 1;
        }
        angle += twist;
        work->edges[0].vx = 0;
        work->edges[0].vy = -(RIBBON_SHAPE[i].radius + radius);
        work->edges[0].vz = reach;
        work->angles.vz = angle - RIBBON_SHAPE[i].width;
        RotMatrixYXZ(&work->angles, &work->turn);
        ApplyMatrixSV(&work->turn, &work->edges[0], &work->edges[1]);
        work->angles.vz = angle + RIBBON_SHAPE[i].width;
        RotMatrixYXZ(&work->angles, &work->turn);
        ApplyMatrixSV(&work->turn, &work->edges[0], &work->edges[0]);
        point = trail->points[next];
        index--;
        work->edges[0].vx += point->vx;
        work->edges[0].vy += point->vy;
        work->edges[0].vz += point->vz;
        work->edges[1].vx += point->vx;
        work->edges[1].vy += point->vy;
        work->edges[1].vz += point->vz;
        work->lastPoints[0] = work->points[0];
        work->lastPoints[1] = work->points[1];
        work->lastDepth = work->depth;
        work->lastFaded = work->faded;
        SetRotMatrix(&g_BattleWorldView.m);
        SetTransMatrix(&g_BattleWorldView.m);
        MagicProjectEdge(work, &work->edges[0], &work->edges[1]);
        MagicAddTrailSegment(work, count - i, count);
    }
    if (effect->frame >= RIBBON_LAST_FRAME) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        if (effect->frame >= RIBBON_FADE_START) {
            trail->count -= 2;
        }
        effect->frame++;
    }
}
