#include "common.h"
#include "m2c_macros.h"
void *_Znwj(u32);
void func_00104470();
void func_00105710();
void func_0010611C();
void func_00107B3C();
void func_00108990(M2C_UNK *, f32);
s32 func_0010BC3C();
void func_0010BCD0();
void func_0010CD64(void *, f32);
void func_0010EFE0();
int func_0010F894();
void func_00207F90();
void func_002082CC();
typedef struct { s128 a,b; } Name;
Name func_0035AB88(const char *);
extern M2C_UNK D_006BAB60;
extern M2C_UNK D_006BB048;
extern M2C_UNK D_006BB368;
extern M2C_UNK D_006BB378;
extern M2C_UNK D_006BB388;
extern M2C_UNK D_006BB398;
extern M2C_UNK D_006BB3A8;

void func_00457B44(void *arg0) {
    Name sp;
    Name sp20;
    s128 sp40[4];
    void *temp_v0;
    s32 var_t6;

    var_t6 = -1;
    if ((M2C_FIELD(arg0, u8 *, 0x78) == 0) && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
        var_t6 = M2C_FIELD(arg0, s32 *, 0x60);
    }
    switch (var_t6) {                               /* irregular */
    case 0:
        func_0010BCD0();
        func_00104470(arg0, 1);
        break;
    case 3:
        sp20 = func_0035AB88((const char *)&D_006BB378);
        sp = func_0035AB88((const char *)&D_006BB388);
        func_002082CC(&sp20, &sp);
        break;
    case 2:
        func_00104470(arg0, 1);
        M2C_FIELD(arg0, f32 *, 0x6C) = 5.5f;
        break;
    case 1:
        temp_v0 = _Znwj(0xF0);
        func_00107B3C(temp_v0, &D_006BB3A8, &D_006BB398);
        M2C_FIELD(arg0, M2C_UNK ***, 0x124) = temp_v0;
        func_00207F90(arg0 + 0x130);
        func_0010EFE0(M2C_FIELD(arg0, M2C_UNK ***, 0xE0), &D_006BAB60);
        func_00108990(&D_006BB048, 0.0f);
        /* matching device: preserve the neighboring load and store order. */
        __asm__ volatile("" ::: "memory");
        func_00104470(arg0, 1);
        func_0010CD64(arg0 + 0xC20, 0.0f);
        func_0010CD64(arg0 + 0xCA0, 3.0f);
        func_0010CD64(arg0 + 0xD20, 3.9f);
        func_0010CD64(arg0 + 0xDA0, 4.0f);
        break;
    }
    func_00105710(sp40, func_0010F894(M2C_FIELD(arg0, M2C_UNK ***, 0xE0)), &D_006BB368);
    func_0010611C(sp40, 0);
    if (func_0010BC3C() != 0) {
        sp20 = func_0035AB88((const char *)&D_006BB378);
        sp = func_0035AB88((const char *)&D_006BB388);
        func_002082CC(&sp20, &sp);
    }
}
