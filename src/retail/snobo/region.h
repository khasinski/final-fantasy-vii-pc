#ifndef RETAIL_SNOW_REGION_H
#define RETAIL_SNOW_REGION_H

#if defined(RETAIL_PAL) || defined(RETAIL_PAL_DE) || defined(RETAIL_PAL_FR) || defined(RETAIL_PAL_ES) ||               \
    defined(RETAIL_PAL_ES_REV1)
#define SNOW_PAL
#endif

#if defined(RETAIL_PAL_ES) || defined(RETAIL_PAL_ES_REV1)
#define SNOW_SPANISH
#endif

// The European releases in a language other than English.
#if defined(RETAIL_PAL_DE) || defined(RETAIL_PAL_FR) || defined(SNOW_SPANISH)
#define SNOW_TRANSLATED
#endif

#if defined(RETAIL_JP) || defined(RETAIL_JP_INT)
#define SNOW_JAPAN
#endif

#endif
