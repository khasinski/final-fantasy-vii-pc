// Included by missile.c and rmissile_missile.c.
#define MISSILE_FRAMES 20
#define FLIGHT_FRAMES 15 // to the target at full speed
#define MISSILE_DROP 50
#define LAUNCH_FRAMES 6 // it sinks slowly at first, then flies off
#define TAIL_COUNT 12
#define SPARK_COUNT 10

extern VECTOR g_MagicMissileScale;
extern ModelRenderDesc g_MagicMissile;
SpriteAnim g_MagicFlameFrames;
extern SpriteRenderDesc g_MagicFlame;
extern SpriteRenderDesc g_MagicTail;

// Leaves the tube slowly and sinks a little, then flies on four times as fast with a glowing tail.
void MagicDrawMissile(void) {
    MATRIX matrix;
    MATRIX view;
    SVECTOR rotation;
    SVECTOR tail;
    SVECTOR puff;
    SVECTOR step;
    s32 flag;
    s32 p;
    MagicMissileEffect* effect;
    TILE_1* spark;
    s32 z;
    s16 i;

    rotation.vx = -0x400;
    rotation.vy = -0x400;
    rotation.vz = 0;
    effect = CURRENT_EFFECT;
    RotMatrix(&rotation, &matrix);
    RotMatrixY(effect->yaw, &matrix);
    ScaleMatrix(&matrix, &g_MagicMissileScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
#ifdef MISSILE_FAR_COLOR
    SetFarColor(0, 0, 0);
#endif
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicMissile, g_CurrentDb->ot, 12, g_MagicPrimBuffer);

    rotation.vy = effect->yaw;
    rotation.vx = rotation.vz = 0;
    tail.vx = tail.vy = 0;
    tail.vz = -100;
    RotMatrixYXZ(&rotation, &matrix);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    RotTransSV(&tail, &tail, &flag);
    BattleSetBillboardMatrix(&tail, 0x2000, 0);
    g_MagicFlame.frameIndex = effect->frame % g_MagicFlameFrames.frameCount;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicFlame, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= LAUNCH_FRAMES) {
        puff.vx = tail.vx;
        puff.vy = tail.vy;
        puff.vz = tail.vz;
        step.vx = (-rsin(effect->yaw) * (effect->frame % 2 * 80 + 80)) >> 12;
        step.vz = (-rcos(effect->yaw) * (effect->frame % 2 * 80 + 80)) >> 12;
        for (i = 0; i < TAIL_COUNT; i++) {
            BattleSetBillboardMatrix(&puff, 0x2000, 0);
            g_MagicTail.frameIndex = i >> 1;
            g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicTail, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
            puff.vx += step.vx;
            puff.vz += step.vz;
        }
    }
    if (!g_BattlePaused) {
        SetRotMatrix(&g_BattleWorldView.m);
        SetTransMatrix(&g_BattleWorldView.m);
        for (i = 0; i < SPARK_COUNT; i++) {
            puff.vx = tail.vx + rand() % 400 - 200;
            puff.vy = tail.vy + rand() % 400 - 200;
            puff.vz = tail.vz + rand() % 400 - 200;
            spark = g_MagicPrimBuffer;
            SetTile1(spark);
            spark->code = PRIM_TILE_1 | PRIM_TRANS;
            z = RotTransPers(&puff, (s32*)&spark->x0, &p, &flag);
            if (z > 0) {
                spark->r0 = 128;
                spark->g0 = 64;
                spark->b0 = 32;
                AddPrim(&g_CurrentDb->ot[z >> 2], spark);
                g_MagicPrimBuffer = spark + 1;
            }
        }
        if (effect->frame < LAUNCH_FRAMES) {
            effect->pos.vx += effect->velocity.vx >> 2;
            effect->pos.vy += (effect->velocity.vy >> 2) + effect->drop;
            effect->pos.vz += effect->velocity.vz >> 2;
            effect->drop -= 5;
        }
        if (effect->frame >= LAUNCH_FRAMES) {
            effect->pos.vx += effect->velocity.vx;
            effect->pos.vy += effect->velocity.vy - 10;
            effect->pos.vz += effect->velocity.vz;
        }
        if (++effect->frame == MISSILE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
