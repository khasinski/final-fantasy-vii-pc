// The flight through the stars after the credits
s32 EndingOpInitStarfield(void) {
    s32 i;
    s32 x;
    s32 y;
    s32 r;
    SVECTOR* pos;

    srand(VSync(1));
    EndingObjInit(NULL, &g_EndingCamera.obj);
    g_EndingCamera.obj.pos.vx = 0;
    g_EndingCamera.obj.pos.vy = 0;
    g_EndingCamera.obj.pos.vz = -0x400;

    i = 0;
    x = -0x2000;
    y = -0x3ED;
    for (; i < NUM_STARS; i++) {
        EndingObjInit(&g_EndingCamera.obj, &g_EndingStars[i].obj);
        r = rand();
        pos = &g_EndingStars[i].obj.pos;
        pos->vx = x;
        x += 0x400;
        pos->vy = y;
        pos->vz = r / 2 + 0x4000;
        if (x >= 0x2000) {
            x = -0x2000;
            y += 0x100;
        }
    }
    for (x = 0; x < LEN(g_EndingStarLines); x++) {
        for (i = 0; i < NUM_STARS; i++) {
            g_EndingStarLines[x][i].r1 = STAR_R;
            g_EndingStarLines[x][i].g1 = STAR_G;
            g_EndingStarLines[x][i].b1 = STAR_B;
            // Original sets r0/g0/b0 to 0x10 and immediately overwrites them with 0.
            g_EndingStarLines[x][i].r0 = 0x10;
            g_EndingStarLines[x][i].g0 = 0x10;
            g_EndingStarLines[x][i].b0 = 0x10;
            g_EndingStarLines[x][i].r0 = g_EndingStarLines[x][i].g0 = g_EndingStarLines[x][i].b0 = 0;
            SetLineG2(&g_EndingStarLines[x][i]);
        }
    }
    SetDispMask(1);
    return 1;
}

s32 EndingOpDrawStarfield(void) {
    s32 depth;
    s32 p;
    s32 flag;
    OT_TYPE* ot;
    s32 i;
    u32 otz;
    s32 r;
    s32 g;
    s32 b;

    s_EndingStarBuf ^= 1;
    if (g_EndingPad0Keys & PAD_UP) {
        s_EndingCameraY -= 8;
    } else if (g_EndingPad0Keys & PAD_DOWN) {
        s_EndingCameraY += 8;
    } else if (g_EndingPad0Keys & PAD_RIGHT) {
        s_EndingCameraX += 8;
    } else if (g_EndingPad0Keys & PAD_LEFT) {
        s_EndingCameraX -= 8;
    } else if (g_EndingPad0Keys & PAD_L1) {
        s_EndingCameraZ -= 0x10;
    } else if (g_EndingPad0Keys & PAD_R1) {
        s_EndingCameraZ += 0x10;
    }

    // Original clears vz twice.
    g_EndingCamTarget.vx = g_EndingCamTarget.vz = 0;
    g_EndingCamTarget.vy = 0;
    g_EndingCamTarget.vz = 0;
    g_EndingCamUp.vx = 0;
    g_EndingCamUp.vy = -0x1000;
    g_EndingCamUp.vz = 0;
    EndingLookAt(&g_EndingCamera.obj.mtx, &g_EndingCamera.obj.pos, &g_EndingCamTarget, &g_EndingCamUp);

    ot = g_EndingStarOT[s_EndingStarBuf];
    ClearOTag(ot, STAR_OT_SIZE);

    for (i = 0; i < NUM_STARS; i++) {
        if (s_EndingStarBuf != 0) {
            g_EndingStars[i].obj.pos.vz -= 0x20;
        } else {
            g_EndingStars[i].obj.pos.vz -= 0x80;
        }

        if (g_EndingStars[i].obj.pos.vz < 0) {
            g_EndingStars[i].obj.pos.vz = 0x4000;
        }

        EndingObjUpdateMatrixYXZ(&g_EndingStars[i].obj);
        SetRotMatrix(&g_EndingStars[i].obj.mtx);
        SetTransMatrix(&g_EndingStars[i].obj.mtx);
        // `depth` only takes up the screen position of the third point, which is not needed.
        otz = RotTransPers3(&s_EndingStarVerts[0], &s_EndingStarVerts[1], &s_EndingStarVerts[2],
                            (s32*)&g_EndingStarLines[s_EndingStarBuf][i].x0,
                            (s32*)&g_EndingStarLines[s_EndingStarBuf][i].x1, &depth, &p, &flag);

        depth = g_EndingStars[i].obj.pos.vz >> 6;

        r = STAR_R - depth;
        if (r < 0) {
            g_EndingStarLines[s_EndingStarBuf][i].r1 = 0;
        } else {
            g_EndingStarLines[s_EndingStarBuf][i].r1 = r;
        }

        g = STAR_G - depth;
        if (g < 0) {
            g_EndingStarLines[s_EndingStarBuf][i].g1 = 0;
        } else {
            g_EndingStarLines[s_EndingStarBuf][i].g1 = g;
        }

        b = STAR_B - depth;
        if (b < 0) {
            g_EndingStarLines[s_EndingStarBuf][i].b1 = 0;
        } else {
            g_EndingStarLines[s_EndingStarBuf][i].b1 = b;
        }
        AddPrim(&ot[otz >> 6], &g_EndingStarLines[s_EndingStarBuf][i]);
    }
    DrawOTag(ot);
    return 0;
}
