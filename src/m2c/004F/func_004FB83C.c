#include "common.h"
#include "m2c_macros.h"

s32 func_001651E4();                          /* extern */
M2C_UNK func_0016525C();             /* extern */
s32 *func_0016533C();                         /* extern */
M2C_UNK func_002801EC();                    /* extern */
s32 func_00281870();                             /* extern */
s32 func_0028197C();                  /* extern */
M2C_UNK func_0035AB88();        /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006E9C50;

void func_004FB83C(void *arg0) {
    u8 sp[0x20];
    M2C_UNK **temp_t7;
    s32 temp_s0;
    void *temp_s1;

    temp_s1 = arg0 + 0x37C;
    temp_s0 = func_00281870();
    func_0035AB88(sp, &D_006E9C50);
    func_002801EC(func_0028197C(temp_s0, sp), M2C_FIELD(arg0, s32 *, 0x378));
    if (func_001651E4(temp_s1) != 0) {
        *func_0016533C(temp_s1) = 0;
        func_0016525C(temp_s1, 1);
    }
    if (func_001651E4(arg0 + 0x380) != 0) {
        *func_0016533C(temp_s1) = 0;
        func_0016525C(temp_s1, 1);
    }
    temp_t7 = M2C_FIELD(arg0, M2C_UNK ***, 0x354);
    if (temp_t7 != NULL) {
        func_0041A3B0(temp_t7);
    }
    M2C_FIELD(arg0, s32 *, 0x378) = 0;
    M2C_FIELD(arg0, M2C_UNK ***, 0x354) = NULL;
}
