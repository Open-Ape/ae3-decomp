#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_00108280())(M2C_UNK, M2C_UNK);     /* extern */
s32 func_0025F0CC();                                /* extern */
s32 func_0025F14C();                        /* extern */
M2C_UNK func_0025F5DC();             /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK **func_0041B800();                   /* extern */
extern M2C_UNK (**D_0062E984)();

void func_001073B4(s32 arg0) {
    M2C_UNK **temp_v0;
    M2C_UNK *temp_t7;
    s32 temp_s0;

    temp_s0 = func_0025F14C(func_0025F0CC(), arg0);
    temp_v0 = func_0041B800(4);
    func_0025F5DC(temp_v0, temp_s0);
    if (temp_v0 != NULL) {
        temp_t7 = *temp_v0;
        if (temp_t7 != NULL) {
            M2C_FIELD(*temp_t7, void (**)(M2C_UNK *), 4)(temp_t7);
        }
        func_0041A3B0(temp_v0);
    }
}
