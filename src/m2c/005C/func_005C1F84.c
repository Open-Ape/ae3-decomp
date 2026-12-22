#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00378190();                    /* extern */
M2C_UNK func_00378D08();                      /* extern */
M2C_UNK func_0041A3B0();                    /* extern */
extern void *D_006B4508;

void func_005C1F84(void ***arg0) {
    void ***var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006B4508;
    func_00378D08((u8 *)arg0 + 0x48);
    func_00378190(var_s0);
    func_0041A3B0(var_s0);
    return;
}
