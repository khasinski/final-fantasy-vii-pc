#ifndef ENDING_SCRIPT_H
#define ENDING_SCRIPT_H

// The commands of a script, by their place in g_EndingOpcodeHandlers
#define HALT 0
#define LOAD_FILE(file) 1, file
#define LOAD_FILE_LZS(file) 2, file
#define WAIT_CD 3
#define LOAD_TIM(entry) 4, entry
#define LOAD_TIM_LZS(entry) 5, entry
#define PLAY_MOVIE(id) 6, id
#define WAIT_MOVIE_END 7
#define RESOLUTION(w, h, distance, r, g, b) 8, w, h, distance, r, g, b
#define DISPLAY(on) 9, on
#define WAIT(frames) 10, frames
#define START_FIXED_SPRITES 11
#define STOP_SPRITES 12
#define LOOPING_SPRITE(id, entry) 13, id, entry
#define JUMP_BACK(distance) 14, distance
#define FADE(id, frames, light) 15, id, frames, light
#define VSYNC_MODE(mode) 16, mode
#define START_ROLL 17
#define ROLL_LINE(entry, frame) 18, entry, frame
#define END 19
#define START_MOVING_SPRITES 20
#define SPRITE(id, flags, entry, frame, x, y, z, r, g, b) 21, id, flags, entry, frame, x, y, z, r, g, b
#define HIDE_SPRITE(id) 22, id
#define MOVE_SPRITE(id, x, y, z, speed) 23, id, x, y, z, speed
#define MUSIC(entry) 24, entry
#define WAIT_MOVIE_START 25
#define AKAO(command, param0, param1) 26, command, param0, param1
#define WAIT_MOVIE_FRAME(frame) 27, frame
// Only with RETAIL_ENDING
#define INIT_STARS 28
#define DRAW_STARS 29

// Flags of a sprite that lightens or darkens what is behind it
#define GLOW (s16)(ENDING_SPR_ACTIVE | ENDING_SPR_ADD | ENDING_SPR_SEMITRANS)
#define SHADE (s16)(ENDING_SPR_ACTIVE | ENDING_SPR_SUBTRACT | ENDING_SPR_SEMITRANS)

// A page of the credits which appears, stays and disappears
#define PAGE(entry, frames) LOAD_TIM_LZS(entry), FADE(0, 32, 128), WAIT(frames), FADE(0, 32, 0), WAIT(32)
// A line of the staff roll and the time until the next one
#define LINE(entry, frame, frames) ROLL_LINE(entry, frame), WAIT(frames)
// A letter of "Five hundred years later", the text before the last movie
#define LETTER(id, entry, frame, x, y) \
    SPRITE(id, ENDING_SPR_ACTIVE, entry, frame, x, y, 0, 0, 0, 0), FADE(id, 32, 128)

#endif
