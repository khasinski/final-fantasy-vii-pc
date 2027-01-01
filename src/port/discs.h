#ifndef PORT_DISCS_H
#define PORT_DISCS_H

#include <stddef.h>

// The three discs of the game: where their images are, and which one is in the drive.

#define NUM_DISCS 3

// Puts the first image into the drive and remembers the others. Any disc can be the first. 0 = it cannot be read.
int OpenDiscs(int count, char** cuePaths);
// Without files on the command line: the discs that were chosen last time, the first of them in the drive. 0 = none is left.
int OpenSavedDiscs(void);
// Uses these images from now on, in place of the known ones of the same discs. Returns how many are discs of the game.
int AddDiscs(int count, char** cuePaths);
// Looks for the images that are not known yet.
void FindDiscs(void);
// NULL = not known. For the settings file also a saved one that was not looked at.
const char* GetDiscPath(int number);
const char* GetSavedDiscPath(int number);
void SetSavedDiscPath(int number, const char* path);
int GetDiscInDrive(void); // its number
// The name of the main program of the disc in the drive, NULL = not a supported retail release.
const char* GetProgramName(void);
// The release identifier of the disc in the drive (e.g. "USA", "PAL", "PAL_FR", "PAL_DE", "PAL_ES", "PAL_ES_REV1",
// "JP", "JP_INT"), or NULL if not recognized.
const char* GetGameVersion(void);
// Puts another number behind every "disc", "disk" or "cd" of a path, from its position "from" on. 0 = there is none.
int NameOtherDisc(const char* path, size_t from, int number, char* result, size_t size);

#endif
