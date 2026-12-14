#include "common.h"
#include "m2c_macros.h"
s32 func_00275FF8();
void func_00441F40();
typedef float v4sf __attribute__((vector_size(16)));
v4sf *func_00441F70(v4sf *, v4sf *, v4sf *);

s128 func_0017DB40(s32 *arg0) {
    u8 sp[0x40];
    s32 temp_s1;

    temp_s1 = func_00275FF8(*arg0);
    func_00441F40(sp);
    func_00441F70((v4sf *)sp, (v4sf *)temp_s1, (v4sf *)((u8 *)arg0 + 0x50));
    return (*(s128 *)(sp + 48));
}
