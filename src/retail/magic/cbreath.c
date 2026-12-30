//! PSYQ=3.3 CC1=2.6.3
#include "cbreath.h"

// A cone of cold: motes whirl to the target, a tube of mist lies along their whole way and a ring
// bursts where they hit.
typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    SVECTOR velocity; // of the attack: the target's place; of the tube: its rotation; else per frame
    s16 angle;
    s16 pad16;
    s16 length;
    s16 turn; // of the tube: its length again, never read; of the motes: always 0, so it is not counted up
    s16 target;
    s16 pad1E;
} HOST_SLOT MagicBreathEffect;

#define MOTE_FRAMES 25
#define MOTE_FADE_FRAMES 8
#define FLIGHT_FRAMES 20 // to the target
#define TUBE_FRAMES 33
#define TUBE_FADE_FRAMES 8
#define RING_FRAMES 20
#define HIT_FRAME 40
#define BREATH_FRAMES 50

extern MagicBreathEffect g_BattleEffectSlots[];
extern u16 g_MagicTubeShade;
extern VECTOR g_MagicTubeScale;
extern ModelRenderDesc g_MagicTube;
extern s16 g_MagicCrystalShade;
extern ModelRenderDesc g_MagicCrystal;
s16 g_MagicBreathAngle;

// NULL when all are in use.
MagicMote* MagicAddMote(void) {
    s16 i;

    for (i = 0; i < MOTE_COUNT; i++) {
        if (g_MagicMotes[i].used == 0) {
            g_MagicMotes[i].used = 1;
            g_MagicMotes[i].frame = 0;
            return &g_MagicMotes[i];
        }
    }
    return NULL;
}

// Single pixels on circles that open towards the target.
void MagicDrawMotes(MagicBreathEffect* effect) {
    SVECTOR rotation;
    SVECTOR pos;
    MATRIX matrix;
    s32 p;
    s32 flag;
    TILE_1* tile;
    s32 depth;
    s16 level;
    s16 i;

    rotation.vx = rotation.vz = 0;
    rotation.vy = effect->angle;
    RotMatrixYXZ(&rotation, &matrix);
    for (i = 0; i < MOTE_COUNT; i++) {
        if (g_MagicMotes[i].used != 0) {
            pos.vx =
                (rcos(g_MagicMotes[i].angle) * g_MagicMotes[i].radius * g_MagicMotes[i].frame / FLIGHT_FRAMES << 8) >>
                20;
            pos.vy =
                (rsin(g_MagicMotes[i].angle) * g_MagicMotes[i].radius * g_MagicMotes[i].frame / FLIGHT_FRAMES << 8) >>
                20;
            pos.vz = 0;
            ApplyMatrixSV(&matrix, &pos, &pos);
            pos.vx += effect->pos.vx + effect->velocity.vx * g_MagicMotes[i].frame;
            pos.vy += effect->pos.vy + effect->velocity.vy * g_MagicMotes[i].frame;
            pos.vz += effect->pos.vz + effect->velocity.vz * g_MagicMotes[i].frame;
            SetRotMatrix(&g_BattleWorldView.m);
            SetTransMatrix(&g_BattleWorldView.m);
            tile = g_MagicPrimBuffer;
            SetTile1(tile);
            setcode(tile, PRIM_TILE_1 | PRIM_TRANS);
            depth = RotTransPers(&pos, (s32*)&tile->x0, &p, &flag);
            if (g_MagicMotes[i].frame >= MOTE_FRAMES - MOTE_FADE_FRAMES) {
                level = MOTE_FRAMES - g_MagicMotes[i].frame;
            } else {
                level = MOTE_FADE_FRAMES;
            }
            tile->r0 = level * 16;
            tile->g0 = level * 16;
            tile->b0 = level * 16;
            AddPrim(&g_CurrentDb->ot[depth >> 2], tile);
            g_MagicPrimBuffer = tile + 1;
        }
    }
}

void MagicUpdateMotes(void) {
    MagicBreathEffect* effect = CURRENT_EFFECT;
    MagicMote* mote;
    s16 count;
    s16 i;

    MagicDrawMotes(effect);
    if (!g_BattlePaused) {
        if (effect->turn != 0) {
            effect->turn += 8;
        }
        if (effect->frame >= 1 && effect->frame < FLIGHT_FRAMES) {
            for (i = 0; i < 8; i++) {
                mote = MagicAddMote();
                if (mote != NULL) {
                    mote->radius = rand() % 512;
                    mote->angle = rand() & 0xFFF;
                }
            }
        }
        for (count = i = 0; i < MOTE_COUNT; i++) {
            if (g_MagicMotes[i].used != 0) {
                g_MagicMotes[i].angle -= 0x80;
                count++;
                if (++g_MagicMotes[i].frame == MOTE_FRAMES) {
                    g_MagicMotes[i].used = 0;
                }
            }
        }
        if (++effect->frame > FLIGHT_FRAMES && count == 0) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The mist along the whole way.
void MagicDrawTube(void) {
    MagicBreathEffect* effect = CURRENT_EFFECT;
    MATRIX matrix;
    MATRIX view;

    effect->velocity.vx = -effect->frame << 7;
    RotMatrixYXZ(&effect->velocity, &matrix);
    g_MagicTubeScale.vy = effect->length;
    g_MagicTubeScale.vx = g_MagicTubeScale.vz = 0x1A00;
    ScaleMatrix(&matrix, &g_MagicTubeScale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicTube.color = g_MagicTubeShade * 16;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicTube, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (effect->frame < TUBE_FADE_FRAMES) {
            g_MagicTubeShade++;
        }
        if (effect->frame >= 26) {
            g_MagicTubeShade--; // seven times, so 1 is left for the next tube
        }
        if (++effect->frame == TUBE_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// Starts behind the target and comes back through it, sinking.
void MagicDrawCrystal(void) {
    MATRIX view;
    VECTOR scale;
    MATRIX matrix = {{{0x1000, 0, 0}, {0, 0x1000, 0}, {0, 0, 0x1000}}, {0, 0, 0}};
    MagicBreathEffect* effect = CURRENT_EFFECT;

    scale.vx = scale.vy = scale.vz = effect->frame * 480;
    ScaleMatrix(&matrix, &scale);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &matrix, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicCrystal.color = g_MagicCrystalShade * 0x200;
    SetFarColor(0, 0, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicCrystal, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->pos.vy += 40;
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vz += effect->velocity.vz;
        if (effect->frame >= 13) {
            g_MagicCrystalShade++; // never set back: the ring of a second target begins dark
        }
        if (++effect->frame == RING_FRAMES) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The breath on one target.
void MagicUpdatePath(void) {
    MagicBreathEffect* effect = CURRENT_EFFECT;
    MagicBreathEffect* child;
    SVECTOR delta;
    s16 distance;
    s16 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        g_MagicBreathAngle = ratan2(effect->velocity.vx - effect->pos.vx, effect->velocity.vz - effect->pos.vz);
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateMotes)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        child->velocity.vx = (effect->velocity.vx - effect->pos.vx) / FLIGHT_FRAMES;
        child->velocity.vy = 0;
        child->velocity.vz = (effect->velocity.vz - effect->pos.vz) / FLIGHT_FRAMES;
        child->angle = g_MagicBreathAngle;
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawTube)];
        child->pos.vx = effect->pos.vx;
        child->pos.vy = effect->pos.vy;
        child->pos.vz = effect->pos.vz;
        child->velocity.vz = 0x400;
        child->velocity.vy = g_MagicBreathAngle - 0x400;
        delta.vx = effect->velocity.vx - effect->pos.vx;
        delta.vz = effect->velocity.vz - effect->pos.vz;
        distance = SquareRoot0(delta.vx * delta.vx + delta.vz * delta.vz);
        child->turn = child->length = distance * 0x1500 / 2800;
    }
    if (effect->frame == FLIGHT_FRAMES) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawCrystal)];
        // back towards the caster
        child->velocity.vx = (rsin(g_MagicBreathAngle + 0x800) * 30) >> 12;
        child->velocity.vz = (rcos(g_MagicBreathAngle + 0x800) * 30) >> 12;
        child->pos.vx = effect->velocity.vx - child->velocity.vx * 10;
        child->pos.vy = effect->velocity.vy + 400;
        child->pos.vz = effect->velocity.vz - child->velocity.vz * 10;
    }
    if (effect->frame == HIT_FRAME) {
        BattleQueueTargetImpact(effect->target);
        BattlePlaySoundAtActor(0x95, effect->target, AKAO_PAN_CENTER);
    }
    if (effect->frame >= HIT_FRAME - 3 && effect->frame < HIT_FRAME + 4) {
        for (i = 0; i < 2; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawImpact)];
            BattleGetPartPosition(effect->target, FIRST_BONE(effect->target), &child->pos);
            child->pos.vx += rand() % 1000 - 500;
            child->pos.vy += rand() % 1000 - 500;
            child->pos.vz += rand() % 1000 - 500;
        }
    }
    if (++effect->frame == BREATH_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
}
