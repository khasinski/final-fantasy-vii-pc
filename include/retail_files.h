// Dispatches to the active release's disc file table. Written by tools/port/gen_versions.py.
#if defined(RETAIL_USA)
#include "versions/USA/retail_files.h"
#elif defined(RETAIL_PAL)
#include "versions/PAL/retail_files.h"
#elif defined(RETAIL_PAL_FR)
#include "versions/PAL_FR/retail_files.h"
#elif defined(RETAIL_PAL_DE)
#include "versions/PAL_DE/retail_files.h"
#elif defined(RETAIL_PAL_ES)
#include "versions/PAL_ES/retail_files.h"
#elif defined(RETAIL_PAL_ES_REV1)
#include "versions/PAL_ES_REV1/retail_files.h"
#elif defined(RETAIL_JP)
#include "versions/JP/retail_files.h"
#elif defined(RETAIL_JP_INT)
#include "versions/JP_INT/retail_files.h"
#else
#error "No RETAIL_* release macro defined"
#endif
