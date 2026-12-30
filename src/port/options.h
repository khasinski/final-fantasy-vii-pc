#ifndef PORT_OPTIONS_H
#define PORT_OPTIONS_H

// The options menu: Escape stops the game and shows it.

// Before the window exists.
void OptionsInit(void);
// After every blank of the game. Returns when the game may go on; calls onBlank for every blank it waits.
void OptionsRun(void (*onBlank)(void));
int OptionsIsOpen(void);

#endif
