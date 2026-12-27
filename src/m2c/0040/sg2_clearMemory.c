#include "common.h"

extern void *memset(void *, s32, u32);

/* Fills a memory block of the sound library with zeros. */
void sg2_clearMemory(void *p, u32 n)
{
    memset(p, 0, n);
}
