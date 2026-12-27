#ifndef GAME_SYSTEM_STACK_CHECK_H
#define GAME_SYSTEM_STACK_CHECK_H

#include "common.h"

/*
 * Tells how much of the stack has been used. The start code of the program fills the whole stack (0x60000 bytes at 0x1FA0000)
 * with a pattern; where the pattern is gone, the stack has been. The stack grows downwards, so its last bytes are the ones at
 * the lowest address.
 */

extern "C" {

/* Fills the stack with the pattern. The start code calls it before there is a stack. */
void stackCheck_fill();

/* These three are not called in the finished game. */
/* Address and size of the stack; each pointer may be 0. */
void stackCheck_getStack(u8 **start, u8 **size);
/* The most that has been used so far in bytes, in steps of 64. */
s32 stackCheck_getUsedBytes();
/* 1 if the very last 16 bytes of the stack have been used: it was probably too small. */
s32 stackCheck_isOverrun();

}

#endif
