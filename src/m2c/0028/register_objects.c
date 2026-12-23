#include "common.h"
#include "m2c_macros.h"

s32 func_002445E4(void *, s128, u8, u8, void *, void *);
extern void *D_0064AE00;
s32 func_00244608(void *, s128, u8, u8, void *, void *, f32);
s32 func_0024462C(void *, s128, s128, u8, u8, void *, void *);
s32 func_00244650(void *, s128, s128, u8, u8, void *, void *, f32);

void func_00285448(void *arg0, s128 arg1, void *arg2, u8 arg3) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s8 *, 8) = func_002445E4(D_0064AE00, arg1, arg3, 0, arg2, arg0);
}

void func_00285494(void *arg0, s128 arg1, void *arg2, u8 arg3) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s8 *, 8) = func_002445E4(D_0064AE00, arg1, arg3, 0, arg2, arg0);
}

void func_002854E0(void *arg0, s128 arg1, void *arg2, u8 arg3, f32 radius) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s8 *, 8) = func_00244608(D_0064AE00, arg1, arg3, 0, arg2, arg0, radius);
}

void func_0028552C(void *arg0, s128 arg1, f32 radius, void *arg2, u8 arg3) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s8 *, 8) = func_00244608(D_0064AE00, arg1, arg3, 0, arg2, arg0, radius);
}

void func_00285578(void *object, s128 first, s128 second, void *third, u8 flags)
{
    M2C_FIELD(object, s32 *, 0) = 0;
    M2C_FIELD(object, s32 *, 4) = 0;
    M2C_FIELD(object, s8 *, 8) = func_0024462C(D_0064AE00, first, second, flags, 0, third, object);
}

void func_002855C4(void *object, s128 first, s128 second, void *third, u8 flags)
{
    M2C_FIELD(object, s32 *, 0) = 0;
    M2C_FIELD(object, s32 *, 4) = 0;
    M2C_FIELD(object, s8 *, 8) = func_0024462C(D_0064AE00, first, second, flags, 0, third, object);
}

void func_00285610(void *object, s128 first, s128 second, void *third, u8 flags, f32 radius)
{
    M2C_FIELD(object, s32 *, 0) = 0;
    M2C_FIELD(object, s32 *, 4) = 0;
    M2C_FIELD(object, s8 *, 8) = func_00244650(D_0064AE00, first, second, flags, 0, third, object, radius);
}

void func_0028565C(void *object, s128 first, s128 second, f32 radius, void *third, u8 flags)
{
    M2C_FIELD(object, s32 *, 0) = 0;
    M2C_FIELD(object, s32 *, 4) = 0;
    M2C_FIELD(object, s8 *, 8) = func_00244650(D_0064AE00, first, second, flags, 0, third, object, radius);
}
