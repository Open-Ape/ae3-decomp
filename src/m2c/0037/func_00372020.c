#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035AB88(M2C_UNK *, M2C_UNK *);        /* extern */
extern M2C_UNK D_00716A00;
extern M2C_UNK D_00716A18;
extern M2C_UNK D_00745050;
extern M2C_UNK D_00745070;

void func_00372020(s32 arg0, s32 arg1) {
    if (((arg1 ^ 0xFFFF) | (arg0 ^ 1)) == 0) {
        func_0035AB88(&D_00745050, &D_00716A00);
        func_0035AB88(&D_00745070, &D_00716A18);
    }
}
