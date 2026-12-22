#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B628();                            /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern s32 D_006302D4;
extern M2C_UNK D_006A3C78;

void func_0045320C(M2C_UNK **arg0) {
    *arg0 = &D_006A3C78;
    D_006302D4 = 0;
    func_0020B628(arg0);
    func_0041A3B0(arg0);
}
