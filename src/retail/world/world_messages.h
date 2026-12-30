#ifndef WORLD_MESSAGES_H
#define WORLD_MESSAGES_H

#include "world_private.h"

// The messages of the world map, which come from a file for each language.
#if defined(RETAIL_JP)
#define MESSAGES_FILE "messages/ja.inc"
#define MESSAGES_SIZE 0x800
#elif defined(RETAIL_JP_INT)
#define MESSAGES_FILE "messages/ja_int.inc"
#elif defined(RETAIL_PAL_DE)
#define MESSAGES_FILE "messages/de.inc"
#elif defined(RETAIL_PAL_FR)
#define MESSAGES_FILE "messages/fr.inc"
#elif defined(RETAIL_PAL_ES) || defined(RETAIL_PAL_ES_REV1)
#define MESSAGES_FILE "messages/es.inc"
#else
#define MESSAGES_FILE "messages/en.inc"
#endif
#ifndef MESSAGES_SIZE
#define MESSAGES_SIZE 0x1000
#endif
#define NUM_MESSAGES 62

typedef struct {
#define MESSAGE(id, ...) u8 message##id[sizeof((u8[])__VA_ARGS__)];
#include MESSAGES_FILE
#undef MESSAGE
} WorldTexts;

typedef union {
    struct {
        s16 count;
        s16 offsets[NUM_MESSAGES]; // from the start of the file
        WorldTexts texts;
    } list;
    u8 bytes[MESSAGES_SIZE];
} WorldMessageFile;

// The dialog code finds the messages by their distance from the header, so both are in one record.
typedef struct {
    u32 header[2]; // instead of the header of a field script
    WorldMessageFile file;
} WorldMessageBlock;

extern WorldMessageBlock g_WorldMessageBlock;
#define g_WorldMessages g_WorldMessageBlock.header
#define g_WorldMessageFile g_WorldMessageBlock.file

#endif
