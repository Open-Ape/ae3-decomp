#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

void func_0038A43C(void *, u128, u128);

/* passes Vec4(x, 0, 0, 0) and Vec4(y, 0, 0, 0); the (0, 0) zw pair is shared */
void func_0038A460(void *self, f32 x, f32 y)
{
    /* matching device: register pins and volatile asm keep the retail ppacw order and registers */
    register f32 lx asm("$14") = x;
    register f32 ly asm("$13");
    register v4si xy1 asm("$5");
    register v4si xy2 asm("$15");
    f32 zero = 0.0f;
    v4si zw, a, b;
    __asm__ volatile("ppacw %0,%1,%2" : "=r"(xy1) : "r"(zero), "r"(lx));
    __asm__ volatile("ppacw %0,%1,%2" : "=r"(zw) : "r"(zero), "r"(zero));
    ly = y;
    a = __builtin_mips5900_ppacw(zw, xy1);
    __asm__ volatile("ppacw %0,%1,%2" : "=r"(xy2) : "r"(zero), "r"(ly));
    b = __builtin_mips5900_ppacw(zw, xy2);
    func_0038A43C(self, (u128)a, (u128)b);
}

