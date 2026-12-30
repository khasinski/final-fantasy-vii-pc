//! PSYQ=3.3 CC1=2.6.3
#include "mortar.h"

// With MORTAR_SINGLE (hakugek2) nothing sets the far colour of the depth cue here: it stays as the last user left it.

// A ball of fire that turns into smoke, at a foot or the mouth of the caster, upright in the plane of the
// attack and tilted by 45 degrees.
void MagicDrawBlast(void) {
    MATRIX view;
    MATRIX rotation;
    s32 flag;
    MagicMortarEffect* effect = CURRENT_EFFECT;
    s16 i;

    for (i = 0; i < 3; i++) {
        view.m[i][0] = view.m[i][1] = view.m[i][2] = 0;
    }
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->pos, (VECTOR*)view.t, &flag);
    view.m[0][0] = view.m[1][1] = view.m[2][2] = 0x3000;
    MulMatrix(&view, &g_BattleWorldView.m);
    RotMatrixYXZ(&effect->velocity, &rotation);
    MulMatrix(&view, &rotation);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicBlast.frameIndex = effect->frame;
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicBlast, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == g_MagicBlastFrames) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// A spark or a splinter, thrown up, that turns in its flight. It fades in the last seven frames.
void MagicDrawShard(void) {
    MATRIX rotation;
    MATRIX view;
    SVECTOR angles;
    s32 flag;
    MagicMortarEffect* effect = CURRENT_EFFECT;
    s16 level;
    s16 i;

    for (i = 0; i < 3; i++) {
        view.m[0][i] = view.m[1][i] = view.m[2][i] = 0;
    }
    level = 8;
    if (effect->frame >= 12) {
        level = 20 - effect->frame;
    }
    angles.vx = angles.vy = 0;
    angles.vz = effect->angle;
    SetRotMatrix(&g_BattleWorldView.m);
    SetTransMatrix(&g_BattleWorldView.m);
    RotTrans(&effect->pos, (VECTOR*)view.t, &flag);
    view.m[0][0] = view.m[1][1] = view.m[2][2] = 0x2000;
    RotMatrixYXZ(&angles, &rotation);
    MulMatrix(&view, &rotation);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicShard.frameIndex = effect->picture % 3;
    g_MagicShard.frames = g_MagicShardAnimations[effect->picture / 3];
    g_MagicShard.color.r = g_MagicShard.color.g = g_MagicShard.color.b = level << 4;
    g_BattlePrim = BattleSpriteAnimAdd(&g_MagicShard, g_CurrentDb->ot, 12, g_BattlePrim);
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        effect->velocity.vy += 20;
        effect->angle += 0x200;
        if (++effect->frame == 20) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// One of five arcs above each other, wider towards the ground, that turn, spread and fade.
// All but the lowest rise.
void MagicDrawArc(void) {
    SVECTOR rotation;
    MATRIX world;
    MATRIX view;
    VECTOR scale;
    MagicMortarEffect* effect = CURRENT_EFFECT;

    rotation.vx = rotation.vz = 0;
    rotation.vy = effect->angle;
    RotMatrixYXZ(&rotation, &world);
    scale.vy = 0x1000;
    scale.vx = scale.vz = effect->width;
    ScaleMatrix(&world, &scale);
    world.t[0] = effect->pos.vx;
    world.t[1] = effect->pos.vy;
    world.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &world, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
#ifndef MORTAR_SINGLE
    SetFarColor(0, 0, 0);
#endif
    g_MagicArc.color = effect->frame * 200;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicArc, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        effect->width += 0x200;
        effect->angle += 0x80;
        effect->pos.vy += effect->velocity.vy;
        if (++effect->frame == 20) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}

// The burst on the ground: a dome and its glow, a flat glow on the ground, and a low ring around the dome that
// grows faster. All turn and fade.
void MagicDrawBurst(void) {
    SVECTOR rotation;
    MATRIX world;
    MATRIX view;
    VECTOR scale;
    MagicMortarEffect* effect = CURRENT_EFFECT;

    rotation.vx = rotation.vz = 0;
    rotation.vy = effect->frame * 64;
    RotMatrixYXZ(&rotation, &world);
    scale.vx = scale.vy = scale.vz = effect->frame * 240 + 0x600;
    ScaleMatrix(&world, &scale);
    world.t[0] = effect->pos.vx;
    world.t[1] = 0;
    world.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &world, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
#ifndef MORTAR_SINGLE
    SetFarColor(0, 0, 0);
#endif
    g_MagicBurst.flags = MODEL_NO_CULL | MODEL_SEMI_TRANS;
    g_MagicBurst.model = g_MagicBurstDomeModel;
    g_MagicBurst.color = 128 - effect->frame * 6;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBurst, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    RotMatrixYXZ(&rotation, &world);
    scale.vx = scale.vy = scale.vz = effect->frame * 320 + 0x800;
    ScaleMatrix(&world, &scale);
    world.t[0] = effect->pos.vx;
    world.t[1] = 0;
    world.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &world, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
#ifdef MORTAR_SINGLE
    RotMatrixYXZ(&rotation, &world);
#endif
    g_MagicBurst.flags = MODEL_NO_CULL | MODEL_SEMI_TRANS;
    g_MagicBurst.model = g_MagicBurstRingModel;
    g_MagicBurst.color = 128 - effect->frame * 6;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBurst, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
#ifndef MORTAR_SINGLE
    RotMatrixYXZ(&rotation, &world);
#endif
    scale.vx = scale.vy = scale.vz = effect->frame * 240 + 0x600;
    ScaleMatrix(&world, &scale);
    world.t[0] = effect->pos.vx;
    world.t[1] = 0;
    world.t[2] = effect->pos.vz;
    CompMatrix(&g_BattleWorldView.m, &world, &view);
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    g_MagicBurst.flags = MODEL_DEPTH_CUE | MODEL_NO_CULL | MODEL_SEMI_TRANS;
    g_MagicBurst.model = g_MagicBurstDomeGlowModel;
    g_MagicBurst.color = effect->frame * 48 + 0xC00;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBurst, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    g_MagicBurst.flags = MODEL_DEPTH_CUE | MODEL_NO_CULL | MODEL_SEMI_TRANS;
    g_MagicBurst.model = g_MagicBurstGroundGlowModel;
    g_MagicBurst.color = effect->frame * 96;
    g_MagicPrimBuffer = BattleModelAddPrims(&g_MagicBurst, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (!g_BattlePaused) {
        if (++effect->frame == 20) {
            effect->startFrame = EFFECT_DONE;
        }
    }
}
