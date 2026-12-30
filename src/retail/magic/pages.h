#ifndef RETAIL_MAGIC_PAGES_H
#define RETAIL_MAGIC_PAGES_H

#include <common.h>

#ifndef MAGIC_PAGE_STRIDE
#define MAGIC_PAGE_STRIDE 0xC000
#endif

u8 g_MagicPages[2][HOST_PACKETS(MAGIC_PAGE_STRIDE)]; // for the primitives, one for each display buffer

#endif
