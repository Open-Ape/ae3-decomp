#include "common.h"

extern void *memset(void *, s32, u32);




/* Fills memory with zeros; used for the text in which the name of a joint with its number is put together. */
void tie_clearBytes(void *p, u32 n)
{
    memset(p, 0, n);
}
