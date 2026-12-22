#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002B4490();                      /* extern */
M2C_UNK func_0038C18C();                      /* extern */
M2C_UNK func_0038D4FC();                      /* extern */
M2C_UNK func_0041A3B0();                    /* extern */
extern void *D_006A5AE8;
extern void *D_006ADAA8;

void func_004D99F0(void ***arg0) {
    void ***var_s0;
    void *var_s1;

    var_s0 = arg0;
    *var_s0 = &D_006ADAA8;
    var_s1 = (u8 *)var_s0 + 0x10;
    func_0038C18C((u8 *)arg0 + 0x70);
    func_002B4490(var_s1);
    func_0038D4FC(var_s1);
    *var_s0 = &D_006A5AE8;
    func_0041A3B0(var_s0);
    return;
}
