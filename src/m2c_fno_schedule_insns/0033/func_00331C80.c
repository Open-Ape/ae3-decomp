#include "common.h"
#include "m2c_macros.h"

/* matching device: -fno-schedule-insns keeps the vector rotations around the minimum. */
typedef int Words __attribute__((vector_size(16)));

void func_003319A4(void *, Words, s32, f32);

/* matching device: use the EE floating-point minimum. */
static inline f32 minimum(f32 a, f32 b)
{
    f32 result;
    asm("min.s %0,%1,%2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}

/* matching device: extract the low word without converting its float bits. */
static inline f32 lowFloat(s128 vector)
{
    f32 result;
    asm("sll %0,%1,0" : "=r"(result) : "r"(vector));
    return result;
}

/* matching device: convert the packed argument inside the rotation helper. */
static inline s128 rotate(s128 value)
{
    return (s128)__builtin_mips5900_prot3w((Words)value);
}

void func_00331C80(void *self, s128 first, s128 second, s32 count, f32 time)
{
    M2C_FIELD(self, s128 *, 0x10) = first;
    func_003319A4(self, (Words)second, count, time);

    s128 a = rotate(first);
    f32 limit = minimum(0.0f, time);
    M2C_FIELD(self, f32 *, 0x40) = 0.0f;
    /* matching device: finish the second rotation before extracting either lane. */
    s128 b;
    asm("prot3w %0,%1" : "=r"(b) : "r"(second));
    asm("" : "+r"(a) : "r"(b));
    f32 start = lowFloat(a);
    f32 end = lowFloat(b);

    M2C_FIELD(self, s32 *, 0x48) = count;
    M2C_FIELD(self, f32 *, 0x44) = time;
    M2C_FIELD(self, f32 *, 0x50) = start;
    M2C_FIELD(self, f32 *, 0x54) = end;
    M2C_FIELD(self, f32 *, 0x40) = limit;
    M2C_FIELD(self, f32 *, 0x4C) = start;
}
