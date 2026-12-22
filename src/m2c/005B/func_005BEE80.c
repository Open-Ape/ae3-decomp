#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B944();                         /* extern */
M2C_UNK func_0037D6B8();                      /* extern */
M2C_UNK func_0041A3B0();                    /* extern */
extern void *D_006A2E98;
extern void *D_006B43A0;

void func_005BEE80(void ***arg0) {
    void ***var_s0;

    var_s0 = arg0;
    M2C_FIELD(var_s0, void ***, 0) = &D_006B43A0;
    func_0020B944(M2C_FIELD(arg0, s32 *, 0xA8));
    func_0037D6B8((u8 *)var_s0 + 0xAC);
    M2C_FIELD(var_s0, void ***, 0) = &D_006A2E98;
    func_0041A3B0(var_s0);
    return;
}
