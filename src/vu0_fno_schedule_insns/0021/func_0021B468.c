/* matching device: use VU0 registers and -fno-schedule-insns for the packed sum. */
#include "common.h"
#include "m2c_ee_packed.h"
typedef float Vec __attribute__((vector_size(16)));

typedef struct { u8 pad[0x16]; u16 count; } Group;
typedef struct { u8 pad[0x30]; Group *group; u8 pad34[12]; Vec point[]; } Shape;

Vec func_0021B468(Shape *self)
{
    /* matching device: form the zero scalar in t7 before loading the group. */
    register s32 zero asm("t7") = 0;
    asm volatile("" : "+r"(zero) : : "memory");

    /* matching device: reuse t7 for the two-word pack. */
    register s128 pair asm("t7") = m2c_ee_ppacw_bits(zero, zero);

    /* matching device: pack four zeros directly in v0. */
    register s128 total asm("v0");
    asm("ppacw %0,%1,%1" : "=r"(total) : "r"(pair));

    int n = self->group->count;
    if (n) {
        /* matching device: transfer the initial sum again on the loop path. */
        asm("" : "+r"(total));
        Vec *p = self->point;
        Vec sum = (Vec)total;
        do {
            sum = __builtin_mips5900_vadd(15, sum, *p, sum);
            p++;
        } while (--n);
        total = (s128)sum;
    }
    /* matching device: leave the accumulated sum in vf2 on both paths. */
    register Vec value asm("vf2") = (Vec)total;

    /* matching device: scale directly into the return register vf1. */
    register Vec result asm("vf1") = __builtin_mips5900_vmulf(15, value, 1.0f / self->group->count, (Vec)total);
    asm("" : "+j"(result));
    return result;
}
