#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0015A6C4();                      /* extern */
M2C_UNK func_00255498();                      /* extern */
M2C_UNK func_00255838();                            /* extern */
M2C_UNK func_0036EE10();                            /* extern */
M2C_UNK func_0041A3B0();                    /* extern */
extern void *D_00649670;
extern void *D_00649674;
extern void *D_00649678;
extern void *D_006A5AE8;
extern void *D_006ADE10;

void func_004DE49C(void ***arg0) {
    void ***var_s0;

    *arg0 = &D_006ADE10;
    var_s0 = arg0;
    func_00255838();
    func_00255498(D_00649670);
    func_00255498(D_00649678);
    func_00255498(D_00649674);
    func_0036EE10();
    func_0015A6C4((u8 *)var_s0 + 0x64);
    *var_s0 = &D_006A5AE8;
    func_0041A3B0(var_s0);
    return;
}
