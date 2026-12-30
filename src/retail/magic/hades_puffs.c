//! PSYQ=3.3 CC1=2.6.3
#include "hades.h"

// Clouds of dust that start on a circle and fly outwards. The unit that includes this one for the
// dust round the pillars sets its own numbers.
#ifndef PUFF_UPDATE
#define PUFF_UPDATE MagicUpdatePuffs
#define PUFF_SPRITE g_MagicMistSprite
#define PUFF_MATRIX g_MagicMistMat
#define PUFF_GROWTH 16
#define PUFF_END 72       // of the effect, in frames
#define PUFF_SPAWN_END 54 // no new ones from this frame on
#define PUFF_MAX 24       // and one more is the most that starts in one frame
#define PUFF_RADIUS (rand() % 240 + g_MagicDiscRadius)
#define PUFF_HEIGHT 40
#define PUFF_SPEED (rand() % 95 + 190)
#define PUFF_SCALE (rand() % 0xD00 + 0x600)
#endif

#define PUFF_LIFETIME 16 // a frame for each picture
#define PUFF_BASE_SCALE 0x1900

extern SpriteRenderDesc PUFF_SPRITE;
extern MATRIX PUFF_MATRIX;

void PUFF_UPDATE(void) {
    MATRIX mat;
    HadesPuffsEffect* slot = &CURRENT_EFFECT->puffs;
    HadesPuffParticle* pool = g_MagicParticles->u.puffs[slot->pool];
    HadesPuffParticle* puff;
    s32 i;
    s32 n;
    s32 angle;  // later the scale: with a variable of its own the code differs
    s32 radius; // later the speed, for the same reason
    s32 speed;
    s32 size;

    for (i = 0; i < HADES_PUFF_COUNT; i++) {
        puff = &pool[i];
        if (puff->active) {
            PUFF_SPRITE.frameIndex = puff->frame | SPRITE_CLUT_BIAS;
            PUFF_SPRITE.clutBias = 0x40; // the palette below
            PUFF_MATRIX.m[0][0] = PUFF_MATRIX.m[1][1] = PUFF_MATRIX.m[2][2] = puff->scale;
            PUFF_MATRIX.t[0] = puff->x;
            PUFF_MATRIX.t[1] = puff->y;
            PUFF_MATRIX.t[2] = puff->z;
            CompMatrix(&g_MagicWorldMat, &PUFF_MATRIX, &mat);
            SetRotMatrix(&PUFF_MATRIX);
            SetTransMatrix(&mat);
            g_BattlePrim = BattleSpriteAnimAdd(&PUFF_SPRITE, g_CurrentDb->ot, 12, g_BattlePrim);
            if (!g_BattlePaused) {
                puff->x += puff->vx;
                puff->z += puff->vz;
                puff->vx -= puff->vx >> 3;
                puff->vz -= puff->vz >> 3;
                puff->scale += PUFF_GROWTH;
                if (puff->frame >= PUFF_LIFETIME - 1) {
                    puff->active = 0;
                }
                puff->frame++;
            }
        }
    }
    if (!g_BattlePaused) {
        if (slot->frame >= PUFF_END) {
            slot->startFrame = EFFECT_DONE;
        }
        if (slot->frame < PUFF_SPAWN_END) {
            size = PUFF_BASE_SCALE;
            if (slot->spawnCount > PUFF_MAX) {
                slot->spawnCount = PUFF_MAX;
            }
            slot->spawnCount++;
            for (i = 0; i < slot->spawnCount; i++) {
                for (n = 0; n < HADES_PUFF_COUNT; n++) {
                    if (!pool[n].active) {
                        break;
                    }
                }
                if (n >= HADES_PUFF_COUNT) {
                    break;
                }
                pool[n].active = 1;
                pool[n].frame = 0;
                angle = rand() % 0x1000;
                radius = PUFF_RADIUS;
                pool[n].x = slot->pos.vx + (rcos(angle) * radius >> 12);
                pool[n].y = slot->pos.vy - rand() % PUFF_HEIGHT;
                pool[n].z = slot->pos.vz - (rsin(angle) * radius >> 12);
                speed = PUFF_SPEED;
                radius = slot->speed + speed;
                pool[n].vx = rcos(angle) * radius >> 12;
                pool[n].vz = -(rsin(angle) * radius >> 12);
                angle = PUFF_SCALE;
                pool[n].scale = size * angle >> 12;
            }
            slot->speed += slot->speedStep;
            if (slot->speed < 0) {
                slot->speed = 0;
            }
        }
        slot->frame++;
    }
}
