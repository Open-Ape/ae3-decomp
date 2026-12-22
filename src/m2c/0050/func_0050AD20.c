#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0049C148(void *);                      /* extern */
M2C_UNK func_00626C70(M2C_UNK *);                   /* extern */
M2C_UNK func_00627FC0(void *, M2C_UNK *);           /* extern */

void func_0050AD20(void *arg0) {
    u8 sp[0x10];
    s32 temp_t5;
    s32 temp_t5_2;
    void *temp_t6;
    void *temp_t6_2;
    void *var_s0;
    void *var_s1;

    var_s0 = arg0;
    var_s1 = arg0 + 4;
    temp_t6 = M2C_FIELD(arg0, void **, 4);
    temp_t5 = M2C_FIELD(temp_t6, s32 *, -4);
    M2C_FIELD(temp_t6, s32 *, -4) = (s32) (temp_t5 - 1);
    if (temp_t5 <= 0) {
        func_00627FC0(temp_t6 - 0xC, sp);
    }
    func_00626C70(sp);
    func_0049C148(var_s1);
    temp_t6_2 = M2C_FIELD(var_s0, void **, 0);
    temp_t5_2 = M2C_FIELD(temp_t6_2, s32 *, -4);
    M2C_FIELD(temp_t6_2, s32 *, -4) = (s32) (temp_t5_2 - 1);
    if (temp_t5_2 <= 0) {
        func_00627FC0(temp_t6_2 - 0xC, sp);
    }
    func_00626C70(sp);
    func_0049C148(var_s0);
}
