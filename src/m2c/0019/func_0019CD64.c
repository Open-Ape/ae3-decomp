#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0017D074();
M2C_UNK func_0017D92C();
s128 func_00186FBC();
void func_0019A7C0();
M2C_UNK func_0019D270();
void func_00276234();
void func_002782E0();

s32 func_0019CD64(void *arg0, void *arg1) {
    s128 sp;
    s128 sp10;
    void **temp_a0;
    void **temp_a0_2;
    void **temp_a0_3;
    void **temp_a0_4;
    void **temp_a0_5;
    void **temp_t7;
    void *temp_s2;

    func_0019D270(arg0 + 0x660);
    temp_s2 = arg0 + 0x4C4;
    temp_a0 = M2C_FIELD(arg1, void ***, 4);
    M2C_FIELD(*temp_a0, M2C_UNK (**)(void **, void *, s32), 0x18)(temp_a0, arg1, M2C_FIELD(arg1, s32 *, 0));
    temp_a0_2 = M2C_FIELD(arg0, void ***, 0x5B8);
    M2C_FIELD(*temp_a0_2, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_2, arg0 + 0x5B8);
    temp_a0_3 = M2C_FIELD(arg0, void ***, 0x5E8);
    M2C_FIELD(*temp_a0_3, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_3, arg0 + 0x5E8);
    if (M2C_FIELD(arg0, s32 *, 0x9A0) == 0) {
        temp_t7 = M2C_FIELD(arg0, void ***, 0x484);
        M2C_FIELD(*temp_t7, M2C_UNK (**)(void **, void *), 0x40)(temp_t7, arg0 + 0x484);
        temp_a0_4 = M2C_FIELD(arg0, void ***, 0x4C4);
        M2C_FIELD(*temp_a0_4, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_4, temp_s2);
        temp_a0_5 = M2C_FIELD(arg0, void ***, 0x56C);
        M2C_FIELD(*temp_a0_5, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_5, arg0 + 0x56C);
        if (M2C_FIELD(*M2C_FIELD(temp_s2, void ***, 4), s32 (**)(s32), 8)(M2C_FIELD(arg0, s32 *, 0x4C8)) == 2) {
            sp = M2C_FIELD(M2C_FIELD(arg0, void **, 0x1C), s128 *, 0x40);
            sp10 = func_00186FBC(arg0 + 0x380, &sp, 1);
            func_00276234(M2C_FIELD(arg0, void **, 0x1C), &sp10);
            func_0019A7C0(M2C_FIELD(arg0, void **, 0x1C));
        }
    }
    func_002782E0(M2C_FIELD(arg0, void **, 0x1C));
    func_0017D92C(arg0 + 0x7F0);
    M2C_FIELD(arg0, f32 *, 0x910) = (f32) M2C_FIELD(arg0, f32 *, 0x89C);
    func_0017D074(arg0 + 0x8C0);
    return 0;
}
