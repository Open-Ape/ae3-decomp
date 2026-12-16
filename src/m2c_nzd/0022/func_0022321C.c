#include "common.h"
#include "m2c_macros.h"
void func_002A89A0(void *, const char *, f32);
void *func_002A8FFC(void *, const char *);
extern const char D_006E5188[];
extern const char D_006E5198[];
extern const char D_006E51A0[];
extern const char D_006E51A8[];
extern const char D_006E51B0[];

void func_0022321C(u8 *arg0, s32 arg1) {
    void *temp_v0;
    void *var_s0;
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;
    s32 var_s4;

    var_s2 = arg1 / 1000;
    var_s4 = arg1 % 10;
    var_s3 = (s32) (arg1 % 100) / 10;
    var_s1 = (s32) (arg1 % 1000) / 100;
    temp_v0 = func_002A8FFC(arg0 + 0xC, D_006E5188);
    var_s0 = temp_v0;
    if (temp_v0 != 0) {
        const char *localArg1 = D_006E5198;
        f32 localArg2 = (f32) var_s2;
        func_002A89A0(temp_v0, localArg1, localArg2);
        func_002A89A0(var_s0, D_006E51A0, (f32) var_s1);
        func_002A89A0(var_s0, D_006E51A8, (f32) var_s3);
        func_002A89A0(var_s0, D_006E51B0, (f32) var_s4);
    }
}
