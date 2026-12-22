#include "common.h"
#include "m2c_macros.h"

s32 (***func_0015DCDC(s32, s32))(M2C_UNK);          /* extern */
M2C_UNK func_00164E94();                         /* extern */
M2C_UNK func_00164EF4();                /* extern */
M2C_UNK func_0024B820();          /* extern */
M2C_UNK func_0024B828();                   /* extern */
s32 func_00284178();                                /* extern */
extern s32 D_0063D570;
extern M2C_UNK D_006CDE58;

void func_0049F68C(void) {
    if (func_00284178() == 0) {
        func_0024B820(&D_006CDE58, 0x50E0B040);
        func_00164E94(D_0063D570);
        func_00164EF4(D_0063D570, 0);
        func_00164EF4(D_0063D570, 1);
        func_0024B828(&D_006CDE58);
    }
}
