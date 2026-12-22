#include "common.h"
#include "m2c_macros.h"

void **func_0041B800();                      /* extern */
M2C_UNK func_00516E04();            /* extern */

void func_0026CFE0(void ***arg0) {
    void ***var_s1;
    void **temp_v0;
    void **var_s0;
    s32 pad[4];

    var_s1 = arg0;
    temp_v0 = func_0041B800(0xC);
    M2C_FIELD(temp_v0, void **, 0) = NULL;
    var_s0 = temp_v0;
    M2C_FIELD(temp_v0, s32 *, 4) = 0;
    M2C_FIELD(temp_v0, s32 *, 8) = 0;
    func_00516E04(temp_v0, 0x20);
    *var_s1 = var_s0;
    return;
}
