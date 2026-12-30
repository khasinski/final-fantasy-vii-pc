//! PSYQ=3.3 CC1=2.6.3 COMM=true
#ifdef VERSION_SAMPLER
#include "battle/battle_menu.h"
#else
#include "battle/battle_private.h"
#endif

// Reads one root offset: a flag bit and 7 bits, or 16 bits when the flag is set.
s32 BattleModelAnimReadDynamicFrameOffsBits(u8* data, s32* pos) {
    s32 start;
    s32 bit;
    s32 window;
    s32 flag;

    start = *pos;
    data += start / 8;
    bit = start & 7;
    window = (data[0] << 8) | data[1];
    flag = 1 << (15 - bit);
    if ((window & flag) == 0) {
        *pos = start + 8;
        return (s32)(window << (bit + 1) << 16) >> 25;
    }
    window = (window << 8) | data[2];
    *pos = start + 17;
    return (s32)(window << (bit + 1) << 8) >> 16;
}

#ifdef VERSION_SAMPLER
// Reads one rotation delta in steps of 16: a flag bit (0 for no change), then 4 bits,
// followed by 8 more when those are 0.
s32 BattleModelAnimReadRotBits(u8* data, s32* pos) {
    s32 start;
    s32 offset;
    s32 bit;
    s32 window;
    s32 bits;
    s32 value;
    s32 result;

    start = *pos;
    offset = start;
    if (start < 0) {
        offset = start + 7;
    }
    offset >>= 3;
    do { // keeps bit = start & 7 scheduled before data += offset in cc1 2.6.3
        bit = start & 7;
    } while (0);
    result = 7 - bit;
    data += offset;
    window = *data;
    if (((window >> result) & 1) == 0) {
        *pos = start + 1;
        return 0;
    }
    bits = (window << 8) | data[1];
    value = ((s16)(bits << (bit + 1)) >> 8) & ~0xF;
    if (value == 0) {
        bits = (bits << 8) | data[2];
        *pos = start + 13;
        result = ((u32)(bits << (bit + 5)) >> 12) & 0xFF0;
    } else {
        *pos = start + 5;
        result = value;
    }
    return result;
}
#endif

static s32 BattleModelAnimReadBitStream(u8* data, s32* pos, s32 numBits) {
    s32 bits;
    s32 i;

    bits = 0;
    for (i = 0; i < numBits; i++) {
        bits <<= 1;
        if ((data[*pos / 8] >> (7 - (*pos & 7))) & 1) {
            bits++;
        }
        *pos = *pos + 1;
    }
    bits <<= 32 - numBits;
    bits >>= 32 - numBits;
    return bits;
}

// Reads one rotation delta: a flag bit (0 for no change), a 3-bit size, then a signed value of that
// many bits. Each size goes on where the smaller ones end: size 1 is 1 or -2, size 2 is 2, 3, -3 or -4. Size 0
// stands for -1 and 7 for a full angle.
s16 BattleModelAnimReadPackedRotBits(u8* data, s32* pos, s32 shift) {
    s32 size;
    s32 value;

    if (!BattleModelAnimReadBitStream(data, pos, 1)) {
        return 0;
    }
    size = BattleModelAnimReadBitStream(data, pos, 3) & 7;
    switch (size) {
    case 0:
        return -1 << shift;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        value = BattleModelAnimReadBitStream(data, pos, size);
        if (value >= 0) {
            value += 1 << (size - 1);
        } else {
            value -= 1 << (size - 1);
        }
        return value << shift;
    case 7:
        return BattleModelAnimReadBitStream(data, pos, 12 - shift) << shift;
    }
    return 0;
}

#ifdef VERSION_SAMPLER
// Decodes one frame of an animation into the bones. `pos` is the bit offset into the stream: at 0
// the first frame is read in full, with a byte for each angle, the later ones hold changes. Returns
// the new offset, or 0 at the end of the stream.
s32 BattleModelReadAnimStream(BattleModelSub* bones, s32 pos, s16 numBones, u8* anim) {
    u16 size;
    s32 i;

    size = *(u16*)anim;
    anim += 2;
    if (pos == 0) {
        s32 offset = 6;

        bones->trans.vx = (anim[0] << 8) | anim[1];
        bones->trans.vy = (anim[2] << 8) | anim[3];
        bones->trans.vz = (anim[4] << 8) | anim[5];
        for (i = 0; i < numBones; i++) {
            bones[i].rot.vx = anim[offset++] << 4;
            bones[i].rot.vy = anim[offset++] << 4;
            bones[i].rot.vz = anim[offset++] << 4;
        }
        pos = offset * 8;
    } else {
        bones->trans.vx += BattleModelAnimReadDynamicFrameOffsBits(anim, &pos);
        bones->trans.vy += BattleModelAnimReadDynamicFrameOffsBits(anim, &pos);
        bones->trans.vz += BattleModelAnimReadDynamicFrameOffsBits(anim, &pos);
        for (i = 0; i < numBones; i++) {
            bones[i].rot.vx = (bones[i].rot.vx + BattleModelAnimReadRotBits(anim, &pos)) & 0xFFF;
            bones[i].rot.vy = (bones[i].rot.vy + BattleModelAnimReadRotBits(anim, &pos)) & 0xFFF;
            bones[i].rot.vz = (bones[i].rot.vz + BattleModelAnimReadRotBits(anim, &pos)) & 0xFFF;
        }
    }
    pos = (pos + 7) & ~7;
    return ((u16)(pos / 8) < size) ? pos : 0;
}

// The same for the packed format, where the third byte tells how many low bits the angles leave out.
s32 BattleModelReadPackedAnimStream(BattleModelSub* bones, s32 pos, s16 numBones, u8* anim) {
    u16 size;
    s32 shift;
    s32 i;

    size = *(u16*)anim;
    shift = anim[2];
    anim += 3;
#else
// Decodes one frame of a packed animation into the bones. `pos` is the bit offset into the stream:
// at 0 the first frame is read in full, the later ones hold changes. Returns the new offset, or 0
// at the end of the stream.
s32 BattleModelReadAnimStream(BattleModelSub* bones, s32 pos, s16 numBones, u8* anim) {
    u16 size = ((BattleAnimStream*)anim)->size;
    s32 shift = ((BattleAnimStream*)anim)->shift;
    s32 i;

    anim = ((BattleAnimStream*)anim)->data;
#endif
    if (pos == 0) {
        bones->trans.vx = BattleModelAnimReadBitStream(anim, &pos, 16);
        bones->trans.vy = BattleModelAnimReadBitStream(anim, &pos, 16);
        bones->trans.vz = BattleModelAnimReadBitStream(anim, &pos, 16);
        for (i = 0; i < numBones; i++) {
            bones[i].rot.vx = BattleModelAnimReadBitStream(anim, &pos, 12 - shift) << shift;
            bones[i].rot.vy = BattleModelAnimReadBitStream(anim, &pos, 12 - shift) << shift;
            bones[i].rot.vz = BattleModelAnimReadBitStream(anim, &pos, 12 - shift) << shift;
        }
    } else {
        bones->trans.vx += BattleModelAnimReadDynamicFrameOffsBits(anim, &pos);
        bones->trans.vy += BattleModelAnimReadDynamicFrameOffsBits(anim, &pos);
        bones->trans.vz += BattleModelAnimReadDynamicFrameOffsBits(anim, &pos);
        for (i = 0; i < numBones; i++) {
            bones[i].rot.vx += BattleModelAnimReadPackedRotBits(anim, &pos, shift);
            bones[i].rot.vy += BattleModelAnimReadPackedRotBits(anim, &pos, shift);
            bones[i].rot.vz += BattleModelAnimReadPackedRotBits(anim, &pos, shift);
        }
    }
#ifdef VERSION_SAMPLER
    return ((u16)((pos + 7) / 8) < size) ? pos : 0;
}

// Not used: BattleModelReadAnimFrame makes the same choice.
s32 BattleModelReadAnim(s16 actor, s32 pos, s16 numBones, u8* anim) {
    if (actor < EFFECT_MODEL_SLOT) {
        pos = BattleModelReadAnimStream(g_BattleModels[actor].bones, pos, numBones, anim);
    } else {
        pos = BattleModelReadPackedAnimStream(g_BattleModels[actor].bones, pos, numBones, anim);
    }
    return pos;
}
#else
    return -((u16)((pos + 7) / 8) < size) & pos;
}
#endif
