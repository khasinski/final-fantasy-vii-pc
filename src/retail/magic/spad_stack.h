#ifndef RETAIL_MAGIC_SPAD_STACK_H
#define RETAIL_MAGIC_SPAD_STACK_H

// The original runs what is between the two macros with its stack in the scratchpad, for speed.
// The host stack serves as well.
#define SPAD_STACK 0
#define SetSpadStack(address) ((void)(address))
#define ResetSpadStack() ((void)0)

#endif
