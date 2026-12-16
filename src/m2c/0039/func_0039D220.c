#include "common.h"
#include "m2c_macros.h"

void func_00168A3C(void);
void func_0020C0F8(f32, f32, f32, f32);
void func_0039D108(void *, s32);
void func_0039F708(void *);

void func_0039D220(void *arg0, void *arg1) {
    s32 var_a1_2;
    s32 temp_t7;

    temp_t7 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0x968);
    switch (temp_t7) {
    case 1:
        func_0039D108(M2C_FIELD(arg0, void **, 4), 0);
        M2C_FIELD(arg1, s8 *, 0xF0) = 0;
        /* fallthrough */
    default:
        return;
    case 4:
        func_0039D108(M2C_FIELD(arg0, void **, 4), 10);
        M2C_FIELD(arg1, s8 *, 0xF0) = 1;
        break;
    case 7:
        func_0039D108(M2C_FIELD(arg0, void **, 4), 15);
        M2C_FIELD(arg1, s8 *, 0xF0) = 1;
        break;
    case 5:
    case 8:
        var_a1_2 = 0xE;
        func_0039D108(M2C_FIELD(arg0, void **, 4), var_a1_2);
        M2C_FIELD(arg1, s8 *, 0xF0) = 0;
        func_00168A3C();
        func_0020C0F8(0.4f, 3.0f, 0.6f, 0.0f);
        func_0039F708(M2C_FIELD(arg0, void **, 4));
        return;
    case 6:
    case 9:
        var_a1_2 = 0xC;
        func_0039D108(M2C_FIELD(arg0, void **, 4), var_a1_2);
        M2C_FIELD(arg1, s8 *, 0xF0) = 0;
        func_00168A3C();
        func_0020C0F8(0.4f, 3.0f, 0.6f, 0.0f);
        func_0039F708(M2C_FIELD(arg0, void **, 4));
        return;
    }
}
