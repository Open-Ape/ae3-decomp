#include "common.h"
#include "m2c_macros.h"

void func_00108990(void *, f32);
void func_0010DB3C(const void *, s32);
void func_00111B14(void *, s32);
void func_00254040(void *, f32, f32, f32);
void func_00458610(void *);
void func_004587C0(void *, s32);
void func_00458FA0(void *);
void *_Znwj(u32);
void func_0010B1F0(M2C_UNK);
void func_00110884(void);
s32 func_00236878(void);
extern M2C_UNK D_00630568;
extern void *D_0064943C;
extern M2C_UNK D_006A4068;
extern M2C_UNK D_006BB7A0;

void func_00457D4C(void *arg0, s32 arg1) {
    void *temp_v0;

    func_00111B14(arg0, arg1);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A4068;
    func_00110884();
    func_00108990(&D_006BB7A0, 0.0f);
    if (func_00236878() != 0) {
        temp_v0 = _Znwj(0x36C0);
        func_004587C0(temp_v0, 0);
        M2C_FIELD(arg0, void **, 0x5C) = temp_v0;
        func_00458610(_Znwj(0x830));
        func_00254040(D_0064943C, 60.0f, 0.1f, 16000.0f);
    } else {
        func_00458FA0(_Znwj(0x730));
    }
    func_0010DB3C(&D_00630568, 0x1C);
    func_0010B1F0(0);
}
