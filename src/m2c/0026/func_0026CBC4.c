#include "common.h"
#include "m2c_macros.h"

s32 func_00284178();                                /* extern */
M2C_UNK func_00391134();                   /* extern */
M2C_UNK func_00516598();                   /* extern */
M2C_UNK func_00516764();                   /* extern */
M2C_UNK func_005168CC();                   /* extern */
extern M2C_UNK *D_006496F4;

void func_0026CBC4(void) {
    u8 *p;

#ifndef VERSION_SCPS_15096
    if (D_006496F4 == NULL) {
        return;
    }
#endif
    if (func_00284178() != 0) {
        return;
    }
    p = (u8 *)D_006496F4;
    func_00516598(p + 8);
    func_00516764(p + 0x10);
    func_00391134(p + 0x2C);
    func_005168CC(p + 0x24);
}
