//! PSYQ=3.3 CC1=2.6.3
#include "utagoe.h"
#include "attack_target.h"

s32 g_MagicTargets;
SVECTOR g_MagicCasterPos;
extern SpriteRenderDesc g_MagicNote;

// A note swings up and down on its way from the caster to the targets, grows and fades.
void MagicDrawNote(void) {
    MagicNoteEffect* effect = CURRENT_EFFECT;
    u8 level;
    s32 step;

    if (effect->frame >= 14) {
        level = 0x80 - (effect->frame - 14) * 16;
    } else {
        level = 0x80;
    }
    g_MagicNote.color.r = g_MagicNote.color.g = g_MagicNote.color.b = level;
    BattleSetBillboardMatrix(&effect->pos, effect->scale, -(effect->scale >> 2));
    g_MagicPrimBuffer = BattleSpriteAnimAdd(&g_MagicNote, g_CurrentDb->ot, 12, g_MagicPrimBuffer);
    if (effect->frame >= 22) {
        effect->startFrame = EFFECT_DONE;
    }
    if (!g_BattlePaused) {
        effect->pos.vx += effect->velocity.vx;
        effect->pos.vy += effect->velocity.vy;
        effect->pos.vz += effect->velocity.vz;
        step = ((effect->swing * rsin(effect->angle)) >> 12) - effect->pos.pad;
        effect->pos.vy -= step;
        // An original bug: this should keep the place on the sine, not the step. So the note does not follow a sine.
        effect->pos.pad = step;
        effect->swing += effect->swing >> 4;
        effect->angle += effect->velocity.pad;
        if (effect->frame < 13) {
            effect->scale += effect->growth;
        }
        effect->frame++;
    }
}

// Two notes a frame, from the third to the 40th; until the end the stage is up to a quarter darker.
void MagicUpdateSong(void) {
    MagicSongEffect* effect;
    MagicNoteEffect* note;
    VECTOR path;
    s32 x;
    s32 y;
    s32 z;
    s32 random;
    s32 i;
    s16 level;

    if (g_BattlePaused) {
        return;
    }
    effect = (MagicSongEffect*)CURRENT_EFFECT;
    if (effect->frame >= 2 && effect->frame < 40) {
        for (i = 0; i < 2; i++) {
            note = &g_BattleEffectSlots[BattleEffectRegister(MagicDrawNote)];
            note->pos = g_MagicCasterPos;
            note->pos.pad = 0;
            x = effect->pos.vx + rand() % effect->width - effect->radius;
            y = effect->pos.vy - rand() % effect->height + effect->bottom;
            z = effect->pos.vz + rand() % effect->width - effect->radius;
            path.vx = x - g_MagicCasterPos.vx;
            path.vy = y - g_MagicCasterPos.vy;
            path.vz = z - g_MagicCasterPos.vz;
            note->velocity.vx = path.vx / 21;
            note->velocity.vy = path.vy / 21;
            note->velocity.vz = path.vz / 21;
            note->scale = 0;
            random = rand() % 4096 + 2048;
            note->growth = ((effect->scale * random) >> 12) / 13;
            note->swing = SquareRoot0(VectorNormal(&path, &path)) >> 5;
            note->angle = note->velocity.pad = rand() % 96 + 220;
        }
    }
    if (effect->frame < 8) {
        g_BattleStageTint.color.r = g_BattleStageTint.color.g = g_BattleStageTint.color.b = 0;
        level = effect->frame * 128;
    } else if (effect->frame >= 52) {
        level = 0x400 - (effect->frame - 52) * 128;
        if (level < 0) {
            level = 0;
        }
    } else {
        level = 0x400;
    }
    if (effect->frame == 53) {
        HIT_TARGETS();
    }
    if (effect->frame >= 60) {
        level = 0;
        effect->startFrame = EFFECT_DONE;
    }
    g_BattleStageTint.level = level;
    effect->frame++;
}

// Runs once: takes the place of the caster and sets the box around the targets.
void MagicBeginAnimation(void) {
    MagicSongEffect* effect = (MagicSongEffect*)CURRENT_EFFECT;
    s32 half;

    effect->startFrame = EFFECT_DONE;
    BattleGetPartPosition(g_MagicCaster, FIRST_BONE(g_MagicCaster), &g_MagicCasterPos);
    effect = (MagicSongEffect*)&g_BattleEffectSlots[BattleEffectRegister(MagicUpdateSong)];
    BattleEntityGetCenter(g_MagicTargets, &effect->pos);
    effect->pos.vy = -1536;
    effect->radius = 2560;
    effect->width = 5120;
    effect->scale = 2621;
    half = -(effect->pos.vy >> 1);
    effect->bottom = half;
    effect->height = half * 3;
    effect->bottom <<= 1;
}

void MagicStart(s32 targets, s32 caster) {
    START_PAGE_TASK();
    BattleSetLoadTimToVram(g_MagicTexture, 0, 0, 0);
    BattleEffectRegister(MagicBeginAnimation);
    g_MagicTargets = targets;
    g_MagicCaster = caster;
    BattleAkaoCommand(AKAO_PLAY_SOUND, BattleEntityGetStereoPan(targets), 0x16F);
}
