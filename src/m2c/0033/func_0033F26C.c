#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0024B820();          /* extern */
M2C_UNK func_0024B828();                   /* extern */
void *func_0033F144(void *);                          /* extern */
s32 func_00341A74();                             /* extern */
M2C_UNK func_003431F0();                      /* extern */
M2C_UNK func_003432A8();                      /* extern */
s32 func_00344FBC();                          /* extern */
s32 func_00351218();                          /* extern */
M2C_UNK func_0035127C();                 /* extern */
extern M2C_UNK D_007110B8;

void func_0033F26C(void *arg0) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;

    func_0024B820(&D_007110B8, 0x80FF5F00);
    if (func_00344FBC(M2C_FIELD(arg0, void **, 0x40)) == 0) {
        func_003431F0(M2C_FIELD(arg0, void **, 0x40));
        if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x40), s32 *, 0x7D0) <= 0) {
            temp_v0 = func_00351218(M2C_FIELD(arg0, void **, 0x44));
            if (temp_v0 != 0) {
                func_0035127C(M2C_FIELD(arg0, void **, 0x44), temp_v0);
            }
        }
        temp_v0_2 = (s32)func_0033F144(arg0);
        if (temp_v0_2 != 0) {
            temp_v0_3 = func_00341A74(temp_v0_2);
            if (temp_v0_3 != 0) {
                func_0035127C(M2C_FIELD(arg0, void **, 0x44), temp_v0_3);
            }
        }
        func_003432A8(M2C_FIELD(arg0, void **, 0x40));
    }
    func_0024B828(&D_007110B8);
}
