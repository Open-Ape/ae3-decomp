/* matching device: -fno-optimize-sibling-calls for instruction selection and scheduling */
#include "common.h"

typedef int Vec __attribute__((vector_size(16)));
void func_00341118(void *, void *, u128, float);

/* matching device: pack two float words from general registers */
static inline u128 Pair(float high, float low)
{
    u128 result;
    asm("ppacw %0,%1,%2" : "=r"(result) : "r"(high), "r"(low));
    return result;
}

void func_00338FB8(u8 *ctx, void *arg)
{
    u128 xy = Pair(3.48f, 0.0f);
    u128 zw = Pair(0.0f, 0.0f);
    u128 value = (u128)__builtin_mips5900_ppacw((Vec)zw, (Vec)xy);
    func_00341118(ctx + 0xD0, arg, value, 1.5f);
}
