#include "common.h"

int printf(const char *fmt, ...);

/* Prints a message and halts the program when an invalid handle was used. */
void sh_haltWithMessage(const char *msg)
{
    printf(msg);
    __asm__ volatile("break 188");
}
