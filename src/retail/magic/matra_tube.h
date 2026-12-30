// The body of a function that matra_missile.c and reazer_tube.c share. TUBE_SET_MATRIX is how each hands the matrix to
// the GTE.

// Projects the corners of the tube at its end, or a quarter of its length further on.
void MagicProjectTube(MagicTubeWork* work, s32 radius, s32 advance) {
    if (advance) {
        advance = SquareRoot0(work->length) >> 2;
        work->matrix.t[0] += FIXED_MUL(advance, work->direction.vx);
        work->matrix.t[1] += FIXED_MUL(advance, work->direction.vy);
        work->matrix.t[2] += FIXED_MUL(advance, work->direction.vz);
    } else {
        work->direction.vx = work->to.vx - work->from.vx;
        work->direction.vy = work->to.vy - work->from.vy;
        work->direction.vz = work->to.vz - work->from.vz;
        work->length = VectorNormal(&work->direction, &work->direction);
        MagicRotateAboutAxis(MagicGetRotationAxis(&g_MagicForward, &work->direction, &work->axis), &work->matrix,
                             &work->axis);
        work->matrix.t[0] = work->to.vx;
        work->matrix.t[1] = work->to.vy;
        work->matrix.t[2] = work->to.vz;
    }
    work->corners[0].vx = 0;
    work->corners[0].vy = -radius;
    work->corners[0].vz = 0;
    work->corners[1].vx = radius;
    work->corners[1].vy = 0;
    work->corners[1].vz = 0;
    work->corners[2].vx = 0;
    work->corners[2].vy = radius;
    work->corners[2].vz = 0;
    work->corners[3].vx = -radius;
    work->corners[3].vy = 0;
    work->corners[3].vz = 0;
    CompMatrix(&g_BattleWorldView.m, &work->matrix, &work->view);
    TUBE_SET_MATRIX(&work->view);
    gte_ldv3(&work->corners[0], &work->corners[1], &work->corners[2]);
    gte_rtpt();
    gte_stsxy3(&work->screen[0], &work->screen[1], &work->screen[2]);
    gte_ldv0(&work->corners[3]);
    gte_rtps();
    gte_stsxy(&work->screen[3]);
    gte_avsz4();
    gte_stotz(&work->otz);
}
