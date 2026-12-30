#ifndef HOST_DISC_H
#define HOST_DISC_H

#include <common.h>

#define DISC_SECTOR_SIZE 2352
#define DISC_DATA_OFFSET 24 // of the 2048 bytes for programs, or of the 2324 of a movie

// The image of the first track, for what the game does not read through libcd: movies and its own program.
s32 HostDiscOpen(const char* cuePath);
s32 HostDiscIsChd(void);
s32 HostDiscReadSector(s32 sector, u8* data); // all bytes of the sector; 0 = failed
// Finds a file in the root of the disc. Returns its first sector or -1.
s32 HostDiscFindFile(const char* name, u32* size);

// For the change of discs, in src/port/discs.c. Find looks for the image of a disc and tells the player once when there
// is none; Insert puts it into the drive. Both return 0 without it.
s32 HostDiscFind(s32 number);
s32 HostDiscInsert(s32 number);
// Changes the disc while the game runs. 0 = the game reads from it now.
s32 HostDiscChange(s32 number);

#endif
