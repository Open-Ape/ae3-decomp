#include "common.h"
#include "m2c_macros.h"

u32 *malloc();
u32 *malloc_alloc_oom_malloc();

/* Allocates a node and copies the code of a letter and its four corrections into it. */
void *LetterOffsetMap_createNode(s32 arg0, s32 *arg1) {
    u8 *v;
    s32 *p;

    v = (u8 *)malloc(0x24U);
    if (v == NULL) {
        v = (u8 *)malloc_alloc_oom_malloc(0x24U);
    }
    p = (s32 *)(v + 0x10);
    if (p != NULL) {
        M2C_FIELD(v, s32 *, 0x10) = arg1[0];
        M2C_FIELD(v, s32 *, 0x14) = arg1[1];
        M2C_FIELD(v, s32 *, 0x18) = arg1[2];
        M2C_FIELD(v, s32 *, 0x1C) = arg1[3];
        M2C_FIELD(v, s32 *, 0x20) = arg1[4];
    }
    return v;
}
