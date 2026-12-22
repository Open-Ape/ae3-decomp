#include "common.h"
#include "m2c_macros.h"

s32 func_00281870();                                /* extern */
M2C_UNK func_002819B0();                 /* extern */
M2C_UNK func_00287460();                            /* extern */
M2C_UNK func_0035AB88();           /* extern */
extern M2C_UNK D_006F0DC8;

s32 func_0052AE68(void) {
    u8 sp[0x20];
    s32 temp_s0;

    temp_s0 = func_00281870();
    func_0035AB88(sp, &D_006F0DC8);
    func_002819B0(temp_s0, sp);
    func_00287460();
    return 2;
}
