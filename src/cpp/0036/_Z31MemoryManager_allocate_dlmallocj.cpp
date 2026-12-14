// MemoryManager_allocate_dlmalloc(unsigned int): allocation with the default file and function labels.
#include "common.h"

extern "C" {
extern char D_00715728[];
extern char D_007156F0[];
s32 func_0036EDAC(s32 size, void *a, void *b);
}

void *MemoryManager_allocate_dlmalloc(unsigned int size)
{
    return (void *)func_0036EDAC(size, D_00715728, D_007156F0);
}
