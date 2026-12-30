#ifndef RETAIL_MENU_LAYOUT_H
#define RETAIL_MENU_LAYOUT_H

// Sizes that several menus and the main program have in common.

#ifdef RETAIL_PAL_ES_REV1
#define RETAIL_PAL_ES // the second Spanish release has the same menus
#endif

#if !defined(RETAIL_JP) && !defined(RETAIL_JP_INT)
#define MENU_LOCALIZED
#ifdef RETAIL_PAL_DE
#define ELEMENT_NAME_SIZE 12
#else
#define ELEMENT_NAME_SIZE 10
#endif

#if defined(RETAIL_PAL_ES)
#define DISCARD_LABEL_SIZE 40
#elif defined(RETAIL_PAL_FR)
#define DISCARD_LABEL_SIZE 34
#else
#define DISCARD_LABEL_SIZE 36
#endif

#if defined(RETAIL_PAL_FR)
#define MATERIA_LABEL_SIZE 26
#elif defined(RETAIL_PAL_DE)
#define MATERIA_LABEL_SIZE 28
#elif defined(RETAIL_PAL_ES)
#define MATERIA_LABEL_SIZE 30
#else
#define MATERIA_LABEL_SIZE 20
#endif
#endif

#endif
