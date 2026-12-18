/* matching device: -mvu0-use-vf1-vf31 for the distance calculation,
 * -fno-optimize-sibling-calls and -fno-regmove for the shared final call. */
#include "common.h"
#include "m2c_macros.h"

typedef float Vec __attribute__((vector_size(16)));

s32 func_001892C4(void *, s32);
s128 func_00235940(s32, s128);
s32 func_0036F508(void *, s32, s32);
extern s32 D_00698E48;
extern f32 D_006D52C0[];

static inline f32 lowFloat(s128 value)
{
    union { s32 bits; f32 f; } word;
    /* matching device: transfer the low word to the FPU through a signed word. */
    __asm__("sll %0,%1,0" : "=r"(word.bits) : "r"(value));
    return word.f;
}

/* Only the third argument is read. Its counter at 0x708 resets on a successful roll. */
void func_001B29B4(s32 arg0, s32 arg1, void *self)
{
    s32 action;
    f32 *threshold;
    s128 sum;
    s32 index, count;
    s128 target = func_00235940(M2C_FIELD(self, s32 *, 0x6CC),
                                M2C_FIELD(M2C_FIELD(self, void **, 0x34), s128 *, 0x40));
    Vec pos = M2C_FIELD(M2C_FIELD(self, void **, 0x34), Vec *, 0x40);
    Vec delta = __builtin_mips5900_vsub(15, (Vec)target, pos, (Vec)target);
    Vec square = __builtin_mips5900_vmul(15, delta, delta, delta);
    Vec xy = __builtin_mips5900_vaddbc(11, square, square, 2, square);
    sum = (s128)__builtin_mips5900_vaddbc(15, xy, xy, 4, xy);
    /* matching device: finish the VU reduction in a general register before extraction. */
    __asm__("" : "+r"(sum));
    index = (s32)(__builtin_sqrtf(lowFloat(sum)) * 0.02f);
    threshold = D_006D52C0 + (index >= 4 ? 3 : index);
    if ((f32)func_0036F508(&D_00698E48, 0, 100) < *threshold) {
        M2C_FIELD(self, s32 *, 0x708) = 0;
        func_001892C4(self, 6);
        return;
    }

    count = M2C_FIELD(self, s32 *, 0x708) + 1;
    M2C_FIELD(self, s32 *, 0x708) = count;
    action = 5;
    if (count >= 2)
        action = 6;
    func_001892C4(self, action);
}
