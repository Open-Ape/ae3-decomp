#include "common.h"
#include "m2c_macros.h"
M2C_UNK func_0017D074();
M2C_UNK func_0017D92C();
s128 func_00186FBC();
s128 func_001B04B4();
void func_001B17E4();
void func_00276234();
void func_002782E0();

s32 func_001B13A8(void *arg0, void *arg1) {
    u8 sp[0x40] __attribute__((aligned(16)));
    void **temp_a0;
    void **temp_a0_10;
    void **temp_a0_2;
    void **temp_a0_3;
    void **temp_a0_4;
    void **temp_a0_5;
    void **temp_a0_6;
    void **temp_a0_7;
    void **temp_a0_8;
    void **temp_a0_9;
    void *var_s0;

    var_s0 = arg0;
    if (M2C_FIELD(arg0, u8 *, 0x702) != 0) {
        temp_a0 = M2C_FIELD(arg1, void ***, 4);
        M2C_FIELD(*temp_a0, M2C_UNK (**)(void **, void *, s32), 0x18)(temp_a0, arg1, M2C_FIELD(arg1, s32 *, 0));
        temp_a0_2 = M2C_FIELD(var_s0, void ***, 0x5F8);
        M2C_FIELD(*temp_a0_2, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_2, var_s0 + 0x5F8);
        temp_a0_3 = M2C_FIELD(var_s0, void ***, 0x464);
        M2C_FIELD(*temp_a0_3, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_3, var_s0 + 0x464);
        temp_a0_4 = M2C_FIELD(var_s0, void ***, 0x4A4);
        M2C_FIELD(*temp_a0_4, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_4, var_s0 + 0x4A4);
        temp_a0_5 = M2C_FIELD(var_s0, void ***, 0x54C);
        M2C_FIELD(*temp_a0_5, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_5, var_s0 + 0x54C);
        temp_a0_6 = M2C_FIELD(var_s0, void ***, 0x5AC);
        M2C_FIELD(*temp_a0_6, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_6, var_s0 + 0x5AC);
        temp_a0_7 = M2C_FIELD(var_s0, void ***, 0x668);
        M2C_FIELD(*temp_a0_7, M2C_UNK (**)(void **, void *), 0x2C)(temp_a0_7, var_s0 + 0x668);
        temp_a0_8 = M2C_FIELD(var_s0, void ***, 0x628);
        M2C_FIELD(*temp_a0_8, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_8, var_s0 + 0x628);
        M2C_FIELD(var_s0, f32 *, 0x6E8) = (f32) (M2C_FIELD(var_s0, f32 *, 0x6E8) + M2C_FIELD(var_s0, f32 *, 0x6EC));
        M2C_FIELD(sp, s128 *, 0) = M2C_FIELD(M2C_FIELD(var_s0, void **, 0x24), s128 *, 0x40);
        M2C_FIELD(sp, s128 *, 0x10) = func_001B04B4(var_s0, sp);
        func_00276234(M2C_FIELD(var_s0, void **, 0x24), &M2C_FIELD(sp, s128 *, 0x10));
        M2C_FIELD(sp, s128 *, 0x20) = M2C_FIELD(M2C_FIELD(var_s0, void **, 0x24), s128 *, 0x40);
        M2C_FIELD(sp, s128 *, 0x30) = func_00186FBC(var_s0 + 0x360, &M2C_FIELD(sp, s128 *, 0x20), 1);
        func_00276234(M2C_FIELD(var_s0, void **, 0x24), &M2C_FIELD(sp, s128 *, 0x30));
        temp_a0_9 = M2C_FIELD(var_s0, void ***, 0x654);
        M2C_FIELD(*temp_a0_9, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_9, var_s0 + 0x654);
        func_002782E0(M2C_FIELD(var_s0, void **, 0x24));
        func_0017D92C(var_s0 + 0x710);
        M2C_FIELD(var_s0, f32 *, 0x830) = (f32) M2C_FIELD(var_s0, f32 *, 0x7BC);
        func_0017D074(var_s0 + 0x7E0);
        func_0017D074(var_s0 + 0x838);
        if (M2C_FIELD(var_s0, u8 *, 0x701) != 0) {
            temp_a0_10 = M2C_FIELD(var_s0, void ***, 0x8B0);
            M2C_FIELD(*temp_a0_10, M2C_UNK (**)(void **, void *), 0x3C)(temp_a0_10, var_s0 + 0x8B0);
        }
        func_001B17E4(var_s0 + 0xBC0);
    }
    return 0;
}
