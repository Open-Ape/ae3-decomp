#include "common.h"
#include "m2c_macros.h"

void free(void *);
M2C_UNK func_0051B638();

void func_0027EE28(void *arg0) {
    s32 p;
    func_0051B638(M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg0, s32 *, 8), 0);
    p = M2C_FIELD(arg0, s32 *, 4);
    if (((M2C_FIELD(arg0, s32 *, 0xC) - p) >> 2) != 0) {
        free((void *)p);
        /* matching device: keeps the last call from becoming a tail jump. */
        __asm__("");
    }
}
