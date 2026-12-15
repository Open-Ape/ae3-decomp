#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0017D074();
M2C_UNK func_0017D92C();
s128 func_00186FBC();
void func_00190988();
void func_00276234();
void func_002782E0();

s32 func_00193B00(void *arg0, void *arg1) {
    s128 sp;
    s128 sp10;
    void **temp_a0;
    void **temp_a0_2;
    void **temp_a0_3;
    void **temp_a0_4;
    void **temp_a0_5;
    void **temp_a0_6;
    void **temp_a0_7;
    void **temp_a0_8;
    void **temp_a0_9;
    void *temp_s2;

    temp_a0 = M2C_FIELD(arg1, void ***, 4);
    temp_s2 = arg0 + 0x4E4;
    M2C_FIELD(*temp_a0, M2C_UNK (**)(void **, void *, s32), 0x18)(temp_a0, arg1, M2C_FIELD(arg1, s32 *, 0));
    temp_a0_2 = M2C_FIELD(arg0, void ***, 0x5D8);
    M2C_FIELD(*temp_a0_2, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_2, arg0 + 0x5D8);
    temp_a0_3 = M2C_FIELD(arg0, void ***, 0x67C);
    M2C_FIELD(*temp_a0_3, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_3, arg0 + 0x67C);
    temp_a0_4 = M2C_FIELD(arg0, void ***, 0x4A4);
    M2C_FIELD(*temp_a0_4, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_4, arg0 + 0x4A4);
    temp_a0_5 = M2C_FIELD(arg0, void ***, 0x4E4);
    M2C_FIELD(*temp_a0_5, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_5, temp_s2);
    temp_a0_6 = M2C_FIELD(arg0, void ***, 0x58C);
    M2C_FIELD(*temp_a0_6, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_6, arg0 + 0x58C);
    temp_a0_7 = M2C_FIELD(arg0, void ***, 0x608);
    M2C_FIELD(*temp_a0_7, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_7, arg0 + 0x608);
    temp_a0_8 = M2C_FIELD(arg0, void ***, 0x6A8);
    M2C_FIELD(*temp_a0_8, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_8, arg0 + 0x6A8);
    if (M2C_FIELD(arg0, f32 *, 0x748) < 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x748) = 0.0f;
    }
    sp = M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C), s128 *, 0x40);
    sp10 = func_00186FBC(arg0 + 0x3A0, &sp, 1);
    func_00276234(M2C_FIELD(arg0, void **, 0x2C), &sp10);
    temp_a0_9 = M2C_FIELD(arg1, void ***, 4);
    if (M2C_FIELD(*temp_a0_9, s32 (**)(void **), 8)(temp_a0_9) != 5) {
        if (M2C_FIELD(*M2C_FIELD(temp_s2, void ***, 4), s32 (**)(s32), 8)(M2C_FIELD(arg0, s32 *, 0x4E8)) == 2) {
            func_00190988(M2C_FIELD(arg0, void **, 0x2C));
        }
    }
    func_002782E0(M2C_FIELD(arg0, void **, 0x2C));
    func_0017D92C(arg0 + 0x760);
    M2C_FIELD(arg0, f32 *, 0x880) = (f32) M2C_FIELD(arg0, f32 *, 0x80C);
    func_0017D074(arg0 + 0x830);
    func_0017D074(arg0 + 0x888);
    return 0;
}
