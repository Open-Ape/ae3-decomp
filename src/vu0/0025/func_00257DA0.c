#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef signed char v16qi __attribute__((vector_size(16)));
static inline s128 vec_vadd_xyzw(s128 a, s128 b) { return (s128)__builtin_mips5900_vadd(15, (v4sf)a, (v4sf)b, (v4sf)a); }
void func_001E7510();
void *func_00256F00();
s32 func_002570A0();
s32 func_003704E8();
s32 func_0037052C();
s32 func_0038CB18(void *, s128);
void func_0038CB90(void *,s32,f32);
s32 func_0038CC8C();
void func_0038CC98(s32 *);
M2C_UNK func_0038CCB0();

s32 func_00257DA0(u8 *arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4) {
    struct Pair { s32 x,y; } pair;
    s128 temp_s0;
    s32 temp_s2;
    void *temp_s0_4;
    void *temp_v0;

    temp_s2 = func_002570A0(arg0,arg1,arg2,arg4 & 0xFF);
    if (func_0037052C(M2C_FIELD(arg0, s32 *, 0x80)) & 0xFF) {
        temp_s0 = vec_vadd_xyzw((s128) M2C_FIELD(arg0, s128 *, 0x20), (s128) M2C_FIELD(arg0, s128 *, 0x70));
        func_001E7510(func_003704E8(M2C_FIELD(arg0, s32 *, 0x80)), temp_s0);
    }
    if (temp_s2) {
        temp_v0 = func_00256F00(arg0);
        pair = *(struct Pair *)temp_v0;
        if (!pair.x && !func_0038CC8C(arg0 + 0x30)) {
            func_0038CB90(arg0+0x30,0,0.2f);
        } else if (pair.x == 1 && func_0038CC8C(arg0+0x30)) {
            func_0038CB90(arg0+0x30,1,0.2f);
        }
    }
    temp_s0_4 = arg0 + 0x30;
    if (arg3 & 0xFF) {
        /* matching device: place the destination move after the vector loads */
        s128 y = (s128) M2C_FIELD(arg0, v4sf *, 0x60);
        s128 x = (s128) M2C_FIELD(arg0, v4sf *, 0x20);
        register void *dest asm("a0");
        asm("move %0,%1" : "=r"(dest) : "r"(temp_s0_4), "j"(x));
        func_0038CB18(dest, (s128)__builtin_mips5900_vadd(15, (v4sf)x, (v4sf)y, (v4sf)x));
        func_0038CC98(temp_s0_4);
        func_0038CCB0(temp_s0_4);
    }
    return temp_s2;
}
