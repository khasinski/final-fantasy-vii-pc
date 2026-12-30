#include <game.h>

typedef struct {
    s16 frameCount;
    s16 partListCount;
    s32 partLists[]; // offsets from the start of the animation. The frames follow.
} SpriteAnimation;

typedef struct {
    u8 pad;
    u8 delay;
    s16 partList;
    s16 originY;
    s16 originX;
} SpriteFrame;

u8* g_SpriteFrameHeader;
u8* g_SpriteFrameParts;

// Looks up a frame of an animation: leaves its header and part list in the variables above and returns the number of
// parts.
s32 SysGetSpriteFrame(void* anim, s32 index) {
    SpriteAnimation* animation = anim;
    SpriteFrame* frame = (SpriteFrame*)&animation->partLists[animation->partListCount] + index;
    s32* parts = (s32*)((u8*)anim + animation->partLists[frame->partList]);

    g_SpriteFrameHeader = (u8*)frame;
    g_SpriteFrameParts = (u8*)(parts + 1);
    return parts[0];
}
