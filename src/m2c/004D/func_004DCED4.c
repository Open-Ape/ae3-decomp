#include "m2c_ee_packed.h"

/* The two branches pass distinct stack vectors with only the W lane set. */
extern s32 D_006496F8;
extern char D_00647998[];
s32 func_0020A7C8(s128 *, s32, s32, void *);

void func_004DCED4(void)
{
    s128 first, second;
    if (D_006496F8 & 0x200) {
        s32 zero = 0;
        /* matching device: keep the xy value in t6 for the first vector. */
        register s128 xy asm("t6") = m2c_ee_ppacw_bits(zero, zero);
        /* matching device: bind the input to its assigned register. */
        __asm__("" : "+r"(xy));
        f32 one = 1.0f;
        s128 zw;
        /* matching device: pack the scalar W lane. */
        __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(one), "r"(zero));
        first = m2c_ee_ppacw(zw, xy);
        func_0020A7C8(&first, 0, 0, D_00647998);
    } else if (D_006496F8 & 0x80) {
        s32 count = 9;
        do {
            second = m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 1.0f);
            func_0020A7C8(&second, 0, 0, D_00647998);
        } while (--count >= 0);
    }
}
