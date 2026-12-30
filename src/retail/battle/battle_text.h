#ifndef BATTLE_TEXT_H
#define BATTLE_TEXT_H

// The sizes of the words of the battle windows (battle_status_names.inc, battle_*_text.inc).
// Translated texts need wider columns.
#if defined(RETAIL_PAL_DE)
#define STATUS_NAME_SIZE 14
#define HANDICAP_NAME_SIZE 31
#elif defined(RETAIL_PAL_FR)
#define STATUS_NAME_SIZE 20
#define HANDICAP_NAME_SIZE 32
#elif defined(RETAIL_PAL_ES) || defined(RETAIL_PAL_ES_REV1)
#define STATUS_NAME_SIZE 12
#define HANDICAP_NAME_SIZE 39
#elif defined(RETAIL_JP_INT)
#define STATUS_NAME_SIZE 12
#define HANDICAP_NAME_SIZE 17
#else
#define STATUS_NAME_SIZE 10
#define HANDICAP_NAME_SIZE 32
#endif

#if defined(RETAIL_PAL_DE)
#define OTHER_PARTY_PROMPT_SIZE 35
#elif defined(RETAIL_PAL_ES) || defined(RETAIL_PAL_ES_REV1)
#define OTHER_PARTY_PROMPT_SIZE 36
#else
#define OTHER_PARTY_PROMPT_SIZE 34
#endif

#if defined(RETAIL_PAL_DE)
#define HANDICAP_TEXT_SIZE 26
#elif defined(RETAIL_PAL_FR)
#define HANDICAP_TEXT_SIZE 36
#elif defined(RETAIL_PAL_ES) || defined(RETAIL_PAL_ES_REV1)
#define HANDICAP_TEXT_SIZE 27
#else
#define HANDICAP_TEXT_SIZE 22
#endif

#endif
