#include "common.h"

extern u8 D_00635538[];

void *func_0015AAA4(s32 i) {
    D_00635538[i] = 1;
    return (void *)(0x70000000 + (i << 12));
}
