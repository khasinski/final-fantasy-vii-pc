//! PSYQ=3.3 CC1=2.7.2 COMM=true FORCE_ADDR=true

#include "submar.h"

// Angles for one pixel of the compass and for one line of the scale of the pitch.
#define SUB_YAW_SCALE 16
#ifdef RETAIL_JP
#define SUB_PITCH_SCALE 32
#else
#define SUB_PITCH_SCALE 16
#endif
#define SUB_COMPASS_WIDTH 125

// The beam of the right dial runs over six pictures of the texture, one after another, and that of the left one repeats
// its last frames until the sonar starts it anew.
#define SUB_RADAR_FRAMES 40
#define SUB_RADAR_PICTURES 6
#define SUB_WAVE_WIDTH 41
#define SUB_WAVE_LOOP 86
#define SUB_WAVE_END 124

// Sets the number of a digit in the row of digits of a scale.
#define SET_DIGIT(sprite, digit)                                                                   \
    digit = digit * 4 + 0xC8;                                                                      \
    (sprite).u0 = digit

// The place of a digit of the clock in the texture.
#define CLOCK_DIGIT_U(digit) ((digit) * 8 + 0x78)

// The word of a sprite with its colour and its command.
#define SPRITE_COLOR(sprite) WORD((sprite).r0)

// Counts a frame counter up, from the end back to the first frame.
#define NEXT_FRAME(value, counter, first, end)                                                     \
    value = counter + 1;                                                                           \
    if (value >= end) {                                                                            \
        value = first;                                                                             \
    }                                                                                              \
    counter = value

// Brings the instruments up to date: depth, speed, compass, pitch, hull, dials, lamps, tubes and clock.
void SubUpdateHud(void) {
    s32 value;
    s32 u; // of the compass; declared in its block the code differs

    {
        s32 depth;
        s32 tens;
        s32 hundreds;
        s32 thousands;
        s32 y;

        depth = g_SubPlayer.pos.vy >> 12;
        y = depth * 11 / 100;
        value = y - 115;
        g_SubDepthReadout.pointer.y0 = value;
        value = y - 112;
        g_SubDepthReadout.digits[0].y0 = value;
        g_SubDepthReadout.digits[1].y0 = value;
        g_SubDepthReadout.digits[2].y0 = value;
        g_SubDepthReadout.digits[3].y0 = value;
        value = depth / 10;
        tens = value;
        value = depth - tens * 10;
        SET_DIGIT(g_SubDepthReadout.digits[3], value);
        value = tens / 10;
        hundreds = value;
        value = tens - hundreds * 10;
        SET_DIGIT(g_SubDepthReadout.digits[2], value);
        value = hundreds / 10;
        thousands = value;
        value = hundreds - thousands * 10;
        SET_DIGIT(g_SubDepthReadout.digits[1], value);
        value = thousands / 10;
        value = thousands - value * 10;
        SET_DIGIT(g_SubDepthReadout.digits[0], value);
    }
    {
        s32 n; // percent of the speed in the file of the level
        s32 rest;

        value = g_SubPlayer.speed * 64 / (g_SubPlayerStart.speed * 2);
        n = g_SubPlayer.speed * 200 / (g_SubPlayerStart.speed * 2);
        value = -51 - value;
        g_SubSpeedReadout.pointer.y0 = value;
        value += 3;
        g_SubSpeedReadout.digits[0].y0 = value;
        g_SubSpeedReadout.digits[1].y0 = value;
        g_SubSpeedReadout.digits[2].y0 = value;
        g_SubSpeedReadout.digits[3].y0 = value;
        // The sign: ahead, astern or stopped.
        if (n > 0) {
            g_SubSpeedReadout.digits[0].u0 = 0xF0;
        } else if (n < 0) {
            g_SubSpeedReadout.digits[0].u0 = 0xF4;
            n = -n;
        } else {
            g_SubSpeedReadout.digits[0].u0 = 0xF8;
        }
        value = n / 10;
        rest = value;
        value = n - rest * 10;
        n = rest;
        SET_DIGIT(g_SubSpeedReadout.digits[3], value);
        value = n / 10;
        rest = value;
        value = n - rest * 10;
        n = rest;
        SET_DIGIT(g_SubSpeedReadout.digits[2], value);
        value = n / 10;
        value = n - value * 10;
        SET_DIGIT(g_SubSpeedReadout.digits[1], value);
    }
    {
        u = (g_SubPlayer.rot.vy + 0xC00) & (SUB_CIRCLE - 1);
        u /= SUB_YAW_SCALE;
        u = (u + 0xCB) & 0xFF;
        value = 256 - u;
        if (value >= SUB_COMPASS_WIDTH) {
            g_SubCompass[0].u0 = u;
            g_SubCompass[0].w = SUB_COMPASS_WIDTH;
            setaddr(&g_SubCompass[0], &g_SubCompass[2]);
        } else {
            g_SubCompass[0].u0 = u;
            g_SubCompass[1].x0 = value - 62;
            g_SubCompass[1].w = SUB_COMPASS_WIDTH - value;
            g_SubCompass[0].w = value;
            g_SubCompass[1].u0 = 0;
            setaddr(&g_SubCompass[0], &g_SubCompass[1]);
        }
    }
    {
        s32 angle;
        s32 titleColor;
        s32 pointerColor;

        angle = g_SubPlayer.rot.vx;
        pointerColor = SUB_SPRITE_BLEND(0x808080);
        if (angle == 0) {
            pointerColor = SUB_SPRITE_BLEND(0xC0C0A0);
        }
        titleColor = SUB_SPRITE_BLEND(0x808080);
        if (angle == 0) {
            titleColor = SUB_SPRITE_COLOR(0x606060);
        }
        angle /= SUB_PITCH_SCALE;
        SPRITE_COLOR(g_SubPitchGauge[0]) = titleColor;
        SPRITE_COLOR(g_SubPitchGauge[3]) = pointerColor;
        g_SubPitchGauge[3].y0 = -48 - angle;
    }
    {
        s32 hp;

        hp = g_SubPlayer.hp;
        if (hp < 0) {
            hp = 0;
        }
        value = hp * 127 / SUB_PLAYER_HP;
        if (value == 0 && hp > 0) {
            value = 1;
        }
        g_SubHullBar.bar.x3 = g_SubHullBar.bar.x1 = value - 63;
        value = hp * 255 / SUB_PLAYER_HP;
        value = (value << 8) | (255 - value);
        WORD(g_SubHullBar.bar.r1) = value;
        WORD(g_SubHullBar.bar.r3) = value;
    }
    {
        u16 uv; // first the number of the picture
        s16 x0, x1;
        u8 u0, u1;
        u8 v, v2;

        value = g_SubRadar.frame + 1;
        uv = g_SubRadar.picture;
        if (value >= SUB_RADAR_FRAMES) {
            value = 0;
            uv++;
            if (uv >= SUB_RADAR_PICTURES) {
                uv = 0;
            }
        }
        x0 = value + 82;
        x1 = value + 90;
        g_SubRadar.picture = uv;
        g_SubRadar.frame = value;
        g_SubRightDial.beam.x0 = x0;
        g_SubRightDial.beam.x2 = x0;
        g_SubRightDial.beam.x1 = x1;
        g_SubRightDial.beam.x3 = x1;
        uv = g_SubRadarTexture[uv];
        u1 = uv;
        u0 = u1 + value;
        u1 += value + 8;
        v = uv >> 8;
        v2 = v + 26;
        g_SubRightDial.beam.u0 = u0;
        g_SubRightDial.beam.u2 = u0;
        g_SubRightDial.beam.u1 = u1;
        g_SubRightDial.beam.u3 = u1;
        g_SubRightDial.beam.v0 = v;
        g_SubRightDial.beam.v1 = v;
        g_SubRightDial.beam.v2 = v2;
        g_SubRightDial.beam.v3 = v2;
    }
    {
        s32 frame;
        s16 x0, x1;
        u8 u0, u1;

        NEXT_FRAME(frame, g_SubWaveFrame, SUB_WAVE_LOOP, SUB_WAVE_END);
        value = frame;
        if (value >= SUB_WAVE_WIDTH) {
            value -= SUB_WAVE_WIDTH;
            if (value >= SUB_WAVE_WIDTH) {
                value -= SUB_WAVE_WIDTH;
                if (value >= SUB_WAVE_WIDTH) {
                    value -= SUB_WAVE_WIDTH;
                }
            }
        }
        x0 = value - 126;
        x1 = value - 122;
        u0 = frame + 112;
        u1 = frame + 116;
        g_SubLeftDial.beam.x0 = x0;
        g_SubLeftDial.beam.x2 = x0;
        g_SubLeftDial.beam.x1 = x1;
        g_SubLeftDial.beam.x3 = x1;
        g_SubLeftDial.beam.u0 = u0;
        g_SubLeftDial.beam.u2 = u0;
        g_SubLeftDial.beam.u1 = u1;
        g_SubLeftDial.beam.u3 = u1;
    }
    NEXT_FRAME(value, g_SubLampFrame, 0, 32);
    value /= 8;
    value = value * 16 + 0x50;
    g_SubLeftLamp[1].u0 = value;
    NEXT_FRAME(value, g_SubRightSignalFrame, 0, 32);
    value /= 8;
    value = value * 24;
    g_SubRightSignal[1].v0 = value;
    NEXT_FRAME(value, g_SubLeftSignalFrame, 0, 16);
    value /= 4;
    value = value * 24 + 0x81;
    g_SubLeftSignal[1].v0 = value;
    {
        s32 i;
        s32 tube;
        u32 color;
        s32 v;

        for (i = 0; i < SUB_TUBES; i++) {
            v = 0x20;
            tube = g_SubPlayer.tubes[i];
            value = tube & SUB_TUBE_FRAMES;
            color = SUB_SPRITE_BLEND(0);
            if (tube & SUB_TUBE_LOADING) {
                value = value * 255 / g_SubTubeTime;
                v = 0x18;
                value = (255 - value) & 0xFF;
                color = value | (value << 8) | (value << 16) | color;
            } else if (tube & SUB_TUBE_READY) {
                color = SUB_SPRITE_BLEND(0xFFFFFF);
                v = 0x10;
            }
            SPRITE_COLOR(g_SubTubeLamps[i + SUB_TUBES]) = color;
            g_SubTubeLamps[i + SUB_TUBES].v0 = v;
        }
    }
    {
        s32 x;
        s32 seconds; // first frames

        seconds = g_SubTimer.left;
        if (seconds < 0) {
            seconds = 0;
        }
        seconds /= 60;
        value = seconds / 600;
        x = CLOCK_DIGIT_U(value);
        seconds -= value * 600;
        g_SubClock[2].u0 = x;
        value = seconds / 60;
        x = CLOCK_DIGIT_U(value);
        seconds -= value * 60;
        g_SubClock[3].u0 = x;
        value = seconds / 10;
        x = CLOCK_DIGIT_U(value);
        seconds -= value * 10;
        g_SubClock[4].u0 = x;
        x = CLOCK_DIGIT_U(seconds);
        g_SubClock[5].u0 = x;
    }
}
