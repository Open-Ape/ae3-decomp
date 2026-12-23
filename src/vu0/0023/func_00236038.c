/* matching device: use -Os -G0 -mvu0-use-vf1-vf31 to reproduce the instruction schedule. */
#include "common.h"

void func_0029023C(void *, s128, s128, s32, s32, u8);

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

static inline f32 WordFloat(s32 bits)
{
    union { s32 i; f32 f; } word;
    word.i = bits;
    return word.f;
}

/* matching device: use the EE low-word extraction before transferring a sum to the FPU. */
static inline s32 LowWord(s128 value)
{
    s32 bits;
    /* matching device: sign-extend the low 32 bits in one shift. */
    asm("sll %0,%1,0" : "=r"(bits) : "r"(value));
    return bits;
}

/* matching device: preserve the two wait slots before the scalar square root. */
static inline f32 Root(f32 value)
{
    /* matching device: use f0 for both the operand and the result. */
    register f32 result asm("$f0");
    /* matching device: keep the stalls with the EE square root instruction. */
    asm("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(result) : "0"(value));
    return result;
}

/* The scalar bounds and optional query flag follow the three loads from the first argument. */
typedef struct { f32 radius, height; u8 query; } Bounds;

s32 func_00236038(const Bounds *bounds, s128 start, s128 unused, s128 end, u8 *inside)
{
    /* matching device: align the output buffer for vector writes. */
    u8 result[0x30] __attribute__((aligned(16)));
    s32 outside = 1;
    s128 delta = (s128)__builtin_mips5900_vsub(15, (v4sf)end, (v4sf)start, (v4sf)end);
    *inside = 0;
    s128 rotated = (s128)__builtin_mips5900_prot3w((v4si)delta);
    /* matching device: transfer the height through t3. */
    register s32 y asm("t3");
    /* matching device: extract the rotated low word without overwriting the shuffle. */
    asm("sll %0,%1,0" : "=&r"(y) : "r"(rotated));
    /* matching device: keep the first comparison operand in f1. */
    register f32 height asm("$f1") = WordFloat(y);
    /* matching device: finish the scalar transfer before the horizontal shuffle. */
    asm("" : "+f"(height));
    s128 upper = (s128)__builtin_mips5900_pcpyud((v2di)delta, (v2di)delta);
    if (!(bounds->height < __builtin_fabsf(height)))
        outside = 0;

    s32 accepted = 0;
    if (!(outside & 0xFF)) {
        /* matching device: keep the difference vector live on the horizontal path. */
        asm("" : : "r"(delta));
        s128 lower;
        /* matching device: insert zero in the vertical lane. */
        asm("pextlw %0,%1,%2" : "=r"(lower) : "r"(0), "r"(delta));
        v4sf horizontal = (v4sf)__builtin_mips5900_pcpyld((v2di)upper, (v2di)lower);
        v4sf squares = __builtin_mips5900_vmul(15, horizontal, horizontal, horizontal);
        v4sf partial = __builtin_mips5900_vaddbc(11, squares, squares, 2, squares);
        /* matching device: transfer the sum through the same register as the height. */
        register s128 sum asm("t3") =
            (s128)__builtin_mips5900_vaddbc(15, partial, partial, 4, partial);
        /* matching device: finish the VU transfer before extracting the low word. */
        asm("" : "+r"(sum));
        if (!(bounds->radius < Root(WordFloat(LowWord(sum))))) {
            *inside = 1;
            if (bounds->query) {
                func_0029023C(result, end, start, 0, 0, 0);
                if (result[0x2C])
                    return 0;
            }
            accepted = 1;
        }
    }
    return accepted;
}
