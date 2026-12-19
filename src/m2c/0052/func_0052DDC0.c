#include "common.h"
#include "m2c_macros.h"
s32 func_0022051C(s32, s32);
s32 func_00221CF4(void *);
void func_00288798();
void *func_00290E3C();
s32 func_0044BDD8(s128,s128);
typedef struct {s128 a,b;} Name;
extern const Name D_006F19E0;

s32 func_0052DDC0(void *arg0) {
    Name tmp;
    s32 var_s1;
    void *var_s2;
    s32 var_t7;
    s32 var_v0;
    void *temp_t6;
    void *temp_t7;
    void *var_s0;

    var_s0 = arg0;
    var_s2 = arg0 + 0x10;
    temp_t7 = M2C_FIELD(arg0, void **, 0x30);
    M2C_FIELD(temp_t7, u8 *, 4) = (u8) M2C_FIELD(temp_t7, u8 *, 5);
    M2C_FIELD(M2C_FIELD(temp_t7, void **, 0), void (**)(void *), 8)(temp_t7);
    temp_t6 = M2C_FIELD(var_s0, void **, 0x30);
    if (M2C_FIELD(temp_t6, u8 *, 5) != 0) {
        M2C_FIELD(M2C_FIELD(temp_t6, void **, 0), void (**)(void *), 0xC)(temp_t6);
        func_00288798();
        var_v0 = 0;
    } else {
        s128 lo = D_006F19E0.a;
        /* matching device: pin the zero flag to s1. */
        register int miss asm("s1");
        miss = 0;
        var_s1 = miss;
        s128 key = M2C_FIELD(var_s0,s128 *,0x10);
        s128 hi = D_006F19E0.b;
        var_t7 = var_s1;
        s128 arg = lo;
        tmp.a = lo;
        tmp.b = hi;
        if (func_0044BDD8(key, arg) != 0) {
            var_s1 = func_0044BDD8(M2C_FIELD(var_s0, s128 *, 0x20), tmp.b) != 0;
            var_t7 = var_s1 & 0xFF;
        }
        var_v0 = ((u8)var_t7 != 0) ? func_00221CF4(var_s0 + 0x17) : func_0022051C(M2C_FIELD(func_00290E3C(var_s2), s32 *, 0x20), 0);
    }
    return var_v0;
}
