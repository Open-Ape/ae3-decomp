#include "common.h"
#include "m2c_macros.h"

s32 func_00284178();                                /* extern */
void func_004DD508(s32 arg0);                       /* static */

void func_004DD158(void *arg0) {
    if (func_00284178() != 0) {
        return;
    }
    func_004DD508(M2C_FIELD(arg0, s32 *, 4));
}
