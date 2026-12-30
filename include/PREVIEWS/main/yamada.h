#ifndef MAIN_YAMADA_H
#define MAIN_YAMADA_H

#include <common.h>

// Yamada file sectors and battle support routines in yamada.c
s32 SystemGetFileLBA(s32 fileNo);
void SysLoadNextModule(void);
s32 SysCountActiveBits(u32 mask);

#endif
