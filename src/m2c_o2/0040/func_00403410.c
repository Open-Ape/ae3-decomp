#include "common.h"

typedef struct {
    u8 pad[0x808];
    s32 arr[0x400];
} Sg2Tbl;

s32 func_004030E8(s32);
s32 func_0043FBA0();
s32 func_004037C0(s32);
s32 EIntr();
extern Sg2Tbl D_0074FDC0;

s32 func_00403410(s32 arg0) {
    s32 intr;
    s32 ret;

    func_004030E8(arg0);
    intr = func_0043FBA0();
    func_004037C0(arg0);
    ret = D_0074FDC0.arr[arg0 & 0x3FF];
    if (intr) {
        EIntr();
    }
    return ret;
}
