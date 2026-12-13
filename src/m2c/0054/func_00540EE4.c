#include "common.h"
#include "m2c_macros.h"

void *_Znwj(unsigned);
extern void *D_006A3320;
extern s32 D_006F8650;
extern s32 D_006F8660;
extern s32 D_006F8CC0;
extern s32 D_006F8CC8;
extern s32 D_006F8CD0;
extern s32 D_006F8CD8;
extern s32 D_006F8CE0;
extern s32 D_006F8CE8;
extern s32 D_006F8CF0;
extern s32 D_006F8CF8;
extern s32 D_006F8D00;
extern s32 D_006F8D08;
extern s32 D_006F8D10;
void func_0038D280();
void func_0038D2DC();
void func_0038D610();
void func_0038DA5C();
void func_0038E0F4();
s32 func_0038E4BC();
s32 func_0038FCC4();

void func_00540EE4(void *arg0)
{
    f32 *var_t6;
    f32 temp_f1;
    s32 temp_v0_2;
    s32 var_t5;
    s32 *temp_v0;

    temp_v0 = (s32 *)_Znwj(0x1C);
    temp_v0[0] = 0;
    temp_v0[2] = 0;
    temp_v0[1] = 0;
    temp_v0[3] = 0;
    temp_v0[4] = 0;
    temp_v0[5] = 0;
    M2C_FIELD(arg0, s32 **, 0) = temp_v0;
    if (D_006A3320 != NULL)
        goto loaded1;
    D_006A3320 = _Znwj(1);
loaded1:
    {
        s32 r;
        void *a = D_006A3320;
        r = func_0038FCC4(a, &D_006F8CC0, &D_006F8650, &D_006F8660);
        func_0038D2DC(temp_v0, r);
    }
    func_0038D610(temp_v0, 0xF);
    func_0038DA5C(M2C_FIELD(arg0, void ***, 0), 0xC);
    func_0038E0F4(M2C_FIELD(arg0, void ***, 0), 5);
    func_0038D280(M2C_FIELD(arg0, void ***, 0));
    var_t5 = 0;
    var_t6 = arg0 + 0x30;
    do {
        temp_f1 = (f32)var_t5;
        var_t5 += 1;
        *var_t6 = (temp_f1 * 0.1f) + 0.7f;
        var_t6 += 1;
    } while (var_t5 < 0xA);
    M2C_FIELD(arg0, s32 *, 0x58) = 0;
    M2C_FIELD(arg0, f32 *, 4) = 1.0f;
    M2C_FIELD(arg0, f32 *, 0x5C) = 1.0f;
    M2C_FIELD(arg0, s32 *, 8) = func_0038E4BC(M2C_FIELD(arg0, void ***, 0), &D_006F8CC8);
    M2C_FIELD(arg0, s32 *, 0xC) = func_0038E4BC(M2C_FIELD(arg0, void ***, 0), &D_006F8CD0);
    M2C_FIELD(arg0, s32 *, 0x10) = func_0038E4BC(M2C_FIELD(arg0, void ***, 0), &D_006F8CD8);
    M2C_FIELD(arg0, s32 *, 0x14) = func_0038E4BC(M2C_FIELD(arg0, void ***, 0), &D_006F8CE0);
    M2C_FIELD(arg0, s32 *, 0x18) = func_0038E4BC(M2C_FIELD(arg0, void ***, 0), &D_006F8CE8);
    M2C_FIELD(arg0, s32 *, 0x1C) = func_0038E4BC(M2C_FIELD(arg0, void ***, 0), &D_006F8CF0);
    M2C_FIELD(arg0, s32 *, 0x20) = func_0038E4BC(M2C_FIELD(arg0, void ***, 0), &D_006F8CF8);
    M2C_FIELD(arg0, s32 *, 0x24) = func_0038E4BC(M2C_FIELD(arg0, void ***, 0), &D_006F8D00);
    M2C_FIELD(arg0, s32 *, 0x28) = func_0038E4BC(M2C_FIELD(arg0, void ***, 0), &D_006F8D08);
    temp_v0_2 = func_0038E4BC(M2C_FIELD(arg0, void ***, 0), &D_006F8D10);
    M2C_FIELD(arg0, f32 *, 0x5C) = 1.0f;
    M2C_FIELD(arg0, s32 *, 0x2C) = temp_v0_2;
    M2C_FIELD(arg0, s32 *, 0x58) = 0;
}
