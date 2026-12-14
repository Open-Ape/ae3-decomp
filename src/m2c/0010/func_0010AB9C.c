#include "common.h"
#include "m2c_macros.h"
s32 func_0010AD6C();
void func_0010CEF4();
void func_0010D13C(void *, void *, void *, s32, s32);
void func_0010D1AC();
extern s32 D_006B9AC8;

void func_0010AB9C(u8 *arg0, s32 *arg1, s32 arg2, void **arg3) {
    u8 *temp_s1;
    u8 *temp_s3;
    u8 *temp_s4;

    temp_s4 = arg0 + 0x10;
    func_0010D13C(temp_s4, arg1, arg3[0], 8, 8);
    temp_s3 = arg0 + 0xF0;
    func_0010D13C(temp_s3, arg1, arg3[1], 8, 8);
    temp_s1 = arg0 + 0x1D0;
    func_0010D13C(temp_s1, arg1, arg3[2], 8, 8);
    func_0010D1AC(temp_s4, &D_006B9AC8);
    func_0010D1AC(temp_s3, &D_006B9AC8);
    func_0010D1AC(temp_s1, &D_006B9AC8);
    func_0010CEF4(temp_s1, 1);
    func_0010CEF4(temp_s3, 1);
    func_0010CEF4(temp_s4, 1);
    M2C_FIELD(arg0, s32 *, 8) = arg2;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    func_0010AD6C(arg0, 1);
}
