//! PSYQ=3.3 CC1=2.6.3 COMM=true

#include <game.h>
#include <libetc.h>
#include "field/field_private.h"

typedef struct {
    SVECTOR p1; // upper end
    SVECTOR p2;
    s16 framesLeft;  // of the fall; gives the height too
    s16 randomIndex; // in g_RandomTable
    s16 z;           // height of p2 when no frames are left
    s16 render;
} FieldRain;

FieldRain g_FieldRain[64];
u8 g_RainForce;

void FieldRainInit(FieldRenderData* renderData) {
    LINE_F2* line;
    s32 i;

    for (i = 0; i < LEN(g_FieldRain); i++) {
        g_FieldRain[i].render = 0;
        g_FieldRain[i].randomIndex = i * 4;
        g_FieldRain[i].framesLeft = i % 8;

        line = &renderData->rain[i];

        SetLineF2(line);
        SetSemiTrans(line, 1);

        renderData->rain[i].r0 = 16;
        renderData->rain[i].g0 = 16;
        renderData->rain[i].b0 = 16;
    }

    SetDrawMode(&renderData->rainDm, 0, 0, GetTPage(0, 1, 0, 0), NULL);
}

void FieldRainAddToRender(OT_TYPE* ot, LINE_F2* rain, MATRIX* matrix, DR_MODE* rainDm) {
    int p;
    int flag;
    s32 i;

    PushMatrix();
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);

    for (i = 0; i < LEN(g_FieldRain); i++) {
        if (g_FieldRain[i].render == 1) {
            RotTransPers(&g_FieldRain[i].p1, (int*)&rain->x0, &p, &flag);
            RotTransPers(&g_FieldRain[i].p2, (int*)&rain->x1, &p, &flag);
            AddPrim(ot, rain);
        }
        rain++;
    }

    PopMatrix();

    addPrim(ot, rainDm);
}

void FieldRainUpdate(void) {
    s32 i;
    s32 limit;
    s32 player;
    s32 vz;

    if (!IS_RAINING) {
        if (g_RainForce != 0) {
            g_RainForce--;
        }
    } else {
        if (g_RainForce != 255) {
            g_RainForce++;
        }
    }

    limit = g_RainForce / 4;
    player = g_PlayerModelId;

    for (i = 0; i < LEN(g_FieldRain); i++) {
        if (g_FieldRain[i].framesLeft == 0) {
            if (i < limit) {
                u8 randomIndexY;

                g_FieldRain[i].render = 1;
                g_FieldRain[i].randomIndex++;
                g_FieldRain[i].framesLeft = 7;

                g_FieldRain[i].p2.vx = FROM_FIXED(g_FieldEntity[player].posX) +
                                       g_RandomTable[g_FieldRain[i].randomIndex & 0xFF] * 12 - 1536;

                randomIndexY = g_FieldRain[i].randomIndex * 3;
                g_FieldRain[i].p2.vy = FROM_FIXED(g_FieldEntity[player].posY) + g_RandomTable[randomIndexY] * 12 - 1536;

                g_FieldRain[i].p1.vx = g_FieldRain[i].p2.vx;
                g_FieldRain[i].p1.vy = g_FieldRain[i].p2.vy;

                g_FieldRain[i].z = FROM_FIXED(g_FieldEntity[player].posZ) - 768;
            } else {
                g_FieldRain[i].framesLeft = 1;
                g_FieldRain[i].render = 0;
            }
        }

        g_FieldRain[i].p2.vz = g_FieldRain[i].z + (g_FieldRain[i].framesLeft & 7) * 128;

        vz = (g_FieldRain[i].framesLeft & 7) * 128 + 256;

        g_FieldRain[i].p1.vz = g_FieldRain[i].z + vz;

        g_FieldRain[i].framesLeft--;
    }
}
