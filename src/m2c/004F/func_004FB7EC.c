#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B3B8();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
void func_004FB83C();                     /* static */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006AE918;

void func_004FB7EC(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    *arg0 = &D_006AE918;
    var_s0 = arg0;
    func_004FB83C(arg0);
    func_0020B3B8((u8 *)var_s0 + 0xB8);
    func_0020B3B8((u8 *)var_s0 + 0xB0);
    *var_s0 = &D_006A2E98;
    func_0041A3B0(var_s0);
    return;
}
