#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038C18C();                      /* extern */
M2C_UNK func_0041A3B0();                      /* extern */

void func_002A83B4(void *arg0) {
    s128 *var_s0;
    void *var_s1;

    var_s1 = arg0;
    var_s0 = M2C_FIELD(arg0, s128 **, 0x208);
    if (var_s0 == NULL) {
        goto block_2;
    }
    func_0038C18C(var_s0);
    func_0041A3B0(var_s0);
block_2:
    M2C_FIELD(var_s1, s128 **, 0x208) = NULL;
    M2C_FIELD(var_s1, s32 *, 0x204) = 0;
    return;
}
