//! PSYQ=3.3 CC1=2.6.3
#include "catastro.h"
#include "effect_prims.h"

#define GROW_FRAMES 3
#define BACK_FRAMES 3

extern LineWork* g_MagicLineWork; // its matrix is not used, g_MagicBeamView takes its place

// A white line grows from its start (pos) to its end (velocity), then once more from the end back to the start: the
// tail does not follow the head, as t falls where it should rise.
void MagicDrawLine(void) {
    MagicCatastroEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 t;
    LINE_F2* line;

    if (frame < GROW_FRAMES) {
        t = (frame << 12) / GROW_FRAMES;
        g_MagicLineWork->from.vx = effect->pos.vx;
        g_MagicLineWork->from.vy = effect->pos.vy;
        g_MagicLineWork->from.vz = effect->pos.vz;
        g_MagicLineWork->to.vx = effect->pos.vx + (((effect->velocity.vx - effect->pos.vx) * t) >> 12);
        g_MagicLineWork->to.vy = effect->pos.vy + (((effect->velocity.vy - effect->pos.vy) * t) >> 12);
        g_MagicLineWork->to.vz = effect->pos.vz + (((effect->velocity.vz - effect->pos.vz) * t) >> 12);
    } else {
        frame -= GROW_FRAMES;
        if (frame < BACK_FRAMES) {
            t = 0x1000 - ((frame << 12) / BACK_FRAMES);
            g_MagicLineWork->from.vx = effect->pos.vx + (((effect->velocity.vx - effect->pos.vx) * t) >> 12);
            g_MagicLineWork->from.vy = effect->pos.vy + (((effect->velocity.vy - effect->pos.vy) * t) >> 12);
            g_MagicLineWork->from.vz = effect->pos.vz + (((effect->velocity.vz - effect->pos.vz) * t) >> 12);
            g_MagicLineWork->to.vx = effect->velocity.vx;
            g_MagicLineWork->to.vy = effect->velocity.vy;
            g_MagicLineWork->to.vz = effect->velocity.vz;
        } else {
            effect->startFrame = EFFECT_DONE;
            return;
        }
    }

    line = g_BattlePrim;
    SetRotMatrix(&g_MagicBeamView);
    SetTransMatrix(&g_MagicBeamView);

    g_MagicLineWork->otz =
        RotTransPers3(&g_MagicLineWork->from, &g_MagicLineWork->to, &g_MagicLineWork->to, (s32*)&line->x0,
                      (s32*)&line->x1, (s32*)&line->x1, &g_MagicLineWork->p, &g_MagicLineWork->flag);

    if ((g_MagicLineWork->flag & GTE_CLIP_FLAGS) == 0) {
        setlen(line, 3);
        PRIM_WORD(line->r0) = (PRIM_LINE_F2 << 24) | 0xFFFFFF;
        AddPrim(&g_CurrentDb->ot[g_MagicLineWork->otz >> 2], line);
        g_BattlePrim = line + 1;
    }

    if (!g_BattlePaused) {
        effect->frame++;
    }
}
