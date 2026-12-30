#ifndef RETAIL_MAGIC_SCREEN_WAVE_H
#define RETAIL_MAGIC_SCREEN_WAVE_H

// The model in the middle of the screen, wherever the camera looks: a wave (daionpa, jammer2) or a tunnel (osen).
// The first release puts it higher instead of moving the centre of the projection.
#ifdef RETAIL_JP
#define WAVE_TILT 0x420
#define WAVE_Y -400
#else
#define WAVE_TILT 0x400
#define WAVE_Y 0
#endif

#endif
