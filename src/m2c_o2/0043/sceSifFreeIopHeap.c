#include "common.h"

u8 sceSifFreeSysMemory();

s32 sceSifFreeIopHeap(s32 arg0) {
    return sceSifFreeSysMemory(arg0);
}
