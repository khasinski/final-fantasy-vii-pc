// Included by confu.c and dise.c.

// Frames until something thrown from a height reaches the floor on its way down.
s32 MagicGetFallTime(s32 height, s32 velocity, s32 gravity, s32 floor) {
    s32 time;

    height += velocity;
    velocity += gravity;
    for (time = 0; time < 99; time++) {
        height += velocity;
        velocity += gravity;
        gravity -= gravity >> 4;
        if (height >= floor && velocity > 0) {
            break;
        }
    }
    return time;
}
