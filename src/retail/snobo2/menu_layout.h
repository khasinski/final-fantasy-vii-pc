#ifndef RETAIL_SNOW_MENU_LAYOUT_H
#define RETAIL_SNOW_MENU_LAYOUT_H

#include "../snobo/region.h"

// Where the texts of the menus are, which depends on how long they are in each language.

// The signs of a run and of a new record: a place on the screen and a size, each of them packed (the texture
// coordinates with their CLUTs are in menu.h, except SNOW_COURSE_RECORD_UV below).
#if defined(RETAIL_PAL_DE)
#define SNOW_TIME_ATTACK_XY 0xFFC8FFA4
#define SNOW_TIME_ATTACK_WH 0x003000B8
#define SNOW_COURSE_RECORD_XY 0xFFD5FF93
#define SNOW_COURSE_RECORD_WH 0x002700DB
#define SNOW_SPEED_UP_XY 0xFFC7FFA8
#define SNOW_SPEED_UP_WH 0x002200B0
#elif defined(RETAIL_PAL_FR)
#define SNOW_TIME_ATTACK_XY 0xFFC8FFA2
#define SNOW_TIME_ATTACK_WH 0x003000BD
#define SNOW_COURSE_RECORD_XY 0xFFD5FF92
#define SNOW_COURSE_RECORD_WH 0x002700DD
#define SNOW_SPEED_UP_XY 0xFFC7FFA8
#define SNOW_SPEED_UP_WH 0x002200B0
#elif defined(SNOW_SPANISH)
#define SNOW_TIME_ATTACK_XY 0xFFC8FFA0
#define SNOW_TIME_ATTACK_WH 0x003000C0
#define SNOW_COURSE_RECORD_XY 0xFFD4FF90
#define SNOW_COURSE_RECORD_WH 0x002800E0
#define SNOW_SPEED_UP_XY 0xFFC7FFA6
#define SNOW_SPEED_UP_WH 0x002200B4
#else
#define SNOW_TIME_ATTACK_XY 0xFFC8FFA2
#define SNOW_TIME_ATTACK_WH 0x003100BC
#define SNOW_COURSE_RECORD_XY 0xFFCBFF92
#define SNOW_COURSE_RECORD_WH 0x004A00E6
#define SNOW_SPEED_UP_XY 0xFFC6FFA6
#define SNOW_SPEED_UP_WH 0x002400B4
#endif

// The translated signs have 16 colors instead of 256, and the lines of the menus leave room for accents.
#ifdef SNOW_TRANSLATED
#define SNOW_SIGN_MODE 0xE1000418
#define SNOW_COURSE_RECORD_UV 0x79C14000
#define SNOW_MENU_LINE 14
#define SNOW_MENU_TOP 8
#else
#define SNOW_SIGN_MODE 0xE1000498
#define SNOW_COURSE_RECORD_UV 0x79C03200
#define SNOW_MENU_LINE 12
#define SNOW_MENU_TOP 6
#endif

// How wide the texts of the menus are.
#if defined(RETAIL_PAL_DE)
#define SNOW_FINISH_WIDTH 48
#define SNOW_PAUSE_WIDTH 48
#define SNOW_GHOST_WIDTH 60
#define SNOW_SURFACE_WIDTH 40
#define SNOW_OPTIONS_WIDTH 64
#elif defined(RETAIL_PAL_FR)
#define SNOW_FINISH_WIDTH 60
#define SNOW_PAUSE_WIDTH 60
#define SNOW_GHOST_WIDTH 56
#define SNOW_SURFACE_WIDTH 38
#define SNOW_OPTIONS_WIDTH 48
#elif defined(SNOW_SPANISH)
#define SNOW_FINISH_WIDTH 58
#define SNOW_PAUSE_WIDTH 62
#define SNOW_GHOST_WIDTH 40
#define SNOW_SURFACE_WIDTH 40
#define SNOW_OPTIONS_WIDTH 60
#else
#define SNOW_FINISH_WIDTH 60
#define SNOW_PAUSE_WIDTH 54
#define SNOW_GHOST_WIDTH 40
#define SNOW_SURFACE_WIDTH 48
#define SNOW_OPTIONS_WIDTH 48
#endif

// The times: the second label and how far the times are from the labels.
#if defined(RETAIL_PAL_DE)
#define SNOW_BEST_LABEL_X 0
#define SNOW_TIMES_X 46
#elif defined(RETAIL_PAL_FR)
#define SNOW_BEST_LABEL_X 0
#define SNOW_TIMES_X 56
#elif defined(SNOW_SPANISH)
#define SNOW_BEST_LABEL_X 1
#define SNOW_TIMES_X 50
#else
#define SNOW_BEST_LABEL_X 0
#define SNOW_TIMES_X 36
#endif

// The speed: the first digit in its text and where the text starts. The German one has the label apart.
#if defined(RETAIL_PAL_DE)
#define SNOW_SPEED_DIGIT 0
#define SNOW_SPEED_X 36
#define SNOW_SPEED_Y 12
#elif defined(RETAIL_PAL_FR)
#define SNOW_SPEED_DIGIT 2
#define SNOW_SPEED_X -18
#define SNOW_SPEED_Y 0
#elif defined(SNOW_SPANISH)
#define SNOW_SPEED_DIGIT 2
#define SNOW_SPEED_X -34
#define SNOW_SPEED_Y 0
#elif defined(SNOW_PAL)
#define SNOW_SPEED_DIGIT 2
#define SNOW_SPEED_X 0
#define SNOW_SPEED_Y 0
#else
#define SNOW_SPEED_DIGIT 1
#define SNOW_SPEED_X 0
#define SNOW_SPEED_Y 0
#endif

// The records: the letter of the course in the title, the columns and the panel.
#if defined(RETAIL_PAL_DE)
#define SNOW_TITLE_COURSE 14
#define SNOW_TITLE_X -47
#define SNOW_RANK_X -40
#define SNOW_RECORD_X -22
#define SNOW_RECORDS_WIDTH 112
#else
#if defined(SNOW_SPANISH)
#define SNOW_TITLE_COURSE 14
#else
#define SNOW_TITLE_COURSE 7
#endif
#if defined(RETAIL_PAL_FR)
#define SNOW_TITLE_X -55
#else
#define SNOW_TITLE_X -50
#endif
#define SNOW_RANK_X -48
#define SNOW_RECORD_X -16
#define SNOW_RECORDS_WIDTH 124
#endif

#endif
