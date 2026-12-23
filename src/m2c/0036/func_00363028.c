#include "common.h"
#include "m2c_macros.h"

void func_001F0268(s32);
s32 func_003704E8(s32);
s32 func_0037052C(s32);

void func_00363028(s32 arg0) {
    if ((func_0037052C(arg0) & 0xFF) != 0) {
        func_001F0268(func_003704E8(arg0));
        /* matching device: keep the last call from becoming a tail jump. */
        __asm__ volatile ("");
    }
}
