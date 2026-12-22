#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00132930();                  /* extern */
s32 func_001329FC();                      /* extern */
s32 (***func_0015DCDC(s32, s32))(M2C_UNK);          /* extern */
M2C_UNK func_0024B820();          /* extern */
s32 func_00281870();                                /* extern */
M2C_UNK func_002819FC();                         /* extern */
M2C_UNK **func_0041B800();                   /* extern */
extern M2C_UNK **D_006A5A98;
extern M2C_UNK D_006C50C8;

void func_00497F70(void) {
    M2C_UNK **temp_v0;

    func_0024B820(&D_006C50C8, 0x80000080);
    if (D_006A5A98 == NULL) {
        temp_v0 = func_0041B800(0x14);
        func_00132930(temp_v0);
        D_006A5A98 = temp_v0;
    }
    if (func_001329FC(D_006A5A98) != 0) {
        func_002819FC(func_00281870());
    }
}
