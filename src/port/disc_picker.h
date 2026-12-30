#ifndef PORT_DISC_PICKER_H
#define PORT_DISC_PICKER_H

// The system's window for choosing files, for the CUE files of one or more discs at once.

typedef enum { PICKER_OPEN, PICKER_CANCELLED, PICKER_FAILED, PICKER_NO_DISC, PICKER_DONE } PickerResult;

// 0 = there is no window to show it in.
int DiscPickerStart(void);
// To be called until it is not PICKER_OPEN. PICKER_DONE: AddDiscs has the discs.
PickerResult DiscPickerPoll(void);
// Shows it and waits.
PickerResult PickDiscs(void);

#endif
