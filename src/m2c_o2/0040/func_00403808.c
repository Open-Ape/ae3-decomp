#include "common.h"

void func_004030E8(void);
s32 func_0043FBA0(void);
void EIntr(void);
s32 func_00403408(void);
extern s32 D_0074FDC0[];

s32 func_00403808(s32 id)
{
    s32 ret = 0;
    s32 intr;

    func_004030E8();
    intr = func_0043FBA0();
    if (id != func_00403408() && id >= 0) {
        u32 idx = id & 0x3FF;
        if (idx < 0x200) {
            ret = id == D_0074FDC0[idx + 2];
        }
    }
    if (intr) {
        EIntr();
    }
    return ret;
}
