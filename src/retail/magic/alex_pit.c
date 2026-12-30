//! PSYQ=3.3 CC1=2.6.3
#include "alex.h"

#define POSE_FRAMES 4
#define SINK_FRAMES (PIT_POSES * POSE_FRAMES)
#define OPEN_FRAMES 60

// The black cover of the ground, in two by two faces. It is drawn before the pit and lies under it.
#define COVER_X -5433
#define COVER_WIDTH 11357
#define COVER_Z -5860
#define COVER_LENGTH 11912

#define ALONG(from, size, part) ((((part) * (size)) >> 12) + (from))

// The ground sinks in from pose to pose, and stays open for OPEN_FRAMES.
void MagicDrawPit(void) {
    AlexEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 i;
    s32 j;
    s32 cover;
    s32 progress; // from one pose to the next
    s32 down;     // parts of the length and the width of the cover
    s32 across;

    if (frame == 0) {
        if (!g_BattlePaused) {
            MagicCopyGround();
        }
    } else {
        frame--;
        if (frame < SINK_FRAMES) {
            if (frame % POSE_FRAMES == 0) {
                MagicGetVertexDeltas(g_MagicPitModel, g_MagicPitPoses[frame / POSE_FRAMES], g_MagicPitDeltas);
            }
            progress = ((frame % POSE_FRAMES + 1) << 12) / POSE_FRAMES;
            MagicMorphVertices(g_MagicPitModel, g_MagicPitPoses[frame / POSE_FRAMES], g_MagicPitDeltas, progress);
        } else {
            frame -= SINK_FRAMES;
            if (frame >= OPEN_FRAMES) {
                effect->state = EFFECT_DONE;
                return;
            }
        }
        ClearOTagR(g_MagicPitOt[g_MagicPitPage], 1 << PIT_OT_BITS);
        CompMatrix(&g_MagicView, &g_MagicPitMatrix, &g_MagicPitWork->matrix);
        SetRotMatrix(&g_MagicPitWork->matrix);
        SetTransMatrix(&g_MagicPitWork->matrix);
        SetFarColor(0, 0, 0);
        g_BattlePrim =
            MagicAddHeightCuedPrims(&g_MagicPitModelDesc, g_MagicPitOt[g_MagicPitPage], PIT_OT_BITS, g_BattlePrim);
        AddPrims(OT_BACK, &g_MagicPitOt[g_MagicPitPage][(1 << PIT_OT_BITS) - 1], g_MagicPitOt[g_MagicPitPage]);
        g_MagicPitWork->corners[0].vy = g_MagicPitWork->corners[1].vy = g_MagicPitWork->corners[2].vy =
            g_MagicPitWork->corners[3].vy = 0;
        cover = 0;
        for (i = 0; i < 2; i++) {
            down = (i << 12) / 2;
            g_MagicPitWork->corners[0].vz = g_MagicPitWork->corners[1].vz = ALONG(COVER_Z, COVER_LENGTH, down);
            down = ((i + 1) << 12) / 2;
            g_MagicPitWork->corners[2].vz = g_MagicPitWork->corners[3].vz = ALONG(COVER_Z, COVER_LENGTH, down);
            for (j = 0; j < 2; j++) {
                across = (j << 12) / 2;
                g_MagicPitWork->corners[0].vx = g_MagicPitWork->corners[2].vx = ALONG(COVER_X, COVER_WIDTH, across);
                across = ((j + 1) << 12) / 2;
                g_MagicPitWork->corners[1].vx = g_MagicPitWork->corners[3].vx = ALONG(COVER_X, COVER_WIDTH, across);
                RotTransPers4(&g_MagicPitWork->corners[0], &g_MagicPitWork->corners[1], &g_MagicPitWork->corners[2],
                              &g_MagicPitWork->corners[3], (s32*)&g_MagicPitCover[g_MagicPitPage][cover].x0,
                              (s32*)&g_MagicPitCover[g_MagicPitPage][cover].x1,
                              (s32*)&g_MagicPitCover[g_MagicPitPage][cover].x2,
                              (s32*)&g_MagicPitCover[g_MagicPitPage][cover].x3, &g_MagicPitWork->depthCue,
                              &g_MagicPitWork->flag);
                if (!(g_MagicPitWork->flag & GTE_CLIP_FLAGS)) {
                    AddPrim(OT_BACK, &g_MagicPitCover[g_MagicPitPage][cover]);
                }
                cover++;
            }
        }
        g_MagicPitPage ^= 1;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}
