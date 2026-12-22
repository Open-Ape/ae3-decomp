#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00164FA4(s32);                         /* extern */
M2C_UNK func_00168814();                            /* extern */
M2C_UNK func_0024B820(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK func_0024B828(M2C_UNK *);                   /* extern */
extern u8 D_00635548;
extern s32 D_0063D570;
extern M2C_UNK D_006CDE68;

void func_0049F710(void) {
    func_0024B820(&D_006CDE68, 0x50E0B040);
    if ((D_00635548 ^ 1) != 0) {
        func_00164FA4(D_0063D570);
        func_00168814();
    }
    func_0024B828(&D_006CDE68);
}
