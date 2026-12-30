//! PSYQ=3.3 CC1=2.6.3
// scope_sight.c and sekika_sight.c define the differences and include this file.
#ifndef BEAM_WIDTH
#include "search.h"

#define BEAM_WIDTH(index) (!((index) & 1) ? 0x1400 : 0x1E00)
#define BEAM_YAW_SHIFT 5   // how little the beams swing to the side
#define SPARK_START(spark) // the spark has no phases
#endif

extern s16 g_MagicBeamLevel;
extern ModelRenderDesc g_MagicBeam;
extern s32 g_MagicBeamModel[];
extern s32 g_MagicBeamOddModel[];

// One of four beams. The two even ones leave a spark each frame at the distance of the target, where they point.
// Declared to return a value, but never does; as a void function it does not match.
s32 MagicDrawSight(void) {
    MATRIX matrix;
    MATRIX view; // unused: the view replaces the matrix in place
    SVECTOR rotation;
    SVECTOR sparkRotation;
    SVECTOR tip;
    VECTOR scale;
    s32 flag;
    MagicSightEffect* effect = CURRENT_EFFECT;
    MagicSightEffect* spark;
    s16 side = (effect->index >> 1) * 2 - 1;

    sparkRotation.vx = rotation.vx = rsin(effect->frame << 8) / 40 * side;
    sparkRotation.vy = rotation.vy = (rsin(effect->frame << 7) >> BEAM_YAW_SHIFT) * side;
    sparkRotation.vz = rotation.vz = 0;
    rotation.vx -= 0x400;
    RotMatrixYXZ(&rotation, &matrix);
    MulMatrix0(&g_MagicBeamBasis, &matrix, &matrix);
    scale.vy = effect->scale;
    scale.vx = scale.vz = BEAM_WIDTH(effect->index);
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetFarColor(0, 0, 0);
    g_MagicBeam.model = !(effect->index & 1) ? g_MagicBeamModel : g_MagicBeamOddModel;
    g_MagicBeam.color = !(effect->index & 1) ? 0x1000 - g_MagicBeamLevel * 32 : 0x1000 - g_MagicBeamLevel * 24;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBeam, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (!(effect->index & 1)) {
            spark = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawImpact)];
            spark->pos.vx = effect->pos.vx;
            spark->pos.vy = effect->pos.vy;
            spark->pos.vz = effect->pos.vz;
            tip.vx = 0;
            tip.vy = 0;
            tip.vz = effect->length;
            RotMatrixYXZ(&sparkRotation, &matrix);
            MulMatrix0(&g_MagicBeamBasis, &matrix, &matrix);
            matrix.t[0] = spark->pos.vx;
            matrix.t[1] = spark->pos.vy;
            matrix.t[2] = spark->pos.vz;
            SetRotMatrix(&matrix);
            SetTransMatrix(&matrix);
            RotTransSV(&tip, &spark->pos, &flag);
            spark->targetPos.vx = 0;
            spark->targetPos.vy = effect->targetPos.vy;
            spark->targetPos.vz = 0;
            SPARK_START(spark);
        }
        if (effect->frame < 8) {
            g_MagicBeamLevel++;
        }
        if (effect->frame >= 25) {
            g_MagicBeamLevel--;
        }
        if (++effect->frame == 32) {
            effect->startFrame = EFFECT_DONE;
        }
    }
    return 0;
}
