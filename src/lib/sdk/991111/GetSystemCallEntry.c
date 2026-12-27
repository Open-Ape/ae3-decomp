#include "common.h"

extern u32 *D_006A1E90;
s32 Copy_systemCallTable(void *dst, void *src, s32 n);

u32 GetSystemCallEntry(s32 idx) {
    u32 buf[4];
    Copy_systemCallTable(buf, D_006A1E90 + idx, 4);
    return buf[0];
}
