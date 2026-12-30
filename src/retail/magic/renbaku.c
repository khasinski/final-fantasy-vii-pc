//! PSYQ=3.3 CC1=2.6.3
#include "renbaku.h"

#define PUFF_COUNT 311
#define PUFFS_PER_FRAME 4
#define PUFF_FRAMES 8 // the pictures of g_MagicPuff
#define FLIGHT_SPEED 249

typedef struct {
    s16 startFrame;
    s16 frame;
    SVECTOR pos;
    s16 angle;
    s16 spin;
    s16 radius; // the puffs appear in a cube round the blast
    s16 width;  // twice the radius
    s16 size;   // of a puff, before the random factor
    s16 pad16;
    s16 firstPuff; // of the blast: an eighth of how far it sways
    s16 pad1A[3];
} HOST_SLOT MagicBlastEffect;

extern MagicBlastEffect g_BattleEffectSlots[];
SVECTOR g_MagicPuffs[PUFF_COUNT]; // pad: scale

// The puffs of one frame. Each frame takes them 1/32 of the way to the blast, which moves on.
void MagicDrawPuffs(void) {
    MagicBlastEffect* effect = CURRENT_EFFECT;
    VECTOR direction;
    s32 index;
    s32 speed;
    s32 i;

    g_MagicPuff.frameIndex = effect->frame;
    index = effect->firstPuff;
    for (i = 0; i < PUFFS_PER_FRAME; i++) {
        if (!g_BattlePaused) {
            direction.vx = g_MagicCenter.vx - g_MagicPuffs[index].vx;
            direction.vy = g_MagicCenter.vy - g_MagicPuffs[index].vy;
            direction.vz = g_MagicCenter.vz - g_MagicPuffs[index].vz;
            speed = SquareRoot0(VectorNormal(&direction, &direction)) >> 5;
            g_MagicPuffs[index].vx += (speed * direction.vx) >> 12;
            g_MagicPuffs[index].vy += (speed * direction.vy) >> 12;
            g_MagicPuffs[index].vz += (speed * direction.vz) >> 12;
        }
        BattleSetBillboardMatrix(&g_MagicPuffs[index], g_MagicPuffs[index].pad, -(g_MagicPuffs[index].pad >> 3));
        g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicPuff, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
        index++;
        if (index >= PUFF_COUNT) {
            index = 0;
        }
    }
    if (effect->frame >= PUFF_FRAMES - 1) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->frame++;
    }
}

// The blast itself is not drawn: it swings from side to side of the path and leaves puffs behind.
void MagicUpdateBlasts(void) {
    MagicBlastEffect* effect;
    MagicBlastEffect* puffs;
    s32 index;
    s32 scale;
    s32 sine;
    s32 i;
    SVECTOR unused[5]; // the original reserves this space

    if (g_BattlePaused) {
        return;
    }
    effect = CURRENT_EFFECT;
    if (effect->frame >= 2 && effect->frame < 35) {
        index = g_MagicNextPuff;
        puffs = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawPuffs)];
        puffs->firstPuff = index;
        for (i = 0; i < PUFFS_PER_FRAME; i++) {
            scale = rand() % 4096 + 0x800;
            g_MagicPuffs[index].vx = effect->pos.vx + rand() % effect->width - effect->radius;
            g_MagicPuffs[index].vy = effect->pos.vy + rand() % effect->width - effect->radius;
            g_MagicPuffs[index].vz = effect->pos.vz + rand() % effect->width - effect->radius;
            g_MagicPuffs[index].pad = (effect->size * scale) >> 12;
            index++;
            if (index >= PUFF_COUNT) {
                index = 0;
            }
        }
        g_MagicNextPuff = index;
        if ((effect->frame & 3) == 0) {
            BattleAkaoCommand(AKAO_PLAY_SOUND, BattlePositionToStereoPan(&effect->pos), SFX_EXPLOSION);
        }
    }
    if (effect->frame == 37) {
        HIT_TARGETS();
    }
    if (effect->frame >= 43) {
        effect->startFrame = EFFECT_DONE;
    }
    g_MagicPathPos.vx += g_MagicPathStep.vx;
    g_MagicPathPos.vy = 0;
    g_MagicPathPos.vz += g_MagicPathStep.vz;
    sine = rsin(effect->angle);
    index = effect->firstPuff << 3; // how far it sways
    scale = (index * sine) >> 12;
    effect->angle += effect->spin;
    effect->pos.vx = ((scale * g_MagicSideways.vx) >> 12) + g_MagicPathPos.vx;
    effect->pos.vz = ((scale * g_MagicSideways.vz) >> 12) + g_MagicPathPos.vz;
    g_MagicCenter = effect->pos;
    effect->frame++;
}

// The path begins nearer the camera and leads away from it past the targets.
void MagicBeginAnimation(void) {
    MagicBlastEffect* effect;
    SVECTOR start;
    SVECTOR unused[5]; // the original reserves this space
    s32 distance = 0xEA0;
    s32 speed;

    CURRENT_EFFECT->startFrame = EFFECT_DONE;
    effect = &g_BattleEffectSlots[BattleEffectRegister(MagicUpdateBlasts)];
    BattleEntityGetCenter(g_MagicTargets, &effect->pos);
    effect->angle = effect->spin = rand() % 60 + 200;
    effect->radius = 0x360;
    effect->width = 0x6C0;
    effect->size = 0x170A;
    g_MagicFromCamera.vx = effect->pos.vx - g_BattleCameraPos.vx;
    g_MagicFromCamera.vy = 0;
    g_MagicFromCamera.vz = effect->pos.vz - g_BattleCameraPos.vz;
    VectorNormal(&g_MagicFromCamera, &g_MagicFromCamera);
    start.vx = effect->pos.vx - ((g_MagicFromCamera.vx * distance) >> 12);
    start.vy = effect->pos.vy;
    start.vz = effect->pos.vz - ((g_MagicFromCamera.vz * distance) >> 12);
    speed = FLIGHT_SPEED;
    effect->firstPuff = speed;
    g_MagicPathPos = start;
    g_MagicSideways.vx = -g_MagicFromCamera.vz;
    g_MagicSideways.vy = 0;
    g_MagicSideways.vz = g_MagicFromCamera.vx;
    g_MagicPathStep.vx = (g_MagicFromCamera.vx * speed) >> 12;
    g_MagicPathStep.vy = 0;
    g_MagicPathStep.vz = (g_MagicFromCamera.vz * speed) >> 12;
    effect->pos = g_MagicPathPos;
    g_MagicCenter = effect->pos;
}

void MagicStart(s32 targets, s32 caster) {
    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicBeginAnimation);
    g_MagicTargets = targets;
    g_MagicNextPuff = 0;
}
