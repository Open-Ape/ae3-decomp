#include "common.h"

extern void *memset(void *, s32, u32);




/* Fills a block of memory with zeros; the size is in bytes. */
void clearBytes(void *p, u32 n)
{
    memset(p, 0, n);
}
