#include "common.h"
#include "m2c_macros.h"
void func_003105C4(s32 *);
void func_00315A0C(s32, s128, s128, s32, s32, s32, s32);
s32 func_003161B8(void *, s32, u8, u8);
/* Inferred from the two quadwords passed to func_0036252C. */
typedef struct { s128 a, b; } Name;
s32 func_0036252C(const Name *, s128, s32, s32, u8, s32, u8, f32);
void func_0055DB80(void *, s128);
extern const Name D_00704E90;

s32 func_0055D40C(void *arg0, s32 arg1) {
    Name key;
    u8 var_a3;
    s32 var_v0;
    void *temp_s1;
    void *temp_s2;

    temp_s1 = M2C_FIELD(arg0, void **, 4);
    temp_s2 = M2C_FIELD(temp_s1, void **, 0x14);
    if (M2C_FIELD(arg0, u8 *, 0x40) != 0) {
        func_003105C4(temp_s1);
        s128 pos = M2C_FIELD(temp_s2, s128 *, 0x40);
        key = D_00704E90;
        f32 scale = 1.0f;
        func_0036252C(&key, pos, 64, 64, 0, 0, 0, scale);
        M2C_FIELD(arg0, _Bool *, 0x40) = 0U;
    }
    var_a3 = 1;
    if (!(M2C_FIELD(temp_s1, f32 *, 0x44) <= 0.0f)) {
        var_a3 = 0;
    }
    if (func_003161B8(arg0 + 0x38, arg1, 0, var_a3) != 0) {
        func_0055DB80(arg0, M2C_FIELD(temp_s2, s128 *, 0x40));
        s128 localArg2 = M2C_FIELD(temp_s2, s128 *, 0x50);
        s128 localArg1 = M2C_FIELD(temp_s2, s128 *, 0x40);
        s32 localArg0 = M2C_FIELD(temp_s1, s32 *, 8) + 0x20;
        func_00315A0C(localArg0, localArg1, localArg2, 0, 0, 0, 0);
        var_v0 = 2;
    } else {
        var_v0 = 0;
    }
    return var_v0;
}
