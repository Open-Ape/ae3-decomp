#include "common.h"
#include "m2c_macros.h"

void free(s32);
M2C_UNK func_00253F20();
void func_0023FFB4(void *);

void func_0023FF28(void *arg0) {
    s32 p;
    func_0023FFB4(arg0);
    func_00253F20((u8 *)arg0 + 0xC);
    p = M2C_FIELD(arg0, s32 *, 0);
    if (((M2C_FIELD(arg0, s32 *, 8) - p) >> 2) != 0) {
        free(p);
        /* matching device: keeps the last call from becoming a tail jump. */
        __asm__("");
    }
}
