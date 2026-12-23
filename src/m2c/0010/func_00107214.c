#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_00108280())(M2C_UNK, M2C_UNK);
void *func_00280190();
s32 func_00281870();
s32 func_00281994();
M2C_UNK Octaword_fromText();

void *func_00107214(M2C_UNK *arg0) {
    u8 sp[0x20];
    s32 temp_s1;

    temp_s1 = func_00281994(func_00281870());
    Octaword_fromText(sp, arg0);
    return func_00280190(temp_s1, sp);
}
