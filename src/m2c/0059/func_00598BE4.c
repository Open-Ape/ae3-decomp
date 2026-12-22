#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0031C378();                         /* extern */
M2C_UNK func_00351358();                  /* extern */
M2C_UNK func_0035377C();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern s32 D_00697CF8;
extern M2C_UNK D_006B1BC0;
extern M2C_UNK D_006B2BA8;

static inline __attribute__((always_inline)) void destroy(M2C_UNK **arg0, int release) {
    M2C_UNK **var_s0;
    void *var_s1;

    *arg0 = &D_006B2BA8;
    var_s0 = arg0;
    var_s1 = (u8 *)arg0 + 0x50;
    func_0035377C(var_s1);
    func_0031C378(D_00697CF8);
    func_0035377C(var_s1);
    *var_s0 = &D_006B1BC0;
    func_00351358(var_s0);
    if (release)
        func_0041A3B0(var_s0);
    return;
}

void func_00598B7C(M2C_UNK **arg0) {
    destroy(arg0, 0);
}

void func_00598BE4(M2C_UNK **arg0) {
    destroy(arg0, 1);
}
