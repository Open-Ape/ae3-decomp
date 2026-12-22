#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0033A1D0();                      /* extern */
extern void *D_00697C34;
extern s32 D_006A2E98;
extern s32 D_006B3990;

void func_005B148C(s32 **arg0) {
    s32 **var_s0;

    *arg0 = &D_006B3990;
    var_s0 = arg0;
    D_00697C34 = NULL;
    func_0033A1D0((u8 *)arg0 + 0x58);
    *var_s0 = &D_006A2E98;
    return;
}
