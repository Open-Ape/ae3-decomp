#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00332734();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern s32 D_006971E0;
extern M2C_UNK D_006B2CE0;

void func_00598D9C(M2C_UNK **arg0) {
    *arg0 = &D_006B2CE0;
    D_006971E0 = 0;
    func_00332734(arg0);
    func_0041A3B0(arg0);
}
