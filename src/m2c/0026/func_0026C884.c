#include "common.h"
#include "m2c_macros.h"

void **func_0041B800();                      /* extern */

void func_0026C884(void ***arg0) {
    u8 scratch[0x10];
    void ***var_s0;
    void **temp_v0;

    var_s0 = arg0;
    temp_v0 = func_0041B800(0x20);
    *var_s0 = temp_v0;
    M2C_FIELD(temp_v0, s32 *, 4) = 0;
    M2C_FIELD(temp_v0, s32 *, 8) = 0;
    M2C_FIELD(temp_v0, void **, 0) = NULL;
    return;
}
