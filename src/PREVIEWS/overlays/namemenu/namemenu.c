//! PSYQ=3.3 CC1=2.7.2
#include "namemenu.h"

#ifdef NAME_MENU_LATIN
#define NAME_LEN 9
#define LATIN_LINES 7
#else
#define NAME_LEN 6
#define LATIN_LINES 5
#define KEYBOARD_COLUMNS 10
#define KEYBOARD_LINES 9
#endif
#define CHOCOBO_NAME_LEN 6
#define NAME_CHOCOBO 9 // the entry after the nine characters

typedef enum {
    KEYBOARD_HIRAGANA,
    KEYBOARD_KATAKANA,
    KEYBOARD_LATIN,
    NUM_KEYBOARDS,
} KeyboardPage;

typedef enum {
    NAME_TABLE_KEYBOARD,
    NAME_TABLE_COMMANDS,
} NameMenuTable;

typedef enum {
#ifndef NAME_MENU_LATIN
    NAME_COMMAND_HIRAGANA,
    NAME_COMMAND_KATAKANA,
    NAME_COMMAND_LATIN,
#endif
    NAME_COMMAND_SPACE,
    NAME_COMMAND_DELETE,
    NAME_COMMAND_ENTER,
    NAME_COMMAND_DEFAULT,
    NUM_NAME_COMMANDS,
} NameCommand;

s32 g_NameFadeLevel = 255;
u8 s_CloudTim[2852]; // from the disc
u8 s_BarretTim[2852]; // from the disc
u8 s_TifaTim[2852]; // from the disc
u8 s_AerithTim[2852]; // from the disc
u8 s_RedXiiiTim[2852]; // from the disc
u8 s_YuffieTim[2852]; // from the disc
u8 s_CaitSithTim[2852]; // from the disc
u8 s_VincentTim[2852]; // from the disc
u8 s_CidTim[2852]; // from the disc
u8 s_ChocoboTim[2852]; // from the disc
// TIM files
u8* g_NamePortraits[10] = {
    s_CloudTim, s_BarretTim, s_TifaTim, s_AerithTim, s_RedXiiiTim, s_YuffieTim, s_CaitSithTim, s_VincentTim, s_CidTim,
    s_ChocoboTim,
};
// By NameCheatId; the last one does nothing
u8 g_CheatNames[6][16] = {
    {0x31, 0x9C, 0x2D, 0x6A, 0x9C, 0x2D, 0xFF} /* "ポップアップ" */,
    {0x7C, 0x16, 0x7D, 0x59, 0x4E, 0x8C, 0xFF} /* "マジますクレ" */,
    {0x54, 0x84, 0x7D, 0x59, 0x4E, 0x8C, 0xFF} /* "サモますクレ" */,
    {0x52, 0x7C, 0x7D, 0x59, 0x4E, 0x8C, 0xFF} /* "コマますクレ" */,
    {0x1A, 0x8E, 0x7D, 0x59, 0x4E, 0x8C, 0xFF} /* "ゼロますクレ" */,
    {0x73, 0x4A, 0x15, 0xCA, 0xB4, 0xE6, 0xFF} /* "なカざＷＡ\xE6" */,
};
#ifdef NAME_MENU_LATIN
u8 g_DefaultNames[10][12] = {
#ifdef RETAIL_PAL_FR
    {0x23, 0x4C, 0x41, 0x44, 0xFF} /* "Clad" */, {0x22, 0x41, 0x52, 0x52, 0x45, 0x54, 0xFF} /* "Barret" */, {0x34, 0x49, 0x46, 0x41, 0xFF} /* "Tifa" */, {0x21, 0x45, 0x52, 0x49, 0x53, 0xFF} /* "Aeris" */, {0x32, 0x4F, 0x55, 0x47, 0x45, 0x00, 0x11, 0x13, 0xFF} /* "Rouge 13" */,
    {0x39, 0x4F, 0x55, 0x46, 0x49, 0x45, 0xFF} /* "Youfie" */, {0x23, 0x41, 0x49, 0x54, 0x00, 0x33, 0x49, 0x54, 0x48, 0xFF} /* "Cait Sith" */, {0x36, 0x49, 0x4E, 0x43, 0x45, 0x4E, 0x54, 0xFF} /* "Vincent" */, {0x23, 0x49, 0x44, 0xFF} /* "Cid" */, {0x23, 0x48, 0x4F, 0x43, 0x4F, 0xFF} /* "Choco" */,
#else
    {0x23, 0x4C, 0x4F, 0x55, 0x44, 0xFF} /* "Cloud" */, {0x22, 0x41, 0x52, 0x52, 0x45, 0x54, 0xFF} /* "Barret" */, {0x34, 0x49, 0x46, 0x41, 0xFF} /* "Tifa" */, {0x21, 0x45, 0x52, 0x49, 0x53, 0xFF} /* "Aeris" */, {0x32, 0x45, 0x44, 0x00, 0x38, 0x29, 0x29, 0x29, 0xFF} /* "Red XIII" */,
    {0x39, 0x55, 0x46, 0x46, 0x49, 0x45, 0xFF} /* "Yuffie" */, {0x23, 0x41, 0x49, 0x54, 0x00, 0x33, 0x49, 0x54, 0x48, 0xFF} /* "Cait Sith" */, {0x36, 0x49, 0x4E, 0x43, 0x45, 0x4E, 0x54, 0xFF} /* "Vincent" */, {0x23, 0x49, 0x44, 0xFF} /* "Cid" */, {0x23, 0x48, 0x4F, 0x43, 0x4F, 0xFF} /* "Choco" */,
#endif
};
// The three keyboard commands are blank, and Cancel follows the four selectable commands.
u8 g_NameCommands[8][COMMAND_LABEL_SIZE] = {
    {0xFF} /* "" */, {0xFF} /* "" */, {0xFF} /* "" */,
#ifdef RETAIL_PAL_FR
    {0x25, 0x53, 0x50, 0x41, 0x43, 0x45, 0xFF} /* "Espace" */, {0x25, 0x46, 0x46, 0x41, 0x43, 0x45, 0x52, 0xFF} /* "Effacer" */, {0x23, 0x48, 0x4F, 0x49, 0x53, 0x49, 0x52, 0xFF} /* "Choisir" */, {0x24, 0x6E, 0x46, 0x41, 0x55, 0x54, 0xFF} /* "Défaut" */, {0x21, 0x4E, 0x4E, 0x55, 0x4C, 0x45, 0x52, 0xFF} /* "Annuler" */,
#elif defined(RETAIL_PAL_DE)
    {0x2C, 0x45, 0x45, 0x52, 0xFF} /* "Leer" */, {0x2C, 0x7A, 0x53, 0x43, 0x48, 0x45, 0x4E, 0xFF} /* "Löschen" */, {0x21, 0x55, 0x53, 0x57, 0x6A, 0x48, 0x4C, 0x45, 0x4E, 0xFF} /* "Auswählen" */, {0x33, 0x54, 0x41, 0x4E, 0x44, 0x41, 0x52, 0x44, 0xFF} /* "Standard" */, {0x21, 0x42, 0x42, 0x52, 0x45, 0x43, 0x48, 0x45, 0x4E, 0xFF} /* "Abbrechen" */,
#elif defined(RETAIL_PAL_ES)
    {0x25, 0x53, 0x50, 0x41, 0x43, 0x49, 0x4F, 0xFF} /* "Espacio" */, {0x25, 0x4C, 0x49, 0x4D, 0x49, 0x4E, 0x41, 0x52, 0xFF} /* "Eliminar" */, {0x33, 0x45, 0x4C, 0x45, 0x43, 0x43, 0x49, 0x4F, 0x4E, 0x41, 0x52, 0xFF} /* "Seleccionar" */, {0x30, 0x52, 0x45, 0x44, 0x45, 0x54, 0x45, 0x52, 0xFF} /* "Predeter" */, {0x23, 0x41, 0x4E, 0x43, 0x45, 0x4C, 0x41, 0x52, 0xFF} /* "Cancelar" */,
#else
    {0x33, 0x50, 0x41, 0x43, 0x45, 0xFF} /* "Space" */, {0x24, 0x45, 0x4C, 0x45, 0x54, 0x45, 0xFF} /* "Delete" */, {0x33, 0x45, 0x4C, 0x45, 0x43, 0x54, 0xFF} /* "Select" */, {0x24, 0x45, 0x46, 0x41, 0x55, 0x4C, 0x54, 0xFF} /* "Default" */, {0x23, 0x41, 0x4E, 0x43, 0x45, 0x4C, 0xFF} /* "Cancel" */,
#endif
};
#define g_NameCommandLabels (g_NameCommands + 3)
#else
u8 g_DefaultNames[10][12] = {
    {0x4E, 0x86, 0x68, 0x26, 0xFF} /* "クラウド" */,
    {0x00, 0x8C, 0x9C, 0x66, 0xFF} /* "バレット" */,
    {0x64, 0xA6, 0x44, 0xA4, 0xFF} /* "ティファ" */,
    {0x6E, 0x6A, 0x88, 0x58, 0xFF} /* "エアリス" */,
    {0x8C, 0x9C, 0x26, 0xE6, 0xFF} /* "レッド\xE6" */,
    {0x92, 0x44, 0xA6, 0xFF} /* "ユフィ" */,
    {0x50, 0x9C, 0x66, 0xCE, 0x56, 0xD0, 0xFF} /* "ケット・シー" */,
    {0x28, 0xA6, 0x98, 0x5A, 0x98, 0x66, 0xFF} /* "ヴィンセント" */,
    {0x56, 0x26, 0xFF} /* "シド" */,
    {0x60, 0xA2, 0x52, 0x08, 0xFF} /* "チョコボ" */,
};
// By NameCommand; the last one is never drawn
u8 g_NameCommandLabels[8][8] = {
    {0x43, 0x87, 0x0B, 0x73, 0xFF} /* "ひらがな" */,
    {0x4A, 0x5E, 0x4A, 0x72, 0xFF} /* "カタカナ" */,
    {0x6F, 0x6D, 0x59, 0x69, 0xFF} /* "えいすう" */,
    {0x58, 0x2F, 0xD0, 0x58, 0xFF} /* "スペース" */,
    {0x55, 0x4F, 0x17, 0xA3, 0xFF} /* "さくじょ" */,
    {0x51, 0x9D, 0x65, 0x6D, 0xFF} /* "けってい" */,
    {0x24, 0x44, 0xAC, 0x8A, 0x66, 0xFF} /* "デフォルト" */,
    {0x91, 0x89, 0x73, 0x71, 0x57, 0xFF} /* "やりなおし" */,
};
#endif

#if defined(__psyz) || !defined(NAME_MENU_LATIN) || !defined(RETAIL_PAL_ES)
u8 g_KeyboardHiragana[92] = {
    107, 109, 105, 111, 113, 165, 167, 169, 171, 173, 75, 77, 79, 81, 83, 11, 13, 15, 17, 19, 85, 87, 89, 91, 93, 21,
    23, 25, 27, 29, 95, 97, 99, 101, 103, 31, 33, 35, 37, 39, 115, 117, 119, 121, 123, 63, 63, 63, 63, 209, 65, 67,
    69, 71, 73, 1, 3, 5, 7, 9, 125, 127, 129, 131, 133, 42, 44, 46, 48, 50, 145, 147, 149, 159, 161, 163, 157, 63,
    61, 62, 135, 137, 139, 141, 143, 151, 155, 153, 174, 175, 0, 0,
};
u8 g_KeyboardKatakana[92] = {
    106, 108, 104, 110, 112, 164, 166, 168, 170, 172, 74, 76, 78, 80, 82, 10, 12, 14, 16, 18, 84, 86, 88, 90, 92, 20,
    22, 24, 26, 28, 94, 96, 98, 100, 102, 30, 32, 34, 36, 38, 114, 116, 118, 120, 122, 215, 216, 223, 224, 208, 64,
    66, 68, 70, 72, 0, 2, 4, 6, 8, 124, 126, 128, 130, 132, 41, 43, 45, 47, 49, 144, 146, 148, 158, 160, 162, 156,
    40, 206, 210, 134, 136, 138, 140, 142, 150, 154, 152, 213, 212, 0, 0,
};
#endif
#ifdef NAME_MENU_LATIN
// The letters are glyph indices, without terminators, in the order of the cursor grid.
u8 g_KeyboardLatin[KEYBOARD_COLUMNS * LATIN_LINES] = {
#if defined(RETAIL_PAL_DE)
    33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 106, // ABCDEFGHIJä
    43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 96, // KLMNOPQRSTÄ
    53, 54, 55, 56, 57, 58, 12, 14, 11, 13, 122, // UVWXYZ,.+-ö
    65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 101, // abcdefghijÖ
    75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 102, // klmnopqrstÜ
    85, 86, 87, 88, 89, 90, 26, 27, 0, 0, 127, // uvwxyz:;  ü
    16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 135, // 0123456789ß
#elif defined(RETAIL_PAL_ES)
    33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 199, 103, // ABCDEFGHIJÁá
    43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 99, 110, // KLMNOPQRSTÉé
    53, 54, 55, 56, 57, 58, 12, 14, 11, 13, 202, 114, // UVWXYZ,.+-Íí
    65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 206, 119, // abcdefghijÓó
    75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 210, 124, // klmnopqrstÚú
    85, 86, 87, 88, 89, 90, 26, 27, 0, 0, 102, 127, // uvwxyz:;  Üü
    16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 100, 118, // 0123456789Ññ
#elif defined(RETAIL_PAL_FR)
    33, 34, 35, 36, 37, 38, 39, 40, 41, 42, // ABCDEFGHIJ
    43, 44, 45, 46, 47, 48, 49, 50, 51, 52, // KLMNOPQRST
    53, 54, 55, 56, 57, 58, 12, 14, 11, 13, // UVWXYZ,.+-
    65, 66, 67, 68, 69, 70, 71, 72, 73, 74, // abcdefghij
    75, 76, 77, 78, 79, 80, 81, 82, 83, 84, // klmnopqrst
    85, 86, 87, 88, 89, 90, 26, 0, 110, 111, // uvwxyz: éè
    16, 17, 18, 19, 20, 21, 22, 23, 24, 25, // 0123456789
#else
    33, 34, 35, 36, 37, 38, 39, 40, 41, 42, // ABCDEFGHIJ
    43, 44, 45, 46, 47, 48, 49, 50, 51, 52, // KLMNOPQRST
    53, 54, 55, 56, 57, 58, 12, 14, 11, 13, // UVWXYZ,.+-
    65, 66, 67, 68, 69, 70, 71, 72, 73, 74, // abcdefghij
    75, 76, 77, 78, 79, 80, 81, 82, 83, 84, // klmnopqrst
    85, 86, 87, 88, 89, 90, 26, 27, 0, 0, // uvwxyz:;
    16, 17, 18, 19, 20, 21, 22, 23, 24, 25, // 0123456789
#endif
};
#if defined(RETAIL_PAL_ES)
// The Spanish menu has no kana tables: both names stand for g_KeyboardLatin. With that name
// alone the compiler would merge the pages, which are never shown.
extern u8 g_KeyboardHiragana[];
extern u8 g_KeyboardKatakana[];
#endif
#else
u8 g_KeyboardLatin[52] = {
    180, 181, 182, 183, 184, 185, 186, 187, 188, 189, 190, 191, 192, 193, 194, 195, 196, 197, 198, 199, 200, 201,
    202, 203, 204, 205, 63, 178, 219, 220, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 207, 211, 63, 63, 214, 63, 63,
    217, 218, 230, 0, 0,
};
#endif
s32 g_NameMenuTable = -1; // the one the cursor is in
s32 g_KeyboardPage = 0;
s32 g_NameCommandLines[7] = {0, 1, 2, 4, 5, 7, 8};
s32 g_NameCharacter = 0;
// Only the records for Cait Sith and Vincent are restored by NameMenuInit.
// These are separate from the names offered by the Default command.
SavePartyMember g_InitialCharacters[12] = {
    {
#ifdef NAME_MENU_RETAIL
        0, 6, 20, 16, 19, 17, 6, 14,
#else
        0, 6, 30, 20, 30, 23, 6, 14,
#endif
        0, 0, 0, 0, 0, 0, 1, 110,
#if defined(RETAIL_JP) || defined(RETAIL_JP_INT)
        {0xFB, 0xD6, 0x5C, 0x8A, 0x16, 0x9E, 0xD0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF} /* 12, "元ソルジャー" */,
#elif defined(NAME_MENU_RETAIL)
        {0x25, 0x58, 0x0D, 0x33, 0x2F, 0x2C, 0x24, 0x29, 0x25, 0x32, 0xFF, 0xFF} /* 12, "Ex-SOLDIER" */,
#else
        {0x23, 0x4C, 0x4F, 0x55, 0x44, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF} /* 12, "Cloud" */,
#endif
#ifdef NAME_MENU_RETAIL
        0, 0, 255, 0, 255, 56,
#else
        0, 2, 255, 0, 255, 56,
#endif
        1, 0, 0, 0, 0,
#ifdef NAME_MENU_RETAIL
        314, 314, 54, 54, 0, 65535, 65535, 610,
#else
        740, 740, 170, 170, 0, 65535, 65535, 610,
#endif
#ifdef NAME_MENU_RETAIL
        {0x00000034, 0x00000032, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},
#else
        {0xFFFFFF34, 0xFFFFFF17, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},
#endif
#ifdef NAME_MENU_RETAIL
        {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},
#else
        {0xFFFFFF32, 0xFFFFFF37, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},
#endif
        35,
    },
    {
#ifdef NAME_MENU_RETAIL
        1, 1, 15, 13, 11, 9, 5, 13,
#else
        1, 1, 24, 18, 16, 12, 5, 13,
#endif
        0, 0, 0, 0, 0, 0, 1, 122,
#if defined(RETAIL_JP) || defined(RETAIL_JP_INT)
        {0x00, 0x8C, 0x9C, 0x66, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF} /* 12, "バレット" */,
#else
        {0x22, 0x41, 0x52, 0x52, 0x45, 0x54, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF} /* 12, "Barret" */,
#endif
#ifdef NAME_MENU_RETAIL
        32, 0, 255, 0, 255, 0,
#else
        32, 2, 255, 0, 255, 0,
#endif
        1, 0, 0, 0, 0,
#ifdef NAME_MENU_RETAIL
        222, 222, 15, 15, 0, 65535, 65535, 10,
#else
        600, 600, 150, 150, 0, 65535, 65535, 10,
#endif
#ifdef NAME_MENU_RETAIL
        {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},
#else
        {0xFFFFFF4E, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},
#endif
#ifdef NAME_MENU_RETAIL
        {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},
#else
        {0xFFFFFF4C, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},
#endif
        0,
    },
    {
#ifdef NAME_MENU_RETAIL
        2, 1, 11, 11, 11, 10, 7, 14,
#else
        2, 1, 17, 15, 15, 14, 7, 14,
#endif
        0, 0, 0, 0, 0, 0, 1, 25,
#if defined(RETAIL_JP) || defined(RETAIL_JP_INT)
        {0x64, 0xA6, 0x44, 0xA4, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF} /* 12, "ティファ" */,
#else
        {0x34, 0x49, 0x46, 0x41, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF} /* 12, "Tifa" */,
#endif
#ifdef NAME_MENU_RETAIL
        16, 0, 255, 0, 255, 0,
#else
        16, 3, 255, 0, 255, 0,
#endif
        1, 0, 0, 0, 0,
#ifdef NAME_MENU_RETAIL
        219, 219, 16, 16, 0, 65535, 65535, 8,
#else
        500, 500, 200, 200, 0, 65535, 65535, 8,
#endif
#ifdef NAME_MENU_RETAIL
        {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},
#else
        {0xFFFFFF55, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},
#endif
#ifdef NAME_MENU_RETAIL
        {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},
#else
        {0xFFFFFF35, 0xFFFFFF17, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},
#endif
        0,
    },
    {
        3, 1, 10, 11, 13, 14, 5, 14,
        0, 0, 0, 0, 0, 0, 1, 20,
#if defined(RETAIL_JP) || defined(RETAIL_JP_INT)
        {0x6E, 0x6A, 0x88, 0x58, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF} /* 12, "エアリス" */,
#else
        {0x21, 0x45, 0x52, 0x49, 0x54, 0x48, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF} /* 12, "Aerith" */,
#endif
        62, 0, 255, 0, 254, 0,
        1, 0, 0, 0, 0,
        177, 177, 23, 23, 0, 65535, 65535, 0,
        {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},
        {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},
        0,
    },
    {
        4, 1, 10, 12, 11, 10, 10, 14,
        0, 0, 0, 0, 0, 0, 1, 106,
#if defined(RETAIL_JP) || defined(RETAIL_JP_INT)
        {0x8C, 0x9C, 0x26, 0xE6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF} /* 12, "レッド\xE6" */,
#elif defined(NAME_MENU_RETAIL)
        {0x32, 0x45, 0x44, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF} /* 12, "Red" */,
#else
        {0x32, 0x45, 0x44, 0xE6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF} /* 12, "Red\xE6" */,
#endif
        48, 3, 255, 0, 255, 0,
        1, 0, 0, 0, 0,
        221, 221, 17, 17, 0, 65535, 65535, 12,
        {0x0003E831, 0x0003E817, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},
        {0x00000025, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},
        0,
    },
    {
        5, 1, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 1, 43,
#if defined(RETAIL_JP) || defined(RETAIL_JP_INT)
        {0x92, 0x44, 0xA6, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF} /* 12, "ユフィ" */,
#else
        {0x39, 0x55, 0x46, 0x46, 0x49, 0x45, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF} /* 12, "Yuffie" */,
#endif
        87, 4, 255, 0, 255, 0,
        1, 0, 0, 0, 0,
        100, 100, 5, 5, 0, 65535, 65535, 0,
        {0x00012C27, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},
        {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},
        0,
    },
    {
        6, 1, 10, 11, 13, 11, 5, 15,
        0, 0, 0, 0, 0, 0, 1, 0,
#if defined(RETAIL_JP) || defined(RETAIL_JP_INT)
        {0x50, 0x9C, 0x66, 0xCE, 0x56, 0xD0, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF} /* 12, "ケット・シー" */,
#else
        {0x23, 0x41, 0x49, 0x54, 0x00, 0x33, 0x45, 0x49, 0x54, 0x48, 0xFF, 0xFF} /* 12, "Cait Seith" */,
#endif
        101, 5, 255, 0, 255, 0,
        1, 0, 0, 0, 0,
        224, 224, 18, 18, 0, 65535, 65535, 14,
        {0x0000002A, 0x001B583A, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},
        {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},
        0,
    },
    {
        7, 1, 9, 10, 11, 11, 5, 14,
        0, 0, 0, 0, 0, 0, 1, 55,
#if defined(RETAIL_JP) || defined(RETAIL_JP_INT)
        {0x28, 0xA6, 0x98, 0x5A, 0x98, 0x66, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF} /* 12, "ヴィンセント" */,
#else
        {0x36, 0x49, 0x4E, 0x43, 0x45, 0x4E, 0x54, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF} /* 12, "Vincent" */,
#endif
        114, 5, 255, 0, 255, 0,
        1, 0, 0, 0, 0,
        178, 178, 18, 18, 0, 65535, 65535, 16,
        {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},
        {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},
        0,
    },
    {
        8, 1, 12, 12, 11, 10, 6, 14,
        0, 0, 0, 0, 0, 0, 1, 63,
#if defined(RETAIL_JP) || defined(RETAIL_JP_INT)
        {0x56, 0x26, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF} /* 12, "シド" */,
#else
        {0x23, 0x49, 0x44, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF} /* 12, "Cid" */,
#endif
        73, 6, 255, 0, 255, 0,
        1, 0, 0, 0, 0,
        223, 223, 15, 15, 0, 65535, 65535, 18,
        {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},
        {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},
        0,
    },
    {
        9, 1, 12, 12, 11, 10, 6, 5,
        0, 0, 0, 0, 0, 0, 1, 0,
        {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF} /* 12, "" */,
        0, 1, 0, 0, 254, 7,
        1, 0, 0, 0, 0,
        140, 140, 4, 4, 0, 65535, 65535, 12,
        {0x0000000A, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},
        {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},
        116,
    },
    {
#if !defined(NAME_MENU_RETAIL) || defined(RETAIL_JP)
        10, 50, 85, 72, 68, 70, 52, 46,
#else
        10, 50, 85, 72, 68, 70, 65, 46,
#endif
        0, 0, 0, 0, 0, 0, 1, 0,
#if defined(RETAIL_JP) || defined(RETAIL_JP_INT)
        {0x5A, 0x44, 0xA6, 0x8E, 0x58, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF} /* 12, "セフィロス" */,
#else
        {0x33, 0x45, 0x50, 0x48, 0x49, 0x52, 0x4F, 0x54, 0x48, 0xFF, 0xFF, 0xFF} /* 12, "Sephiroth" */,
#endif
        127, 6, 8, 0, 255, 0,
        1, 0, 0, 0, 0,
        3840, 3840, 460, 460, 0, 65535, 65535, 320438,
        {0xFFFFFF37, 0xFFFFFF35, 0xFFFFFF33, 0xFFFFFF17, 0xFFFFFF31, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},
        {0xFFFFFF32, 0xFFFFFF17, 0xFFFFFF34, 0xFFFFFF17, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},
        59562,
    },
    {
        255, 255, 255, 255, 255, 255, 255, 255,
        255, 255, 255, 255, 255, 255, 255, 255,
        {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF} /* 12, "" */,
        255, 255, 255, 255, 255, 255,
        65535, 65535, 65535, 65535, 65535,
        65535, 65535, 65535, 65535, 0xFFFFFFFF, 65535, 65535, 0xFFFFFFFF,
        {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},
        {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF},
        0xFFFFFFFF,
    },
};
u8 g_NameEmptyText[4] = {255, 0, 0, 0}; // unused in the original
s32 g_CheatMagicMateria[21] = {MASTER_MAGIC_MATERIA};
s32 g_CheatSummonMateria[16] = {MASTER_SUMMON_MATERIA};
s32 g_CheatCommandMateria[7] = {MASTER_COMMAND_MATERIA};
s32 g_CheatBahamutMateria[2] = {MASTER_BAHAMUT_MATERIA};
OT_TYPE* g_NameOT;
OT_TYPE g_NameOTs[2];
MenuTable g_NameMenuTables[3];
u8 g_NameBuffer[16];
u8 g_NameLength;
DRAWENV g_NameDrawEnvs[2];
DISPENV g_NameDispEnvs[2];
u32 g_NameAvatarClutBackup[AVATAR_CLUT_BACKUP_WORDS];
s32 g_NameBufferIndex;
s32 g_NameFadeState;

#include "../menu_sound.inc"

#define MenuDoFade NameMenuDoFade
#define g_MenuFadeLevel g_NameFadeLevel
#include "../menu_fade.inc"
#undef g_MenuFadeLevel
#undef MenuDoFade

// Test data: 99 of every item, every materia and all characters in the PHS.
// Writes 256 words from Savemap.materia, running past materia[200] through
// yuffie_stolen_materia[48] and pad_b5c[32].
static void FillInventory(void) {
    s32 i;
    s32 id;

    for (i = 0; i < MAX_INVENTORY_COUNT; i++) {
        Savemap.inventory[i] = i | INV_STACK(MAX_INVENTORY_STACK);
    }
    for (i = 0; i < 256; i++) {
        id = i - i / (MATERIA_MASTER_SUMMON + 1) * (MATERIA_MASTER_SUMMON + 1);
        // The ids without a materia, except 22, and Underwater become Elemental.
        Savemap.materia[i] = (id == 46 || id == 47 || id == 45 || id == 38 || id == 63 || id == 66 || id == 67 ||
                              id == MATERIA_UNDERWATER)
                                 ? MATERIA_ELEMENTAL
                                 : id;
    }
    Savemap.materia[0] = MATERIA_RESTORE;
    Savemap.phs_visibility_mask = 0xFFFF;
}

static void RestoreCharacter(s32 id) { Savemap.party[id] = g_InitialCharacters[id]; }

static void SetDefaultName(void) {
    s32 i;

    i = 0;
    g_NameLength = 0;
    for (; i < LEN(g_NameBuffer) - 1; i++) {
        g_NameBuffer[i] = g_DefaultNames[g_NameCharacter][i];
        if (g_DefaultNames[g_NameCharacter][i] == TEXT_END) {
            g_NameBuffer[i + 1] = TEXT_END;
            if (i >= NAME_LEN) {
                g_NameLength = NAME_LEN - 1;
            }
            return;
        }
        g_NameLength++;
    }
}

// SysMenuSetCursorMovement for a table that does not scroll.
#define SET_TABLE(table, columns, rows, wrapX, wrapY)                                                                  \
    (table).column = 0;                                                                                                \
    (table).row = 0;                                                                                                   \
    (table).numColumns = columns;                                                                                      \
    (table).numRowsPerPage = rows;                                                                                     \
    (table).colOffset = 0;                                                                                             \
    (table).rowOffset = 0;                                                                                             \
    (table).numTotalColumns = columns;                                                                                 \
    (table).numTotalRows = rows;                                                                                       \
    (table).wrapModeX = wrapX;                                                                                         \
    (table).wrapModeY = wrapY;                                                                                         \
    (table).scrollAnimX = 0;                                                                                           \
    (table).scrollAnimY = 0;                                                                                           \
    (table).scrolling = SCROLL_NONE

static void NameMenuInit(void) {
    g_NameMenuTable = NAME_TABLE_KEYBOARD;
#ifdef NAME_MENU_LATIN
    g_KeyboardPage = KEYBOARD_LATIN;
#else
    g_KeyboardPage = KEYBOARD_HIRAGANA;
#endif
    SET_TABLE(g_NameMenuTables[NAME_TABLE_KEYBOARD], KEYBOARD_COLUMNS, KEYBOARD_LINES, WRAP_NONE, WRAP_NONE);
    SET_TABLE(g_NameMenuTables[NAME_TABLE_COMMANDS], 1, NUM_NAME_COMMANDS, WRAP_NONE, WRAP_SAME);
    // Young Cloud and Sephiroth have been using these two records.
    if (g_NameCharacter == CHAR_CAITSITH) {
        RestoreCharacter(CHAR_CAITSITH);
    }
    if (g_NameCharacter == CHAR_VINCENT) {
        RestoreCharacter(CHAR_VINCENT);
    }
    if (g_NameCharacter >= 100) {
        g_NameCharacter = NAME_CHOCOBO;
    }
    SysMenuStoreAvatarClutVram(g_NameAvatarClutBackup);
    MENU_LoadTim((u32*)g_NamePortraits[g_NameCharacter], 832, 256, 384, 0);
    SetDefaultName();
}

static s32 GetKeyboardLetter(s32 page, s32 column, s32 line) {
    s32 letter;

    switch (page) {
    case KEYBOARD_HIRAGANA:
        letter = g_KeyboardHiragana[line * KEYBOARD_COLUMNS + column];
        break;
    case KEYBOARD_KATAKANA:
        letter = g_KeyboardKatakana[line * KEYBOARD_COLUMNS + column];
        break;
    case KEYBOARD_LATIN:
        letter = g_KeyboardLatin[line * KEYBOARD_COLUMNS + column];
        break;
    }
    return letter;
}

// In the Latin menus character names have three more slots than chocobo names.
static inline void AppendNameLetter(s32 letter, s32 limit) {
    u8 length = g_NameLength;

    if (length != limit - 1) {
        g_NameLength = length + 1;
        g_NameBuffer[length] = letter;
        g_NameBuffer[g_NameLength] = TEXT_END;
    } else {
        g_NameBuffer[limit - 1] = letter;
        g_NameBuffer[limit] = TEXT_END;
    }
}

static void AppendLetter(s32 letter) {
    if (NAME_LEN == CHOCOBO_NAME_LEN || g_NameCharacter != NAME_CHOCOBO) {
        AppendNameLetter(letter, NAME_LEN);
    } else {
        AppendNameLetter(letter, CHOCOBO_NAME_LEN);
    }
}

static inline void RemoveNameLetter(u8 length, s32 limit) {
    if (length != limit - 1 || g_NameBuffer[length] == TEXT_END) {
        g_NameLength = length - 1;
        g_NameBuffer[g_NameLength] = TEXT_END;
    } else {
        g_NameBuffer[limit - 1] = TEXT_END;
    }
}

static void EraseLetter(void) {
    u8 length = g_NameLength;

    if (length != 0) {
        if (NAME_LEN == CHOCOBO_NAME_LEN || g_NameCharacter != NAME_CHOCOBO) {
            RemoveNameLetter(length, NAME_LEN);
        } else {
            RemoveNameLetter(length, CHOCOBO_NAME_LEN);
        }
    }
}

typedef enum {
    NAME_CHEAT_ITEMS = 0,
    NAME_CHEAT_MAGIC = 1,
    NAME_CHEAT_SUMMON = 2,
    NAME_CHEAT_COMMAND = 3,
    NAME_CHEAT_BAHAMUT = 4,
} NameCheatId;

// Subtracting 0x100 sets the upper 24 bits to 0xFFFFFF (MATERIA_AP_MASTER).
#define MATERIA_MASTERED(id) ((id) - 0x100)

// Gives items or materia when the character has been given a cheat name. Unused in the original.
// A void function compiles to different code.
s32 CheckCheatName(s32 cheat) {
    s32 i;
    s32 j;

    for (i = 0; i < NAME_LEN; i++) {
        if (g_CheatNames[cheat][i] != Savemap.party[g_NameCharacter].name[i]) {
            return 0;
        }
        if (i == NAME_LEN - 1) {
            switch (cheat) {
            case NAME_CHEAT_ITEMS:
                FillInventory();
                break;
            case NAME_CHEAT_MAGIC:
                for (j = 0; j < LEN(g_CheatMagicMateria); j++) {
                    SysMenuAddMateria(MATERIA_MASTERED(g_CheatMagicMateria[j]));
                }
                break;
            case NAME_CHEAT_SUMMON:
                for (j = 0; j < LEN(g_CheatSummonMateria); j++) {
                    SysMenuAddMateria(MATERIA_MASTERED(g_CheatSummonMateria[j]));
                }
                break;
            case NAME_CHEAT_COMMAND:
                for (j = 0; j < LEN(g_CheatCommandMateria); j++) {
                    SysMenuAddMateria(MATERIA_MASTERED(g_CheatCommandMateria[j]));
                }
                break;
            case NAME_CHEAT_BAHAMUT:
                for (j = 0; j < LEN(g_CheatBahamutMateria); j++) {
                    SysMenuAddMateria(MATERIA_MASTERED(g_CheatBahamutMateria[j]));
                }
                break;
            }
        }
    }
    return 0;
}

static inline void DrawNameSlot(s32 x, s32 end, s32 i, s32 flash) {
    if (i == g_NameLength) {
        SysMenuDrawHorizontalLine(x, end, 66, flash ? 0xFFFF00 : 0x808000);
    } else {
        SysMenuDrawHorizontalLine(x, end, 66, 0xFFFFFF);
    }
}

static void NameMenuUpdate(s32 frame) {
    MenuRect win;
    RECT rect;
    s32 i;
    s32 j;
    s32 n;
    s32 x;
#ifdef NAME_MENU_LATIN
    s32 flash;
#else
    s32 color;
#endif

    if (g_NameFadeState == MENU_FADE_IN) {
        if (NameMenuDoFade(-10) == 0) {
            g_NameFadeState = MENU_FADE_ACTIVE;
        }
    } else if (g_NameFadeState == MENU_FADE_OUT) {
        if (NameMenuDoFade(10) == 255) {
            g_NameFadeState = MENU_FADE_DONE;
        }
    }
    if (g_NameFadeState == MENU_FADE_ACTIVE) {
        i = g_NameMenuTables[g_NameMenuTable].column;
        SysMenuHandleButtons(&g_NameMenuTables[g_NameMenuTable]);
        if (g_Pad0KeysRepeat & PAD_L1) {
            PlaySfx(SFX_MENU_CURSOR_MOVE);
#ifndef NAME_MENU_LATIN
            g_KeyboardPage--;
            if (g_KeyboardPage < 0) {
                g_KeyboardPage = NUM_KEYBOARDS - 1;
            }
#endif
        } else if (g_Pad0KeysRepeat & PAD_R1) {
            PlaySfx(SFX_MENU_CURSOR_MOVE);
#ifndef NAME_MENU_LATIN
            g_KeyboardPage = (g_KeyboardPage + 1) % NUM_KEYBOARDS;
#endif
        }
        if (g_KeyboardPage == KEYBOARD_LATIN && g_NameMenuTables[NAME_TABLE_KEYBOARD].row >= LATIN_LINES) {
            g_NameMenuTables[NAME_TABLE_KEYBOARD].row = LATIN_LINES - 1;
        }
        switch (g_NameMenuTable) {
        case NAME_TABLE_KEYBOARD:
#ifdef NAME_MENU_LATIN
            SysMenuDrawCursor(g_NameMenuTables[NAME_TABLE_KEYBOARD].column * 20 + LATIN_X - 28,
                              g_NameMenuTables[NAME_TABLE_KEYBOARD].row * 16 + 100);
#else
            SysMenuDrawCursor(g_NameMenuTables[NAME_TABLE_KEYBOARD].column * 20 + 20,
                              g_NameMenuTables[NAME_TABLE_KEYBOARD].row * 14 + 100);
#endif
            // Leaving the last column to the right goes to the commands.
            if ((g_Pad0KeysRepeat & PAD_RIGHT) && i == g_NameMenuTables[g_NameMenuTable].column &&
                !(g_Pad0Keys & (PAD_UP | PAD_DOWN))) {
                PlaySfx(SFX_MENU_CURSOR_MOVE);
                g_NameMenuTable = NAME_TABLE_COMMANDS;
            } else if (g_Pad0KeysRepeat & PAD_CIRCLE) {
                PlaySfx(SFX_MENU_CURSOR_MOVE);
                AppendLetter(GetKeyboardLetter(g_KeyboardPage, g_NameMenuTables[NAME_TABLE_KEYBOARD].column,
                                               g_NameMenuTables[NAME_TABLE_KEYBOARD].row));
            } else if (g_Pad0KeysRepeat & PAD_CROSS) {
                PlaySfx(SFX_MENU_BACK);
                EraseLetter();
            }
            break;
        case NAME_TABLE_COMMANDS:
#ifdef NAME_MENU_LATIN
            SysMenuDrawCursor(COMMAND_X - 28, g_NameMenuTables[NAME_TABLE_COMMANDS].row * 16 + 155);
#else
            SysMenuDrawCursor(276, g_NameCommandLines[g_NameMenuTables[NAME_TABLE_COMMANDS].row] * 14 + 99);
#endif
            if ((g_Pad0KeysRepeat & PAD_LEFT) && i == g_NameMenuTables[g_NameMenuTable].column) {
                PlaySfx(SFX_MENU_CURSOR_MOVE);
                g_NameMenuTable = NAME_TABLE_KEYBOARD;
            }
            if (g_Pad0KeysRepeat & PAD_CIRCLE) {
                PlaySfx(SFX_MENU_CURSOR_MOVE);
                switch (g_NameMenuTables[g_NameMenuTable].row) {
#ifndef NAME_MENU_LATIN
                case NAME_COMMAND_HIRAGANA:
                    g_KeyboardPage = KEYBOARD_HIRAGANA;
                    break;
                case NAME_COMMAND_KATAKANA:
                    g_KeyboardPage = KEYBOARD_KATAKANA;
                    break;
                case NAME_COMMAND_LATIN:
                    g_KeyboardPage = KEYBOARD_LATIN;
                    break;
#endif
#ifdef NAME_MENU_LATIN
                case NAME_COMMAND_SPACE:
                    AppendLetter(TEXT_SPACE);
                    break;
#else
                case NAME_COMMAND_SPACE:
                    // One of the blank keys.
                    AppendLetter(GetKeyboardLetter(KEYBOARD_HIRAGANA, 8, 4));
                    break;
#endif
                case NAME_COMMAND_DELETE:
                    EraseLetter();
                    break;
                case NAME_COMMAND_ENTER:
                    if (g_NameLength != 0) {
                        i = 0;
                        if (g_NameCharacter != NAME_CHOCOBO) {
                            for (; i < NAME_LEN; i++) {
                                Savemap.party[g_NameCharacter].name[i] = g_NameBuffer[i];
                                // Young Cloud, in Cait Sith's record until he joins.
                                if (g_NameCharacter == CHAR_CLOUD) {
                                    Savemap.party[CHAR_CAITSITH].name[i] = g_NameBuffer[i];
                                }
                            }
                            Savemap.party[g_NameCharacter].name[i] = TEXT_END;
                        } else {
                            for (; i < CHOCOBO_NAME_LEN; i++) {
                                Savemap.memory_bank_3[BANK3_CHOCOBO_NAME + i] = g_NameBuffer[i];
                            }
                            Savemap.memory_bank_3[BANK3_CHOCOBO_NAME + i] = TEXT_END;
                        }
                        g_NameFadeState = MENU_FADE_OUT;
                    }
                    break;
                case NAME_COMMAND_DEFAULT:
                    SetDefaultName();
                    break;
                }
            }
            break;
        }
        if (g_Pad0KeysRepeat & PAD_START) {
            g_NameMenuTable = NAME_TABLE_COMMANDS;
            g_NameMenuTables[NAME_TABLE_COMMANDS].row = NAME_COMMAND_ENTER;
            PlaySfx(SFX_MENU_CURSOR_MOVE);
        }
    }
    // The kana lines keep 10 letters where the keyboard is wider: those releases never show them.
    for (j = 0; j < KEYBOARD_LINES; j++) {
        for (i = 0; i < KEYBOARD_COLUMNS; i++) {
            switch (g_KeyboardPage) {
            case KEYBOARD_HIRAGANA:
                SysMenuDrawSingleFontLetter(i * 20 + 48, j * 14 + 98, g_KeyboardHiragana[j * 10 + i], TEXT_WHITE);
                break;
            case KEYBOARD_KATAKANA:
                SysMenuDrawSingleFontLetter(i * 20 + 48, j * 14 + 98, g_KeyboardKatakana[j * 10 + i], TEXT_WHITE);
                break;
            case KEYBOARD_LATIN:
#ifdef NAME_MENU_LATIN
                if (j < LATIN_LINES) {
                    SysMenuDrawSingleLetter(i * 20 + LATIN_X, j * 16 + 98, TEXT_WHITE,
                                            g_KeyboardLatin[j * KEYBOARD_COLUMNS + i]);
                    setRECT(&rect, 0, 0, 256, 256);
                    SysMenuSetDrawMode(0, 1, FONT_TPAGE(FONT_TPAGE_X) | 0x40, &rect); // blending mode 3
                }
#else
                if (j < LATIN_LINES) {
                    SysMenuDrawSingleFontLetter(i * 20 + 48, j * 14 + 98, g_KeyboardLatin[j * KEYBOARD_COLUMNS + i],
                                                TEXT_WHITE);
                }
#endif
                break;
            }
        }
    }
#ifdef NAME_MENU_LATIN
    setRECT(&rect, 0, 0, 256, 256);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
    for (j = 0; j < NUM_NAME_COMMANDS; j++) {
        SysMenuDrawString(COMMAND_X, j * 16 + 154, g_NameCommandLabels[j], TEXT_WHITE);
    }
    if (g_NameCharacter != NAME_CHOCOBO) {
        i = 0;
        flash = frame & 4;
        n = 111;
        x = 100;
        for (; i < NAME_LEN; i++, x += 13) {
            DrawNameSlot(x, n, i, flash);
            n += 13;
        }
    } else {
        i = 0;
        flash = frame & 4;
        n = 111;
        x = 100;
        for (; i < CHOCOBO_NAME_LEN; i++, x += 13) {
            DrawNameSlot(x, n, i, flash);
            n += 13;
        }
    }
#else
    // The lines after the page names and after the editing commands are blank.
    for (j = 0, n = 0; j < KEYBOARD_LINES; j++) {
        if (j != 3 && j != 6) {
            // j is never negative, but without this test the code differs.
            if (j < 0 || j >= NUM_KEYBOARDS || g_KeyboardPage != j) {
                color = TEXT_WHITE;
            } else {
                color = TEXT_YELLOW;
            }
            SysMenuDraw8widthFont(304, j * 14 + 98, g_NameCommandLabels[n], color);
            n++;
        }
    }
    setRECT(&rect, 0, 0, 256, 256);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
    i = 0;
    j = frame & 4;
    n = 111;
    x = 100;
    for (; i < NAME_LEN; i++, x += 13) {
        DrawNameSlot(x, n, i, j);
        n += 13;
    }
#endif
    i = 0;
    n = TEXT_END;
    x = 100;
    for (; i < NAME_LEN; i++, x += 13) {
        if (g_NameBuffer[i] == n) {
            break;
        }
        SysMenuDrawSingleLetter(x, 52, TEXT_WHITE, g_NameBuffer[i]);
    }
    SysMenuDrawString(32, 14, SysKernGetString(STRING_BATTLE_MESSAGE, MENU_TEXT_ENTER_NAME, KERNEL_NAME), TEXT_WHITE);
    SysMenuDrawAvatar2(22, 36, 48, 48, 0, 0, 48, 48, 0, 0);
    setRECT(&rect, 0, 0, 255, 255);
    SysMenuSetDrawMode(0, 1, MENU_TPAGE(3), &rect);
    SysMenuSetWindowRect(&win, 0, 5, 364, 27);
    SysMenuDrawWindow(&win);
    SysMenuSetWindowRect(&win, 0, 32, 364, 56);
    SysMenuDrawWindow(&win);
    SysMenuSetWindowRect(&win, 0, 88, 284, 136);
    SysMenuDrawWindow(&win);
    SysMenuSetWindowRect(&win, 280, 88, 84, 136);
    SysMenuDrawWindow(&win);
}

// A character that has just been named joins at the party's level, healed.
static void NameMenuExit(void) {
    if (g_NameCharacter != NAME_CHOCOBO && g_NameCharacter != CHAR_CLOUD) {
        JoinParty(&Savemap.party[g_BattleCharIdToCharId[g_NameCharacter]]);
        Savemap.party[g_NameCharacter].curHP = Savemap.party[g_NameCharacter].hp_base;
        Savemap.party[g_NameCharacter].curMP = Savemap.party[g_NameCharacter].mp_base;
    }
    SysMenuRestoreAvatarClutVram(g_NameAvatarClutBackup);
}

// character: 0 to 8, or 100 and up for the chocobo.
void NAMEMENU_Main(s32 character) {
    s32 frame;

    SysMenuCreateDrawenvDispenv(g_NameDrawEnvs, g_NameDispEnvs);
    g_NameCharacter = character;
    g_NameFadeState = MENU_FADE_IN;
    frame = 0;
    NameMenuInit();
    g_NameBufferIndex = 0;
    while (1) {
        InputUpdateKeyStates();
        SysMenuSetPoly(g_MenuPolyBuffers[g_NameBufferIndex]);
        g_NameOT = &g_NameOTs[g_NameBufferIndex];
        ClearOTag(g_NameOT, 1);
        SysMenuSetOtag(g_NameOT);
        NameMenuUpdate(frame);
        if (g_NameFadeState == MENU_FADE_DONE) {
            break;
        }
        DrawSync(0);
        VSync(0);
        PutDispEnv(&g_NameDispEnvs[g_NameBufferIndex]);
        PutDrawEnv(&g_NameDrawEnvs[g_NameBufferIndex]);
        DrawOTag(g_NameOT);
        frame++;
        g_NameBufferIndex ^= 1;
    }
    VSync(0);
    NameMenuExit();
    PutDispEnv(&g_NameDispEnvs[0]);
    PutDrawEnv(&g_NameDrawEnvs[0]);
    VSync(0);
    PutDispEnv(&g_NameDispEnvs[1]);
    PutDrawEnv(&g_NameDrawEnvs[1]);
}
