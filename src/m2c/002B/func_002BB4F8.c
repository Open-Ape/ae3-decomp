#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */
M2C_UNK func_002BAE14(M2C_UNK *);                   /* extern */
M2C_UNK func_002BAF7C(M2C_UNK *);                   /* extern */
extern M2C_UNK D_007406A8;

void func_002BB4F8(s32 arg0, s32 arg1) {
    s32 temp_s0;

    temp_s0 = arg1 ^ 0xFFFF;
    if ((temp_s0 | (arg0 ^ 1)) == 0) {
        func_002BAE14(&D_007406A8);
    }
    if ((temp_s0 | arg0) == 0) {
        func_002BAF7C(&D_007406A8);
    }
}
