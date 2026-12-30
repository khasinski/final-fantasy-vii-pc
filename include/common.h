#ifndef COMMON_H
#define COMMON_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <psyz.h>

#define LEN(x) ((s32)(sizeof(x) / sizeof(*(x))))
// Sector and size of a file, for the file tables
#define DISC_FILE(name) LBA_##name, SIZE_##name

#include <host/memory.h>
#include <host/sdk.h>

#endif
