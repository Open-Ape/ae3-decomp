#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_005DC674();                      /* extern */
extern M2C_UNK *D_006A2E98;
extern M2C_UNK *D_006B5098;

void func_005DC708(M2C_UNK ***arg0) {
    M2C_UNK ***var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006B5098;
    func_005DC674((u8 *)arg0 + 0xB4);
    *var_s0 = &D_006A2E98;
    return;
}
