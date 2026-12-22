#include "common.h"
#include "m2c_macros.h"

void func_002A8298(); /* static */

void func_002A8264(void *arg0) {
    void *var_s0;

    var_s0 = arg0;
    func_002A8298(arg0, 1, 0);
    M2C_FIELD(var_s0, s32 *, 0x204) = 3;
    return;
}
