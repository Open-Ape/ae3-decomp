#include "common.h"
#include "m2c_macros.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

void func_0037A598(s128, const char *, ...);
extern char D_007174D8[];

/* matching device: sign-extend the low word in t7 before moving it to the FPU. */
static inline f32 FirstLane(s128 vector)
{
    register f32 value asm("t7");
    __asm__("sll %0,%1,0" : "=r"(value) : "r"(vector));
    return value;
}

void CollidableEntity_draw(char *self)
{
    s128 vector = M2C_FIELD(self, s128 *, 0x60);
    /* matching device: preserve the three field addresses across the conversions. */
    register char *first asm("s6") = self + 0x10;
    __asm__("" : "+r"(first));
    register char *second asm("s5") = self + 0xF0;
    __asm__("" : "+r"(second));
    register char *third asm("s4") = self + 0x130;
    __asm__("" : "+r"(third));
    char *fourth = self + 0x180;

    /* matching device: finish address setup before extracting x so mtc1 fills the delay slot. */
    f32 x;
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(vector), "r"(first), "r"(second), "r"(third));
    f64 dx = x;
    f64 dy = FirstLane((s128)__builtin_mips5900_prot3w((v4si)vector));
    f64 dz = FirstLane((s128)__builtin_mips5900_pcpyud((v2di)vector, (v2di)(s128)0));
    func_0037A598(vector, D_007174D8, first, second, third, fourth, dx, dy, dz);
}
