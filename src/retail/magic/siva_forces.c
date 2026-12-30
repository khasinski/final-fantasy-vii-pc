//! PSYQ=3.6 CC1=2.6.3
//! JP: PSYQ=3.3 CC1=2.6.3
#include "siva.h"

// Adds to the velocity of a particle what the forces that act on it do in this frame.
void MagicApplyForces(MagicParticle* particle) {
    SVECTOR* direction = (SVECTOR*)PSX_SCRATCHPAD(0x000);
    VECTOR* offset = (VECTOR*)PSX_SCRATCHPAD(0x008);
    VECTOR* strength = (VECTOR*)PSX_SCRATCHPAD(0x018);
    s32 squared; // distance
    s32 dot;
    s32 i;

    for (i = 0; g_MagicForces[i].kind != FORCE_END; i++) {
        if ((particle->forces >> i) & 1) {
            switch (g_MagicForces[i].kind) {
            case FORCE_FREE:
                break;
            case FORCE_FAN:
                offset->vx = particle->pos.vx - g_MagicForces[i].pos.vx;
                offset->vy = particle->pos.vy - g_MagicForces[i].pos.vy;
                offset->vz = particle->pos.vz - g_MagicForces[i].pos.vz;
                while (abs(offset->vx) > 0x7FFF || abs(offset->vy) > 0x7FFF || abs(offset->vz) > 0x7FFF) {
                    offset->vx /= 2;
                    offset->vy /= 2;
                    offset->vz /= 2;
                }
                squared = VectorNormalS(offset, direction);
                if (squared > 0) {
                    dot = direction->vx * g_MagicForces[i].strength.vx + direction->vy * g_MagicForces[i].strength.vy +
                          direction->vz * g_MagicForces[i].strength.vz;
                    if (dot > 0) {
                        dot = (dot >> 8) / SquareRoot0(squared);
                        particle->velocity.vx += ((g_MagicForces[i].strength.vx + direction->vx) * dot) >> 10;
                        particle->velocity.vy += ((g_MagicForces[i].strength.vy + direction->vy) * dot) >> 10;
                        particle->velocity.vz += ((g_MagicForces[i].strength.vz + direction->vz) * dot) >> 10;
                    }
                }
                break;
            case FORCE_PULL:
                offset->vx = g_MagicForces[i].pos.vx - particle->pos.vx;
                offset->vy = g_MagicForces[i].pos.vy - particle->pos.vy;
                offset->vz = g_MagicForces[i].pos.vz - particle->pos.vz;
                VectorNormalS(offset, direction);
                particle->velocity.vx += (direction->vx * g_MagicForces[i].strength.vx) >> 12;
                particle->velocity.vy += (direction->vy * g_MagicForces[i].strength.vy) >> 12;
                particle->velocity.vz += (direction->vz * g_MagicForces[i].strength.vz) >> 12;
                break;
            case FORCE_WIND:
                particle->velocity.vx += g_MagicForces[i].strength.vx;
                particle->velocity.vy += g_MagicForces[i].strength.vy;
                particle->velocity.vz += g_MagicForces[i].strength.vz;
                break;
            case FORCE_SWIRL:
                offset->vx = g_MagicForces[i].pos.vx - particle->pos.vx;
                offset->vy = g_MagicForces[i].pos.vy - particle->pos.vy;
                offset->vz = g_MagicForces[i].pos.vz - particle->pos.vz;
                VectorNormal(offset, offset);
                strength->vx = g_MagicForces[i].strength.vx;
                strength->vy = g_MagicForces[i].strength.vy;
                strength->vz = g_MagicForces[i].strength.vz;
                OuterProduct12(offset, strength, offset);
                particle->velocity.vx += offset->vx >> 4;
                particle->velocity.vy += offset->vy >> 4;
                particle->velocity.vz += offset->vz >> 4;
                break;
            }
        }
    }
}

// Draws a particle as a white dot of 2 x 2 pixels. Not called.
void MagicDrawDot(SVECTOR* pos) {
    s32 p;
    s32 flag;
    POLY_F4* poly = g_BattlePrim;
    s32 otz = RotTransPers(pos, (s32*)&poly->x0, &p, &flag);

    if (!(flag & GTE_CLIP_FLAGS)) {
        SetPolyF4(poly);
        setRGB0(poly, 255, 255, 255);
        setSemiTrans(poly, 1);
        PRIM_WORD(poly->x1) = PRIM_WORD(poly->x0) + 2;
        PRIM_WORD(poly->x2) = PRIM_WORD(poly->x0) + 0x20000;
        PRIM_WORD(poly->x3) = PRIM_WORD(poly->x0) + 0x20002;
        AddPrim(&g_CurrentDb->ot[otz >> 2], poly++);
    }
    g_BattlePrim = poly;
}
