#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001E0D74(); /* extern */
s32 func_001E11E8();                       /* extern */
s32 func_003704E8();                             /* extern */
extern M2C_UNK D_00718150;
extern M2C_UNK D_00718158;

void func_003742B0(void *arg0, void *arg1) {
    s32 temp_t6;
    s32 var_s2;
    void *temp_t5;
    void *temp_t6_2;
    void *temp_t7;
    void *var_s0;
    void *var_s1;

    var_s0 = arg1;
    var_s1 = arg0;
    var_s2 = arg1 + 0x20;
    temp_t7 = M2C_FIELD(arg0, void **, 0x30);
    temp_t6 = M2C_FIELD(temp_t7, s32 *, 0x2C);
    temp_t5 = (u8 *)((temp_t6 << 7) + (s32)temp_t7);
    if (temp_t6 < 2) {
        M2C_FIELD(temp_t5, s128 *, 0x30) = (s128) M2C_FIELD(arg1, s128 *, 0);
        M2C_FIELD(temp_t5, s128 *, 0x40) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
        M2C_FIELD(temp_t5, s128 *, 0x50) = (s128) M2C_FIELD(arg1, s128 *, 0x20);
        M2C_FIELD(temp_t5, s128 *, 0x60) = (s128) M2C_FIELD(arg1, s128 *, 0x30);
        M2C_FIELD(temp_t5, s128 *, 0x70) = (s128) M2C_FIELD(arg1, s128 *, 0x40);
        M2C_FIELD(temp_t5, s128 *, 0x80) = (s128) M2C_FIELD(arg1, s128 *, 0x50);
        M2C_FIELD(temp_t5, s128 *, 0x90) = (s128) M2C_FIELD(arg1, s128 *, 0x60);
        M2C_FIELD(temp_t5, s128 *, 0xA0) = (s128) M2C_FIELD(arg1, s128 *, 0x70);
        func_001E0D74(func_003704E8(func_001E11E8(&D_00718150)), &D_00718158, var_s0, var_s2);
        temp_t6_2 = M2C_FIELD(var_s1, void **, 0x30);
        M2C_FIELD(temp_t6_2, s32 *, 0x2C) = (s32) (M2C_FIELD(temp_t6_2, s32 *, 0x2C) + 1);
    }
}
