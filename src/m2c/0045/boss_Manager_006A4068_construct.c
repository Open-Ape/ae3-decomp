#include "common.h"
#include "m2c_macros.h"

void func_00108990(void *, f32);
void func_0010DB3C(const void *, s32);
void boss_Manager_construct_base(void *, s32);
void func_00254040(void *, f32, f32, f32);
void boss_FlyingTatol_construct(void *);
void boss_Goliac2_construct(void *, s32);
void boss_StartDemo_construct(void *);
void *_Znwj(u32);
void func_0010B1F0(M2C_UNK);
void func_00110884(void);
s32 func_00236878(void);
extern M2C_UNK D_00630568;
extern void *D_0064943C;
extern M2C_UNK boss_Manager_006A4068_vtable;
extern M2C_UNK D_006BB7A0;

void boss_Manager_006A4068_construct(void *arg0, s32 arg1) {
    void *temp_v0;

    boss_Manager_construct_base(arg0, arg1);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &boss_Manager_006A4068_vtable;
    func_00110884();
    func_00108990(&D_006BB7A0, 0.0f);
    if (func_00236878() != 0) {
        temp_v0 = _Znwj(0x36C0);
        boss_Goliac2_construct(temp_v0, 0);
        M2C_FIELD(arg0, void **, 0x5C) = temp_v0;
        boss_FlyingTatol_construct(_Znwj(0x830));
        func_00254040(D_0064943C, 60.0f, 0.1f, 16000.0f);
    } else {
        boss_StartDemo_construct(_Znwj(0x730));
    }
    func_0010DB3C(&D_00630568, 0x1C);
    func_0010B1F0(0);
}
