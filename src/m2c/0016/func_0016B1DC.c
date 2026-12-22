#include "common.h"
#include "m2c_macros.h"

extern s8 D_006A60F0;
extern M2C_UNK D_006CDFD8;

void func_00161F08(void *, s32, void *);
void func_0016B1DC(s8 **arg0, s32 arg1) {
    func_00161F08(arg0, arg1, &D_006CDFD8);
    *arg0 = &D_006A60F0;
    func_0016AF48((u8 *)arg0 + 0x380);
}
