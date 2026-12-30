//! PSYQ=3.3 CC1=2.6.3
#include "erave.h"
#include "draw_model.h"

// What flies off a hit. All of them throw a spray, from the third one on there are rays too, from the fourth one on a
// ring closes in over the ground, rocks rise and the picture shakes. A miss throws only a spray. The spray is
// small there, at the first hit and at one without damage.
#define RAYS_FROM_HIT 2
#define ROCKS_FROM_HIT 3
#define SPRAY_SIZE 100
#define SPRAY_PER_FRAME 12
#define SPRAY_FRAMES 15
#define RAY_COUNT 12
#define RAY_FRAMES 15
#define RING_FRAMES 8
#define ROCK_FRAMES 16
#define ROCK_FADE_FRAME 10
#define SHAKE_FRAMES 3
#define SHAKE_HEIGHT 140

// velocity.pad of a particle: how much faster it falls with each frame
MagicSprayParticle g_MagicSprays[HIT_COUNT][SPRAY_SIZE];
extern VECTOR g_MagicRayAxis;
extern s32* g_MagicRockModels[4];
extern s32 g_MagicVortexModel[];
extern SpriteRenderDesc g_MagicSpraySprite;
extern SpriteRenderDesc g_MagicRaySprite;

void MagicDrawSpray(void) {
    MagicEraveEffect* effect = CURRENT_EFFECT;
    MagicSprayParticle* sprays = g_MagicSprays[effect->u.attack.target];
    s32 angle;
    s32 speed;
    s32 size;
    s32 i;
    s32 j;
    s32 k;

    for (k = 0; k < SPRAY_SIZE; k++) {
        if (sprays[k].active) {
            g_MagicSpraySprite.color.r = g_MagicSpraySprite.color.g = g_MagicSpraySprite.color.b =
                0x80 - (u8)sprays[k].frame * 8;
            BattleSetBillboardMatrix(&sprays[k].pos, sprays[k].size, -(sprays[k].size >> 3));
            g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicSpraySprite, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
            if (!g_BattlePaused) {
                sprays[k].pos.vx += sprays[k].velocity.vx;
                sprays[k].pos.vy += sprays[k].velocity.vy;
                sprays[k].pos.vz += sprays[k].velocity.vz;
                sprays[k].velocity.vy += sprays[k].velocity.pad;
                sprays[k].velocity.pad += sprays[k].velocity.pad >> 4;
                sprays[k].size -= 0x40;
                if (sprays[k].pos.vy > 0 || sprays[k].frame >= SPRAY_FRAMES) {
                    sprays[k].active = 0;
                }
                sprays[k].frame++;
            }
        }
    }
    if (g_BattlePaused) {
        return;
    }
    if (effect->frame >= 20) {
        effect->startFrame = EFFECT_DONE;
    }
    if (effect->frame < 2) {
        size = 0x1800;
        for (i = 0; i < SPRAY_PER_FRAME; i++) {
            for (j = 0; j < SPRAY_SIZE; j++) {
                if (!sprays[j].active) {
                    break;
                }
            }
            if (j >= SPRAY_SIZE) {
                break;
            }
            sprays[j].active = 1;
            sprays[j].frame = 0;
            sprays[j].pos.vx = effect->pos.vx + rand() % 200 - 100;
            sprays[j].pos.vy = effect->pos.vy + rand() % 200 - 100;
            sprays[j].pos.vz = effect->pos.vz + rand() % 200 - 100;
            if (effect->u.attack.hit > 0) {
                angle = rand() % 0x1000;
                speed = rand() % 190 + 140;
                sprays[j].velocity.vx = -((rsin(angle) * speed) >> 12);
                sprays[j].velocity.vy = -(rand() % 270 + 120);
                sprays[j].velocity.vz = (rcos(angle) * speed) >> 12;
                sprays[j].velocity.pad = rand() % 20 + 16;
                angle = rand() % 0x900 + 0x600 - effect->frame * 0x200;
                sprays[j].size = (size * angle) >> 12;
            } else {
                angle = rand() % 0x1000;
                speed = rand() % 90 + 70;
                sprays[j].velocity.vx = -((rsin(angle) * speed) >> 12);
                sprays[j].velocity.vy = -(rand() % 140 + 60);
                sprays[j].velocity.vz = (rcos(angle) * speed) >> 12;
                sprays[j].velocity.pad = rand() % 10 + 8;
                angle = rand() % 0x700 + 0x400 - effect->frame * 0x180;
                sprays[j].size = (size * angle) >> 12;
            }
        }
    }
    effect->frame++;
}

void MagicDrawRay(void) {
    MATRIX matrix;
    VECTOR scale;
    VECTOR direction;
    VECTOR axis;
    MagicEraveEffect* effect = CURRENT_EFFECT;

    direction = effect->u.ray.direction;
    MagicRotateAboutAxis(MagicGetRotationAxis(&g_MagicRayAxis, &direction, &axis), &matrix, &axis);
    matrix.t[0] = effect->pos.vx;
    matrix.t[1] = effect->pos.vy;
    matrix.t[2] = effect->pos.vz;
    scale.vx = scale.vz = effect->u.ray.width;
    scale.vy = effect->u.ray.length;
    ScaleMatrix(&matrix, &scale);
    CompMatrix(&g_BattleWorldView.m, &matrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    g_MagicRaySprite.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicRaySprite, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= RAY_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->pos.vx += (effect->pos.pad * direction.vx) >> 12;
        effect->pos.vy += (effect->pos.pad * direction.vy) >> 12;
        effect->pos.vz += (effect->pos.pad * direction.vz) >> 12;
        effect->pos.pad -= effect->pos.pad >> 4;
        effect->u.ray.length += effect->u.ray.length >> 4;
        effect->frame++;
    }
}

void MagicDrawVortex(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    MagicEraveEffect* effect = CURRENT_EFFECT;

    rotation.vx = 0;
    rotation.vy = effect->u.ring.angle;
    rotation.vz = 0;
    PLACE_MODEL(rotation, matrix, scale, effect->pos, effect->u.ring.size);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicVortexModel, MODEL_NO_CULL | MODEL_SEMI_TRANS, 0x80, BLEND_ADD, 0);
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= RING_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->u.ring.angle += effect->u.ring.spin;
        effect->u.ring.spin -= effect->u.ring.spin >> 5;
        effect->u.ring.size -= effect->u.ring.shrink;
        effect->u.ring.shrink -= effect->u.ring.shrink >> 4;
        if (effect->u.ring.size < 0) {
            effect->startFrame = EFFECT_DONE;
        }
        effect->frame++;
    }
}

void MagicDrawRock(void) {
    SVECTOR rotation;
    MATRIX matrix;
    VECTOR scale;
    MagicEraveEffect* effect = CURRENT_EFFECT;

    rotation.vx = effect->u.rock.angleX;
    rotation.vy = 0;
    rotation.vz = effect->u.rock.angleZ;
    PLACE_MODEL(rotation, matrix, scale, effect->pos, effect->u.rock.size);
    SET_MODEL_DESC(SCRATCH_MODEL, g_MagicRockModels[effect->u.rock.model], 0, 0x80, BLEND_ADD, 0);
    if (effect->frame >= ROCK_FADE_FRAME) {
        SCRATCH_MODEL->flags = MODEL_SEMI_TRANS;
        SCRATCH_MODEL->color = 0x80 - (effect->frame - ROCK_FADE_FRAME) * 21;
    }
    g_MagicPrimBuffer = BattleModelAddPrims(SCRATCH_MODEL, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= ROCK_FRAMES) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->pos.vy += effect->u.rock.speedY;
        effect->u.rock.angleX += effect->u.rock.spinX;
        effect->u.rock.angleZ += effect->u.rock.spinZ;
        effect->u.rock.speedY += effect->u.rock.speedY / 7;
        effect->frame++;
    }
}

void MagicUpdateHit(void) {
    MagicEraveEffect* effect = CURRENT_EFFECT;
    MagicEraveEffect* child;
    MagicEraveEffect* ray;
    MagicEraveEffect* ring;
    s32 size;
    s32 scale;
    s32 i;

    if (g_BattlePaused) {
        return;
    }
    if (effect->frame == 0) {
        child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawSpray)];
        child->pos = effect->pos;
        child->u.attack.target = effect->u.attack.target;
        if (effect->u.attack.target == 0) {
            child->u.attack.hit = -1;
        } else {
            child->u.attack.hit = effect->u.attack.hit;
        }
    }
    if (effect->u.attack.hit < 0) {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    if (effect->frame == 1 && effect->u.attack.target >= RAYS_FROM_HIT) {
        for (i = 0; i < RAY_COUNT; i++) {
            ray = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRay)];
            ray->pos = effect->pos;
            ray->pos.pad = rand() % 280 + 68;
            ray->u.ray.direction.vx = rand() % 0x1000 - 0x800;
            ray->u.ray.direction.vy = rand() % 0x1000 - 0x800;
            ray->u.ray.direction.vz = rand() % 0x1000 - 0x800;
            VectorNormal(&ray->u.ray.direction, &ray->u.ray.direction);
            scale = 0x2580;
            ray->u.ray.width = (scale * (rand() % 0x600 + 0xA00)) >> 12;
            ray->u.ray.length = ray->u.ray.width;
        }
    }
    if (effect->frame == 0 && effect->u.attack.target >= ROCKS_FROM_HIT) {
        ring = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawVortex)];
        ring->pos = effect->pos;
        ring->pos.vy = 0;
        ring->u.ring.angle = rand() % 0x1000;
        ring->u.ring.spin = rand() % 220 + 240;
        ring->u.ring.size = (((effect->u.attack.target - 2) * 200 + 1300) << 12) / 1000;
        ring->u.ring.shrink = ring->u.ring.size / 7;
    }
    if (effect->frame == 0 && effect->u.attack.target >= ROCKS_FROM_HIT) {
        size = effect->u.attack.target * 16 + 200;
        for (i = 0; i < effect->u.attack.target + 8; i++) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawRock)];
            child->pos.vx = effect->pos.vx + rand() % 1800 - 900;
            child->pos.vy = -(rand() % 780 + 70 + (effect->u.attack.target - 2) * 30);
            child->pos.vz = effect->pos.vz + rand() % 1800 - 900;
            child->u.rock.speedY = -(rand() % 98 + 16 + (effect->u.attack.target - 2) * 10);
            child->u.rock.angleX = child->u.rock.angleZ = rand() % 0x1000;
            child->u.rock.spinX = rand() % 72 + 96;
            child->u.rock.spinZ = rand() % 128 + 74;
            scale = (size << 12) / 600;
            child->u.rock.size = (scale * (rand() % 0xA00 + 0x500)) >> 12;
            child->u.rock.model = rand() % 4;
        }
    }
    if (effect->frame >= 0 && effect->frame < SHAKE_FRAMES && effect->u.attack.target >= ROCKS_FROM_HIT) {
        g_BattleWorldView.u.trans.vy = ((effect->frame + 1) & 1) * SHAKE_HEIGHT;
    }
    if (effect->frame >= SHAKE_FRAMES) {
        g_BattleWorldView.u.trans.vy = 0;
        effect->startFrame = EFFECT_DONE;
    }
    effect->frame++;
}
