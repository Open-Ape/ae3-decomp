#include "common.h"

s32 func_0024EEF4(void *, s32);

u8 *func_002523A4(s32 table, s32 id) {
    s32 offset = id * 4;
    return (u8 *)func_0024EEF4(*(void **)(table + offset + 0x3C), offset);
}
