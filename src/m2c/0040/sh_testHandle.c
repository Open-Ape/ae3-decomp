#include "common.h"
#include "m2c_macros.h"

s32 sh_isValid(s32);
s32 DIntr();
M2C_UNK EIntr();

/* Checks a handle without any effect, because the result is not used; probably left over from an assertion. */
void sh_testHandle(s32 arg0) {
    s32 temp_s0;

    Sg2Mem_checkInit();
    temp_s0 = DIntr();
    sh_isValid(arg0);
    if (temp_s0 != 0) {
        EIntr();
    }
}
