#include "common.h"
#include "m2c_macros.h"

s32 func_00344E14();
void func_003451C0(s32, f32);
void func_00345520(s32, f32);
s32 func_00351218();
void func_005881B4();
void func_005884B4();
typedef struct { s32 a, b; } Pair;
extern const Pair D_0070ACF8;

s32 func_00587F54(void *arg0) {
    s32 temp_s0;

    temp_s0 = M2C_FIELD(arg0, s32 *, 0x20);
    func_00345520(temp_s0, -156.0f);
    func_003451C0(temp_s0, 3.1415923f);
    if (func_00344E14(temp_s0) != 0) {
        M2C_FIELD(arg0, s32 *, 0x38) = 0;
        M2C_FIELD(arg0, s32 *, 0x3C) = 0;
        func_005881B4(arg0, 1);
        func_005884B4(arg0, 0, 0);
        M2C_FIELD(arg0, s32 *, 0x30) = D_0070ACF8.a;
        M2C_FIELD(arg0, s32 *, 0x34) = D_0070ACF8.b;
        return func_00351218(arg0);
    }
    return 0;
}
