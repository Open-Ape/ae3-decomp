#include "common.h"

s32 sceSifFreeSysMemory(s32);

/* matching device: an inlined call that keeps its result in a variable; the call stays a jal with its own epilogue, as in retail. */
static inline s32 freeSysMemory(s32 addr) {
    s32 result = sceSifFreeSysMemory(addr);
    return result;
}

s32 sceSifFreeIopHeap(s32 arg0) {
    s32 result = freeSysMemory(arg0);
    return result;
}
