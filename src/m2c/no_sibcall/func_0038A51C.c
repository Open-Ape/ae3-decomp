#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

void func_0038A548(void *, u128);

/* passes Vec4(x, 0, 0, 0) (the game's two ppacw pairs and a final ppacw) */
void func_0038A51C(void *self, f32 x)
{
    register f32 lane asm("$14") = x; /* matching device: register pins, volatile asm keeps the pair order */
    register v4si xy asm("$14");
    u128 zw;
    f32 zero = 0.0f;
    __asm__ volatile("ppacw %0,%1,%2" : "=r"(xy) : "r"(zero), "r"(lane));
    __asm__ volatile("ppacw %0,%1,%2" : "=r"(zw) : "r"(zero), "r"(zero));
    func_0038A548(self, (u128)__builtin_mips5900_ppacw((v4si)zw, xy));
}

