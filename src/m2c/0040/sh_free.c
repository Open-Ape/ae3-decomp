#include "common.h"
#include "m2c_macros.h"

M2C_UNK sh_assertValid();
M2C_UNK Sg2MemFree();
s32 DIntr();
M2C_UNK EIntr();
extern s32 D_0074FDC0[];

/* Frees the memory block of a handle and makes its place available again; the handle must be valid. */
void sh_free(s32 arg0) {
    s32 temp_s1;
    u32 temp_s0;

    Sg2Mem_checkInit();
    sh_assertValid(arg0);
    temp_s0 = arg0 & 0x3FF;
    temp_s1 = DIntr();
    Sg2MemFree(D_0074FDC0[temp_s0 + 0x202]);
    work_clear(temp_s0);
    if (temp_s1 != 0) {
        EIntr();
    }
}
