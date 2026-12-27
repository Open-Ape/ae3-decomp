#include "common.h"

typedef struct {
    u8 pad[0x808];
    s32 arr[0x400];
} Sg2Tbl;

s32 Sg2Mem_checkInit(s32);
s32 DIntr();
s32 sh_assertValid(s32);
s32 EIntr();
extern Sg2Tbl D_0074FDC0;

/* Returns the memory block behind a handle of the sound library; halts the program if the handle is not valid. */
s32 sh_getPointer(s32 arg0) {
    s32 intr;
    s32 ret;

    Sg2Mem_checkInit(arg0);
    intr = DIntr();
    sh_assertValid(arg0);
    ret = D_0074FDC0.arr[arg0 & 0x3FF];
    if (intr) {
        EIntr();
    }
    return ret;
}
