#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035AB88();           /* extern */
M2C_UNK sprintf();   /* extern */
extern M2C_UNK D_006E8B30;

void *func_002357E0(void *arg0, s32 arg1) {
    u8 sp[0x20];
    sprintf(sp, &D_006E8B30, arg1);
    func_0035AB88(arg0, sp);
    return arg0;
}
