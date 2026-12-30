//! PSYQ=3.6 CC1=2.6.3
#include "siva.h"
#include "effect_prims.h"
#include "summon_camera.h"

#define FROST_LIFE 20
#define SPARKLES_PER_FRAME 160 // of an ice shard, in 1/256 (ONE_PIECE)

// The drawing functions of the particles share their parameters; `lastPos` and `life` are not needed here.
void MagicDrawSnow(SVECTOR* pos, SVECTOR* lastPos, s32 life) {
    MagicSetSpriteMatrix(pos, 0x1000, 0);
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicSnow, g_CurrentDb->ot, 12, g_BattlePrim);
}

// `lastPos` is not needed here.
void MagicDrawFrost(SVECTOR* pos, SVECTOR* lastPos, s32 life) {
    s32 p;
    s32 flag;
    TILE* tile = g_BattlePrim;
    s32 otz;
    s32 level;

    SetRotMatrix(&g_MagicView);
    SetTransMatrix(&g_MagicView);
    otz = RotTransPers(pos, (s32*)&tile->x0, &p, &flag);
    if (!(flag & GTE_CLIP_FLAGS)) {
        level = (FROST_LIFE - life) * 8 + 20;
        level = level | (level << 8) | (level << 16);
        setlen(tile, 3);
        PRIM_WORD(tile->r0) = level | ((PRIM_TILE | PRIM_TRANS) << 24);
        PRIM_WORD(tile->w) = 0x20002;
        AddPrim(&g_CurrentDb->ot[otz >> 2], tile);
        g_BattlePrim = tile + 1;
    }
}

void MagicUpdateSnow(void) {
    MagicSivaEffect* effect = CURRENT_EFFECT;
    s32 i;

    if (!g_BattlePaused) {
        if (effect->frame < 165) {
            for (i = 0; i < 1; i++) {
                g_MagicSnowWork->vx = rand() % 6000 - 3000;
                g_MagicSnowWork->vy = -5000;
                g_MagicSnowWork->vz = rand() % 6000 - 3000;
                MagicAddParticle(g_MagicSnowWork, &g_MagicSnowVelocity, 100)->draw = MagicDrawSnow;
            }
        }
        if (effect->frame >= 105 && effect->frame < 165) {
            for (i = 0; i < 5; i++) {
                g_MagicSnowWork->vx = rand() % 10000 - 5000;
                g_MagicSnowWork->vy = rand() % 10000 - 7000;
                g_MagicSnowWork->vz = rand() % 10000 - 5000;
                MagicAddParticle(g_MagicSnowWork, &g_MagicSnowVelocity, FROST_LIFE)->draw = MagicDrawFrost;
            }
        }
        effect->frame++;
    }
    if (MagicUpdateParticles() == 0) {
        effect->startFrame = EFFECT_DONE;
    }
}

// The veil of cold the summon appears in.
void MagicDrawVeil(void) {
    MagicSivaEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;

    if (frame < 30) {
        frame = (frame << 12) / 30;
        g_MagicVeil.color = 0x1000 - frame;
    } else if ((frame -= 30) < 50) {
        g_MagicVeil.color = 0;
    } else if ((frame -= 50) < 20) {
        frame = (frame << 12) / 20;
        g_MagicVeil.color = frame;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    MagicSetSpriteMatrix(&effect->pos, 0x3000, 500);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicVeil, &g_CurrentDb->otFront[1], 0, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// The light in the summon's hand; it swells and then bursts over the screen.
void MagicDrawGlow(void) {
    MagicSivaEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;
    s32 progress;
    s16 scale;

    if (frame < 50) {
        g_MagicGlow.color = 0;
        progress = (frame << 12) / 50;
        scale = ((progress * 0xB80) >> 12) + 0x80;
    } else if ((frame -= 50) < 15) {
        progress = (frame << 12) / 15;
        g_MagicGlow.color = progress;
        progress = MagicEaseCamera(progress, 960);
        scale = ((progress * 0x3400) >> 12) + 0xC00;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    MagicSetSpriteMatrix(&g_MagicHandPos, scale, -500);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicGlow, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// A flash that shrinks into the hand.
void MagicDrawFlash(void) {
    MagicSivaEffect* effect = CURRENT_EFFECT;
    s32 frame = effect->frame;

    if (frame < 8) {
        g_MagicFlash.color = 0x1000 - (frame << 12) / 8;
    } else if ((frame -= 8) < 2) {
        g_MagicFlash.color = 0;
    } else {
        effect->startFrame = EFFECT_DONE;
        return;
    }
    RotMatrixYXZ(&effect->velocity, &g_MagicFlashWork->matrix);
    g_MagicFlashWork->matrix.t[0] = g_MagicHandPos.vx;
    g_MagicFlashWork->matrix.t[1] = g_MagicHandPos.vy;
    g_MagicFlashWork->matrix.t[2] = g_MagicHandPos.vz;
    frame = (effect->frame << 12) / 10;
    g_MagicFlashWork->scale.vx = g_MagicFlashWork->scale.vy = g_MagicFlashWork->scale.vz =
        (-(frame * 0x3000) >> 12) + 0x3000;
    ScaleMatrix(&g_MagicFlashWork->matrix, &g_MagicFlashWork->scale);
    CompMatrix(&g_MagicView, &g_MagicFlashWork->matrix, &g_MagicFlashWork->matrix);
    SetRotMatrix(&g_MagicFlashWork->matrix);
    SetTransMatrix(&g_MagicFlashWork->matrix);
    SetFarColor(0, 0, 0);
    g_BattlePrim = BattleModelAddPrims(&g_MagicFlash, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

void MagicUpdateGather(void) {
    MagicSivaEffect* effect = CURRENT_EFFECT;
    MagicSivaEffect* child;

    if (!g_BattlePaused) {
        if (effect->frame == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawGlow)];
            child->pos.vx = 0;
            child->pos.vy = -3000;
            child->pos.vz = 1000;
        }
        if ((effect->frame & 3) == 0) {
            child = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawFlash)];
            child->pos.vx = g_MagicHandPos.vx;
            child->pos.vy = g_MagicHandPos.vy;
            child->pos.vz = g_MagicHandPos.vz;
            child->velocity.vx = rand() & 0xFFF;
            child->velocity.vy = rand() & 0xFFF;
            child->velocity.vz = rand() & 0xFFF;
        }
        if (++effect->frame >= 40) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

void MagicDrawSparkle(MagicPuff* puff) {
    MagicSetSpriteMatrix(&puff->pos, 0x2000, 0);
    g_MagicSparkle.frameIndex = puff->frame;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicSparkle, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        if (++puff->frame >= g_MagicSparkleFrames[0]) {
            puff->startFrame = EFFECT_DONE;
        }
    }
}

// An ice shard that flies from a place high in the scene towards the targets and leaves sparkles behind.
void MagicDrawIceShard(void) {
    MagicSivaEffect* effect = CURRENT_EFFECT;
    MagicPuff* puff;

    effect->matrix->t[0] = effect->pos.vx;
    effect->matrix->t[1] = effect->pos.vy;
    effect->matrix->t[2] = effect->pos.vz;
    CompMatrix(&g_MagicView, effect->matrix, &g_MagicIceShardWork->matrix);
    g_MagicIceShardWork->scale.vx = g_MagicIceShardWork->scale.vy = g_MagicIceShardWork->scale.vz = effect->size;
    ScaleMatrix(&g_MagicIceShardWork->matrix, &g_MagicIceShardWork->scale);
    SetRotMatrix(&g_MagicIceShardWork->matrix);
    SetTransMatrix(&g_MagicIceShardWork->matrix);
    g_BattlePrim = BattleModelAddPrims(&g_MagicIceShard, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        if (++effect->frame >= 15) {
            effect->startFrame = EFFECT_DONE;
            return;
        }
        effect->pos.vx -= effect->velocity.vx;
        effect->pos.vy -= effect->velocity.vy;
        effect->pos.vz -= effect->velocity.vz;
        for (g_MagicSparkleTimer += SPARKLES_PER_FRAME; g_MagicSparkleTimer >= ONE_PIECE;
             g_MagicSparkleTimer -= ONE_PIECE) {
            puff = MagicAddPuff(MagicDrawSparkle);
            puff->pos.vx = effect->pos.vx + (rand() % 200 - 100);
            puff->pos.vy = effect->pos.vy + (rand() % 200 - 100);
            puff->pos.vz = effect->pos.vz + (rand() % 200 - 100);
        }
    }
}
