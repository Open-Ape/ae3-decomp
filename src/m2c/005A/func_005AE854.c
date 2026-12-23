#include "common.h"
#include "m2c_macros.h"
s32 func_00351218();
void func_005AE8B4(void *);
extern s32 D_00711128[];

s32 func_005AE854(void *arg0) {
    s32 temp_s1;
    s32 temp_s2;

    temp_s1 = D_00711128[0];
    temp_s2 = D_00711128[1];
    M2C_FIELD(arg0, s32 *, 0x2C) = temp_s1;
    M2C_FIELD(arg0, s32 *, 0x30) = temp_s2;
    func_005AE8B4(arg0);
    M2C_FIELD(arg0, s32 *, 0x2C) = temp_s1;
    M2C_FIELD(arg0, s32 *, 0x30) = temp_s2;
    return func_00351218(arg0);
}
