#include "common.h"
#include "m2c_macros.h"

s32 func_0043FBA0();
M2C_UNK EIntr();
void func_0010319C();

void func_0010197C(void) {
    s32 r;

    r = func_0043FBA0();
    func_0010319C();
    if (r != 0) {
        EIntr();
        /* matching device: keeps the last call from becoming a tail jump. */
        __asm__("");
    }
}
