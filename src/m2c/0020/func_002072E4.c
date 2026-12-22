#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038BE04(M2C_UNK *);                   /* extern */
M2C_UNK func_0038BE18(M2C_UNK *);                   /* extern */
extern M2C_UNK D_006477F0;
extern s32 D_0073B248;

void func_002072E4(s32 arg0, s32 arg1) {
    s32 temp_s0;

    temp_s0 = arg1 ^ 0xFFFF;
    if ((temp_s0 | (arg0 ^ 1)) == 0) {
        func_0038BE04(&D_006477F0);
        D_0073B248 = 0;
    }
    if ((temp_s0 | arg0) == 0) {
        func_0038BE18(&D_006477F0);
    }
}
