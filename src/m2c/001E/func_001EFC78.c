#include "common.h"
#include "m2c_macros.h"

void func_001F0268(s32);
s32 func_003704E8(s32);
int func_003705AC(void);
s32 func_001EFC10(void *, s32);

void func_001EFC78(void *arg0, s32 arg1) {
    s32 temp_s0;

    temp_s0 = func_001EFC10(arg0, arg1);
    if (temp_s0 != func_003705AC()) {
        func_001F0268(func_003704E8(temp_s0));
        /* matching device: keep the last call from becoming a tail jump. */
        __asm__ volatile ("");
    }
}
