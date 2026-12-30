#ifndef RELEASE_H
#define RELEASE_H

// Sizes that differ between the demo and the releases. RETAIL_<release> comes from the build.

#if defined(RETAIL_USA) || defined(RETAIL_JP_INT) || defined(RETAIL_PAL) || defined(RETAIL_PAL_DE) ||                  \
    defined(RETAIL_PAL_FR) || defined(RETAIL_PAL_ES) || defined(RETAIL_PAL_ES_REV1)
#define RETAIL_AFTER_JP // every release after the first Japanese one
#endif

#if defined(RETAIL_AFTER_JP) || defined(RETAIL_JP)
#define FF7_RETAIL
#endif

#ifdef RETAIL_AFTER_JP
#define ENEMY_NAME_SIZE 32
#else
#define ENEMY_NAME_SIZE 16
#endif

// An entry of g_MenuLabels
#if defined(RETAIL_PAL_FR) || defined(RETAIL_PAL_ES) || defined(RETAIL_PAL_ES_REV1)
#define MENU_LABEL_SIZE 20
#elif defined(RETAIL_JP) || defined(RETAIL_AFTER_JP) && !defined(RETAIL_PAL_DE)
#define MENU_LABEL_SIZE 12
#else
#define MENU_LABEL_SIZE 18
#endif

// The localized menus draw into a larger double buffer than the Japanese ones.
#if defined(RETAIL_AFTER_JP) && !defined(RETAIL_JP_INT)
#define MENU_POLY_BUFFER_SIZE 0x3400
#else
#define MENU_POLY_BUFFER_SIZE 0x3000
#endif

#endif
