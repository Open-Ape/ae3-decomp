#include "common.h"
#include "m2c_macros.h"
void func_0021AFB8();
s32 func_0021B014();
void func_0021B038();
u16 func_0021B3F8(void *);
s32 func_0021B404(s32 *, s32);
s128 func_0021B468();
s32 func_0021F89C();

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));
#define EE_qmfc2_ni(a) ((s128)(a))
#define EE_qmtc2_ni(a) ((s128)(a))
static inline s128 EE_vaddy_xyw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vaddbc(11, x, y, 2, x); }
static inline s128 EE_vaddz_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vaddbc(15, x, y, 4, x); }
static inline s128 EE_vmul_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vmul(15, x, y, x); }
static inline s128 EE_vsub_xyzw(s128 a, s128 b) { v4sf x = (v4sf)a, y = (v4sf)b; return (s128)__builtin_mips5900_vsub(15, x, y, x); }

/* matching device: read the low vector word in t7 and keep the square root in f0. */
static inline f32 lengthX(s128 a)
{
    register s128 v asm("t7") = a;
    register f32 result asm("$f0");
    asm("sll %0,%0,0" : "+r"(v));
    /* matching device: preserve the two latency slots after the FPU transfer. */
    asm("mtc1 %1,%0\n\tnop\n\tnop\n\tsqrt.s %0,%0" : "=f"(result) : "r"(v));
    return result;
}
void func_00220AA4(void *arg0, s32 *arg1, s128 arg2, u8 arg3, u8 arg4, f32 fparg0) {
    s128 temp_vf1;
    s128 temp_vf1_2;
    s128 temp_vf1_3;
    s32 temp_a0;
    u8 temp_a4;
    u8 temp_s4;
    s32 temp_t6;
    s32 var_s1;
    void *temp_s1;

    temp_a4 = arg4 & 0xFF;
    temp_s4 = arg3 & 0xFF;
    if (temp_a4 == 0) {
        func_0021AFB8(*arg1 + 0x18);
    }
    temp_s1 = (u8 *)arg1 + 0x20;
    if (func_0021B014(temp_s1) == 0) {
        temp_a0 = M2C_FIELD(arg0, s32 *, 8);
        if (!temp_a0 || !temp_s4 || func_0021F89C(temp_a0, arg1)) {
            temp_vf1 = EE_vsub_xyzw(EE_qmtc2_ni(arg2), EE_qmtc2_ni(func_0021B468(arg1)));
            temp_vf1_2 = EE_vmul_xyzw(temp_vf1, temp_vf1);
            temp_vf1_3 = EE_vaddy_xyw(temp_vf1_2, temp_vf1_2);
            if (lengthX(EE_vaddz_xyzw(temp_vf1_3, temp_vf1_3)) < fparg0) {
                temp_t6 = M2C_FIELD(arg0, s32 *, 0xC);
                var_s1 = 0;
                M2C_FIELD(arg0, s32 *, 0xC) = (s32) (temp_t6 + 1);
                M2C_FIELD(((temp_t6 * 0x38) + M2C_FIELD(arg0, s32 *, 0x10)), s32 **, 4) = arg1;
                func_0021B038(temp_s1, 1);
                /* matching device: separate the flag update from the first count test. */
                __asm__ volatile("");
                while (var_s1 < func_0021B3F8(arg1)) {
                    /* matching device: retain the block boundary before recursion. */
                    while (0) {}
                    func_00220AA4(arg0, (s32 *)func_0021B404(arg1, var_s1), arg2, temp_s4, 1, fparg0);
                    var_s1++;
                }
            }
        }
    }
}
