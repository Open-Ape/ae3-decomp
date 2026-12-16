#include "common.h"
#include "m2c_macros.h"

void func_001043E8();
void func_00104470();
f32 func_001044B8();
s128 func_001063BC();
s128 func_0010694C(s128, s128, f32);
void *func_00107118();
void func_0010CD14();
_Bool func_0010E7F0();
void func_0010EFE0();
s32 func_0047439C();
extern M2C_UNK D_006BE3C8;

void func_004709DC(void *arg0) {
    f32 temp_f20;
    s32 temp_a1;
    s32 var_t6;

    var_t6 = -1;
    if (M2C_FIELD(arg0, u8 *, 0x78) == 0) {
        if (!(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
            var_t6 = M2C_FIELD(arg0, s32 *, 0x60);
        }
    }
    switch (var_t6) {                               /* irregular */
    case 0:
        func_0010EFE0(M2C_FIELD(arg0, void **, 0xE0), &D_006BE3C8);
        func_00104470(arg0, 1);
        temp_a1 = M2C_FIELD(arg0, s32 *, 0x5F0);
        M2C_FIELD(arg0, _Bool *, 0x13A4) = 1;
        func_0010CD14(func_00107118(2, temp_a1 + 0x1C30, temp_a1 + 0x1CB0, 0, 0, 0));
        return;
    case 2:
        M2C_FIELD(arg0, _Bool *, 0x13A4) = 0;
        M2C_FIELD(arg0, _Bool *, 0x13A5) = 0;
        func_001043E8(arg0, func_0047439C(arg0, 0), 1);
        return;
    case 1:
        temp_f20 = 2.0f * M2C_FIELD(arg0, f32 *, 0x120);
        M2C_FIELD(arg0, s128 *, 0x100) = func_0010694C(M2C_FIELD(arg0, s128 *, 0x100), func_001063BC(M2C_FIELD(arg0, s128 *, 0xF0)), temp_f20);
        if (func_001044B8(arg0, 1) > 3.0f) {
            if (func_0010E7F0(M2C_FIELD(arg0, void **, 0xE0), 0) != 0) {
                func_00104470(arg0, 1);
                return;
            }
        } else {
            return;
        }
        break;
    }
}
