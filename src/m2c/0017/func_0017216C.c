#include "common.h"
#include "m2c_macros.h"
void func_0016F60C();
M2C_UNK func_0017D074();
void func_0017D92C();
s128 func_00187634();
void func_00199AE0();
void func_0019A108();
void func_00276234();
void func_002782E0();

s32 func_0017216C(void *arg0, void *arg1) {
    s128 sp, sp10;
    s32 var_s2;
    void **temp_a0;
    void **temp_a0_10;
    void **temp_a0_11;
    void **temp_a0_2;
    void **temp_a0_3;
    void **temp_a0_4;
    void **temp_a0_5;
    void **temp_a0_6;
    void **temp_a0_7;
    void **temp_a0_8;
    void **temp_a0_9;
    void *temp_a0_12;
    void *temp_s2;

    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x34), s32 *, 0xD4) != 0) {
        temp_a0 = M2C_FIELD(arg1, void ***, 4);
        temp_s2 = arg0 + 0x584;
        M2C_FIELD(*temp_a0, M2C_UNK (**)(void **, void *, s32), 0x18)(temp_a0, arg1, M2C_FIELD(arg1, s32 *, 0));
        temp_a0_2 = M2C_FIELD(arg0, void ***, 0x678);
        M2C_FIELD(*temp_a0_2, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_2, arg0 + 0x678);
        temp_a0_3 = M2C_FIELD(arg0, void ***, 0x544);
        M2C_FIELD(*temp_a0_3, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_3, arg0 + 0x544);
        temp_a0_4 = M2C_FIELD(arg0, void ***, 0x584);
        M2C_FIELD(*temp_a0_4, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_4, temp_s2);
        temp_a0_5 = M2C_FIELD(arg0, void ***, 0x62C);
        M2C_FIELD(*temp_a0_5, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_5, arg0 + 0x62C);
        temp_a0_6 = M2C_FIELD(arg0, void ***, 0x6A8);
        M2C_FIELD(*temp_a0_6, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_6, arg0 + 0x6A8);
        temp_a0_7 = M2C_FIELD(arg0, void ***, 0x6FC);
        M2C_FIELD(*temp_a0_7, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_7, arg0 + 0x6FC);
        temp_a0_8 = M2C_FIELD(arg0, void ***, 0x76C);
        M2C_FIELD(*temp_a0_8, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_8, arg0 + 0x76C);
        temp_a0_9 = M2C_FIELD(arg0, void ***, 0x798);
        M2C_FIELD(*temp_a0_9, M2C_UNK (**)(void **, void *), 0x40)(temp_a0_9, arg0 + 0x798);
        temp_a0_10 = M2C_FIELD(arg1, void ***, 4);
        if (M2C_FIELD(*temp_a0_10, s32 (**)(void **), 8)(temp_a0_10) != 5) {
            sp = M2C_FIELD(M2C_FIELD(arg0, void **, 0x34), s128 *, 0x40);
            sp10 = func_00187634(arg0 + 0x440, &sp);
            func_00276234(M2C_FIELD(arg0, void **, 0x34), &sp10);
        }
        if (M2C_FIELD(*M2C_FIELD(temp_s2, void ***, 4), s32 (**)(s32), 8)(M2C_FIELD(arg0, s32 *, 0x588)) == 2) {
            temp_a0_11 = M2C_FIELD(arg1, void ***, 4);
            if (M2C_FIELD(*temp_a0_11, s32 (**)(void **), 8)(temp_a0_11) != 5) {
                func_0016F60C(M2C_FIELD(arg0, void **, 0x34));
            }
        }
        void *part = arg0 + 0x830;
        /* matching device: keep the part address and initial counter in saved registers. */
        register s32 initial asm("s2") = 0;
        __asm__("" : "+r"(part), "+r"(initial));
        var_s2 = initial;
        func_002782E0(M2C_FIELD(arg0, void **, 0x34));
        M2C_FIELD(arg0, f32 *, 0x950) = (f32) M2C_FIELD(arg0, f32 *, 0x8DC);
        func_0017D074(arg0 + 0x900);
        func_0017D074(arg0 + 0x958);
        func_0017D92C(part);
        do {
            temp_a0_12 = arg0 + (var_s2 * 0x1C);
            var_s2 += 1;
            func_00199AE0(temp_a0_12 + 0x9B0);
        } while (var_s2 < 2);
        func_0019A108(arg0 + 0x9E8);
    }
    return 0;
}
