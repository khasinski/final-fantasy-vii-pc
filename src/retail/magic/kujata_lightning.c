//! PSYQ=3.3 CC1=2.6.3
#include "kujata.h"
#include "effect_data.h"

// One slot for the sparks, the bolts of lightning and their spawner.
typedef struct {
    s16 state; // of a bolt: the node it goes on from; of the spawner: how many are left
    s16 frame; // of a bolt: the nodes it has made without the root; of a spark: the picture
    SVECTOR pos;
    SVECTOR vel;
    s16 scale;
    s16 life; // nodes until the bolt goes back and branches
    s16 pad18[4];
} HOST_SLOT KujataLightningEffect;

#define BOLT_HEIGHT 10000
#define BOLT_GROUND_SEGMENTS 10 // four more segments are available for branches
#define BOLT_TEXTURE_MASK 0xF
#define BOLT_TIP 0x10 // second half of the UV table
#define SPARK_ACTIVE 0x80
#define SPARK_FRAME_MASK 0x7F
#define SPARK_INTERVAL 3

// A spark where the lightning hits the ground.
void MagicDrawSpark(void) {
    KujataLightningEffect* slot = (KujataLightningEffect*)CURRENT_EFFECT;

    MagicSetSpriteMatrix(&slot->pos, slot->scale, -1000);
    g_MagicSparkDesc.frameIndex = slot->frame | SPRITE_CLUT_BIAS;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicSparkDesc, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        slot->frame++;
        if (slot->frame >= (u8)g_MagicSparkFrames.frameCount) {
            slot->state = EFFECT_DONE;
        }
    }
}

// Draws the lightning: a quad from every node to its parent. The first node behind the root of the first bolt has the
// parent 0 and gets none, an oversight of the original.
void MagicDrawLightningNodes(void) {
    SVECTOR points[KUJATA_NODES];
    POLY_FT4* poly = g_BattlePrim;
    KujataLightningNode* node;
    KujataLightningEffect* spark;
    SVECTOR* parent;
    s32 i;
    s32 frame;

    SetRotMatrix(&g_MagicView);
    SetTransMatrix(&g_MagicView);
    node = g_MagicLightningNodes;
    for (i = 0; i < g_MagicLightningNodeCount; node++, i++) {
        points[i].vx =
            node->x + ((rsin(node->angle) * node->radius) >> 12) + ((rsin(node->angle2) * node->radius) >> 12);
        points[i].vy = node->y;
        points[i].vz =
            node->z + ((rcos(node->angle) * node->radius) >> 12) + ((rcos(node->angle2) * node->radius) >> 12);
        if (node->parent) {
            parent = &points[node->parent];
            g_MagicLightningQuad->v[0].vx = parent->vx - node->width / 2;
            g_MagicLightningQuad->v[1].vx = g_MagicLightningQuad->v[0].vx + node->width;
            g_MagicLightningQuad->v[0].vy = g_MagicLightningQuad->v[1].vy = parent->vy;
            g_MagicLightningQuad->v[0].vz = g_MagicLightningQuad->v[1].vz = parent->vz;
            g_MagicLightningQuad->v[2].vx = points[i].vx - node->width / 2;
            g_MagicLightningQuad->v[3].vx = g_MagicLightningQuad->v[2].vx + node->width;
            g_MagicLightningQuad->v[2].vy = g_MagicLightningQuad->v[3].vy = points[i].vy;
            g_MagicLightningQuad->v[2].vz = g_MagicLightningQuad->v[3].vz = points[i].vz;
            g_MagicLightningQuad->otz =
                RotAverage4(&g_MagicLightningQuad->v[0], &g_MagicLightningQuad->v[1], &g_MagicLightningQuad->v[2],
                            &g_MagicLightningQuad->v[3], (s32*)&poly->x0, (s32*)&poly->x1, (s32*)&poly->x2,
                            (s32*)&poly->x3, &g_MagicLightningQuad->p, &g_MagicLightningQuad->flag);
            if (!(g_MagicLightningQuad->flag & GTE_CLIP_FLAGS)) {
                frame = node->frame;
                setlen(poly, 9);
                PRIM_WORD(poly->r0) = FT4_GREY_TRANS;
                PRIM_WORD(poly->u0) = g_MagicLightningUv[frame].uv0 | (PALETTE(0) << 16);
                PRIM_WORD(poly->u1) = g_MagicLightningUv[frame].uv1 | (PAGE(1, 768, 0) << 16);
                PRIM_HALF(poly->u2) = g_MagicLightningUv[frame].uv2;
                PRIM_HALF(poly->u3) = g_MagicLightningUv[frame].uv3;
                AddPrim(&g_CurrentDb->ot[g_MagicLightningQuad->otz >> 2], poly);
                poly++;
            }
        }
        if (node->sparkle && !g_BattlePaused) {
            if ((node->sparkle & SPARK_FRAME_MASK) % SPARK_INTERVAL == 0) {
                spark = (KujataLightningEffect*)&g_BattleEffectSlots[BattleEffectRegister(MagicDrawSpark)];
                spark->pos.vx = (g_MagicLightningQuad->v[2].vx + g_MagicLightningQuad->v[3].vx) / 2;
                spark->pos.vy = g_MagicLightningQuad->v[2].vy;
                spark->pos.vz = g_MagicLightningQuad->v[2].vz;
                spark->scale = rand() % 0x1000 + 0x6000;
            }
            node->sparkle = (node->sparkle + 1) | SPARK_ACTIVE;
        }
    }
    g_BattlePrim = poly;
}

// Swings the nodes, the newest first: each takes over the swing of its parent, a little wider, and the first of a
// bolt sways at random.
void MagicMoveLightningNodes(void) {
    KujataLightningNode* node = &g_MagicLightningNodes[g_MagicLightningNodeCount];
    KujataLightningNode* parent;
    KujataLightningSway* sway;
    s32 i;

    for (i = 0; i < g_MagicLightningNodeCount; i++) {
        node--;
        if (node->parent == 0) {
            sway = &g_MagicLightningSways[node->sway];
            sway->angleSpeed += rand() % 512 - 256;
            sway->angleSpeed2 += rand() % 512 - 256;
            sway->radiusSpeed += rand() % 512 - 256;
            sway->radius += (rsin(sway->radiusSpeed) * 256) >> 12;
            sway->widthSpeed += rand() % 32 - 16;
            sway->width += (rsin(sway->widthSpeed) * 256) >> 12;
            node->frame = rand() & BOLT_TEXTURE_MASK;
            node->angle += (rsin(sway->angleSpeed) * 256) >> 12;
            node->angle2 += (rsin(sway->angleSpeed2) * 256) >> 12;
            node->radius = ((rsin(sway->radius) * 250) >> 12) + 250;
            node->width = ((rsin(sway->width) * 150) >> 12) + 1350;
        } else {
            parent = &g_MagicLightningNodes[node->parent];
            node->angle = parent->angle;
            node->angle2 = parent->angle2;
            node->radius = parent->radius + 100;
            node->width = parent->width;
            node->frame = (node->frame & BOLT_TIP) | (parent->frame & BOLT_TEXTURE_MASK);
        }
    }
}

// A bolt of lightning that comes down: two nodes more in each frame. The tenth is on the ground, then the bolt goes
// back a few nodes and grows a branch from there.
void MagicGrowLightning(void) {
    KujataLightningEffect* slot = (KujataLightningEffect*)CURRENT_EFFECT;
    KujataLightningNode* node;
    KujataLightningSway* sway;
    s32 root;
    s32 i;
    s32 back;

    if (g_BattlePaused) {
        return;
    }
    node = &g_MagicLightningNodes[g_MagicLightningNodeCount];
    if (slot->frame == 0) {
        node->parent = 0;
        node->frame = (rand() & BOLT_TEXTURE_MASK) + BOLT_TIP;
        node->sway = g_MagicLightningSwayCount;
        node->x = slot->pos.vx;
        node->y = slot->pos.vy;
        node->z = slot->pos.vz;
        node->angle = node->angle2 = 0;
        node->radius = rand() % 500;
        node->width = rand() % 300 + 1200;
        node->sparkle = 0;
        root = g_MagicLightningNodeCount++;
        node++;
        sway = &g_MagicLightningSways[g_MagicLightningSwayCount++];
        sway->angleSpeed = sway->angleSpeed2 = 0;
        sway->radiusSpeed = 0;
        sway->widthSpeed = 0;
        slot->state = root;
    }
    for (i = 0; i < 2; node++, i++) {
        slot->pos.vx += slot->vel.vx;
        slot->pos.vy += slot->vel.vy;
        slot->pos.vz += slot->vel.vz;
        slot->vel.vx = (slot->vel.vx * 7) >> 3;
        slot->vel.vz = (slot->vel.vz * 7) >> 3;
        node->parent = slot->state;
        node->frame = (rand() & BOLT_TEXTURE_MASK) | BOLT_TIP;
        node->x = slot->pos.vx;
        node->y = slot->pos.vy;
        node->z = slot->pos.vz;
        node->angle = node->angle2 = 0;
        node->radius = rand() % 500;
        node->width = rand() % 300 + 1200;
        node->sparkle = 0;
        g_MagicLightningNodes[slot->state].frame &= BOLT_TEXTURE_MASK;
        slot->state = g_MagicLightningNodeCount++;
        slot->frame++;
        if (slot->frame >= KUJATA_BOLT_SEGMENTS) {
            slot->state = EFFECT_DONE;
            return;
        }
        slot->life--;
        if (slot->life == 0) {
            if (slot->frame == BOLT_GROUND_SEGMENTS) {
                node->frame &= BOLT_TEXTURE_MASK;
                node->sparkle = SPARK_ACTIVE;
            }
            back = rand() % (KUJATA_BOLT_SEGMENTS - slot->frame) + 1;
            for (i = 0; i < back + 1; i++) { // original quirk: reuses outer loop counter i, ending outer loop
                slot->state = g_MagicLightningNodes[slot->state].parent;
            }
            slot->pos.vx = g_MagicLightningNodes[slot->state].x;
            slot->pos.vy = g_MagicLightningNodes[slot->state].y;
            slot->pos.vz = g_MagicLightningNodes[slot->state].z;
            g_MagicLightningTurn->vector.vx =
                slot->pos.vx - g_MagicLightningNodes[g_MagicLightningNodes[slot->state].parent].x;
            g_MagicLightningTurn->vector.vy =
                slot->pos.vy - g_MagicLightningNodes[g_MagicLightningNodes[slot->state].parent].y;
            g_MagicLightningTurn->vector.vz =
                slot->pos.vz - g_MagicLightningNodes[g_MagicLightningNodes[slot->state].parent].z;
            g_MagicLightningTurn->rotation.vy = g_MagicLightningTurn->rotation.vx = 0;
            g_MagicLightningTurn->rotation.vz = rand() % 384 + 128;
            if (g_MagicLightningTurn->vector.vx < 0) {
                g_MagicLightningTurn->rotation.vz = -g_MagicLightningTurn->rotation.vz;
            }
            RotMatrixYXZ(&g_MagicLightningTurn->rotation, &g_MagicLightningTurn->matrix);
            ApplyMatrixSV(&g_MagicLightningTurn->matrix, &g_MagicLightningTurn->vector, &slot->vel);
            slot->life = back;
        }
    }
}

void MagicSpawnLightning(void) {
    KujataLightningEffect* slot = (KujataLightningEffect*)CURRENT_EFFECT;
    KujataLightningEffect* child;
    s32 i;
    s32 radius;

    if (!g_BattlePaused) {
        for (i = 0; i < 2; i++) {
            child = (KujataLightningEffect*)&g_BattleEffectSlots[BattleEffectRegister(MagicGrowLightning)];
            child->pos.vx = child->pos.vz = 0;
            child->pos.vy = -BOLT_HEIGHT;
            g_MagicLightningAngle += (rand() & 0x3FF) + 0x200;
            radius = rand() % 700 + 100;
            child->vel.vx = (radius * rsin(g_MagicLightningAngle)) >> 12;
            child->vel.vy = BOLT_HEIGHT / BOLT_GROUND_SEGMENTS;
            child->vel.vz = (radius * rcos(g_MagicLightningAngle)) >> 12;
            child->life = BOLT_GROUND_SEGMENTS;
            slot->state--;
            if (slot->state == 0) {
                slot->state = EFFECT_DONE;
                return;
            }
        }
        slot->frame++;
    }
}

// Each visible segment contributes two crystal faces. Parent index zero also means "no parent", so
// MagicDrawLightningNodes skips the first segment. Only 139 * 2 of the 280 faces get fresh data here.
void MagicStartGatheringShards(void) {
    SVECTOR unused[KUJATA_NODES]; // the original reserves the stack for it
    SVECTOR* origin;
    SVECTOR* place;
    u16* uv;
    SVECTOR* burst;
    KujataLightningNode* node;
    s32 i;
    s32 j;
    s32 k;
    s32 uvBase;

    // Nothing reads these.
    g_MagicShardSpans[0].vx = 0;
    g_MagicShardSpans[0].vy = -600;
    g_MagicShardSpans[1].vx = 0;
    g_MagicShardSpans[1].vy = 600;
    g_MagicShardSpans[2].vx = -1000;
    g_MagicShardSpans[2].vy = -500;
    g_MagicShardSpans[3].vx = 0;
    g_MagicShardSpans[3].vy = -500;
    origin = g_MagicShardOrigins = (SVECTOR*)g_MagicTimData + KUJATA_SHARDS;
    place = g_MagicShardPlaces = origin + KUJATA_SHARDS;
    g_MagicShardUvs = (KujataShardUv*)(origin + 4 * KUJATA_SHARDS);
    uv = (u16*)g_MagicShardUvs;
    node = g_MagicLightningNodes;
    burst = g_MagicShardBurst;
    for (i = 0; i < g_MagicLightningNodeCount; i++) {
        if (node->parent != 0) {
            for (j = 0; j < 2; j++) {
                origin->vx =
                    node->x + ((rsin(node->angle) * node->radius) >> 12) + ((rsin(node->angle2) * node->radius) >> 12);
                origin->vy = node->y;
                origin->vz =
                    node->z + ((rcos(node->angle) * node->radius) >> 12) + ((rcos(node->angle2) * node->radius) >> 12);
                place->vx = burst->vx + ((origin->vx * 0x400) >> 12);
                place->vy = burst->vy + ((origin->vy * 0x400) >> 12);
                place->vz = burst->vz + ((origin->vz * 0x400) >> 12);
                uvBase = ((g_MagicLightningNodes[i].frame & 3) << 6) | ((g_MagicLightningNodes[i].frame & 4) << 12);
                for (k = 0; k < 3; k++) {
                    *uv++ = uvBase + g_MagicShardUvBase[j][k];
                }
                origin++;
                place++;
                burst++;
            }
        }
        node++;
    }
}
