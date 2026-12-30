#ifndef PORT_MEMORY_CARDS_H
#define PORT_MEMORY_CARDS_H

// Keeps the memory cards in one place, whatever the working directory: the folders bu00 (slot 1) and bu10 (slot 2) in the
// folder for the preferences of this program, or in FF7_CARDS. Without a window they stay in the working directory, so
// that tests do not touch the cards of a player.
void UseMemoryCardFolder(void);
const char* MemoryCardFolder(void); // "" = the working directory

#endif
