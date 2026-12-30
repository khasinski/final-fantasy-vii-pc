//! PSYQ=3.3 CC1=2.6.3
#include "triangle.h"

extern s16 g_MagicTriangleLevel;
extern ModelRenderDesc g_MagicTriangle;
extern ModelRenderDesc g_MagicTriangleShade;
extern s32* g_MagicTriangleModels[6];
extern ModelRenderDesc g_MagicCorner;

// The triangle, a pyramid with three-sided faces, flickers up, flies above the target, turns there and shrinks as it
// sinks onto it. In its last two frames the scale is below 0: it grows again, turned inside out.
void MagicDrawTriangle(void) {
    MATRIX rotation;
    MATRIX view;
    MATRIX world;
    MATRIX unused; // the original reserves this space
    VECTOR scale;
    SVECTOR angles;
    SVECTOR cornerAngles;
    s16 i;
    MagicTriangleEffect* effect = CURRENT_EFFECT;

    if (effect->frame >= FLIGHT_START || !(effect->frame % 2)) {
        angles.vx = effect->angle;
        angles.vy = effect->angle + 0x800;
        angles.vz = 0;
        RotMatrixYXZ(&angles, &rotation);
        scale.vx = scale.vy = scale.vz = effect->scale;
        ScaleMatrix(&rotation, &scale);
        rotation.t[0] = effect->pos.vx;
        rotation.t[1] = effect->pos.vy;
        rotation.t[2] = effect->pos.vz;
        CompMatrix(&g_BattleWorldView.m, &rotation, &view);
        SetRotMatrix(&view);
        SetTransMatrix(&view);
        SetFarColor(0, 0, 0);
        g_MagicTriangle.color = g_MagicTriangleLevel;
        g_MagicTriangle.model = g_MagicTriangleModels[effect->frame % 6];
        g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicTriangle, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
        g_MagicTriangleShade.color = 0x1000 - (g_MagicTriangleLevel << 5);
        g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicTriangleShade, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
        g_MagicCorner.color = 0x1000 - (g_MagicTriangleLevel << 5);
        g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicCorner, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
        angles.vx = effect->angle;
        angles.vy = effect->angle + 0x800;
        angles.vz = 0;
        RotMatrixYXZ(&angles, &rotation);
        for (i = 0; i < 3; i++) {
            cornerAngles.vx = 0x4D8; // 109 degrees: with the first one, the four directions of a tetrahedron
            cornerAngles.vy = i * 0x555;
            cornerAngles.vz = 0;
            RotMatrixYXZ(&cornerAngles, &view);
            MulMatrix0(&rotation, &view, &world);
            ScaleMatrix(&world, &scale);
            world.t[0] = effect->pos.vx;
            world.t[1] = effect->pos.vy;
            world.t[2] = effect->pos.vz;
            CompMatrix(&g_BattleWorldView.m, &world, &world);
            SetRotMatrix(&world);
            SetTransMatrix(&world);
            g_MagicCorner.color = 0x1000 - (g_MagicTriangleLevel << 5);
            g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicCorner, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
        }
    }
    if (!g_BattlePaused) {
        if (effect->frame < FLIGHT_START) {
            g_MagicTriangleLevel += 8;
        }
        if (effect->frame >= FLIGHT_START && effect->frame < FLIGHT_START + FLIGHT_FRAMES) {
            effect->pos.vx += effect->velocity.vx;
            effect->pos.vy += effect->velocity.vy;
            effect->pos.vz += effect->velocity.vz;
            effect->angle += 0x80;
        }
        if (effect->frame >= FLIGHT_START + FLIGHT_FRAMES && effect->frame < 25) {
            effect->angle += 0x80;
        }
        if (effect->frame >= 25) {
            effect->angle += 0x100;
            effect->scale -= 2000;
            effect->pos.vy += 80;
            g_MagicTriangleLevel -= 4;
        }
        effect->frame++;
        if (effect->frame == TRIANGLE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
