#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: combine the defined low words into a four-lane vector. */
static inline v4si MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack lane values in the EE register. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack lane values in the EE register. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

/* The name occupies two quadwords. The handle consists of two halfwords. */
typedef struct { s128 a, b; } Name;
typedef struct { u16 index, tag; } Handle;
typedef struct { u8 b0, b1; } Flags;
extern char D_006CDDE0[];
void Octaword_fromText(Name *, const char *);
void *func_00165494(void *, s128 *, s128, s128, s128);
void func_00165388(u16 *, s32, f32);
void *func_001652F0(u16 *);

void func_00168A3C(void) {
    Handle handle;
    Name n;
    f32 zero;
    Octaword_fromText(&n, D_006CDDE0);
    zero = 0.0f;
    {
        /* matching device: hold the shared constants in t5 through t7 for the three packs. */
        register f32 scale asm("t5") = 0x1.6F0068p-12f;
        /* matching device: keep 0.1f available in t6. */
        register f32 k asm("t6") = 0.1f;
        asm("" : "+r"(k));
        /* matching device: reuse the t7 constant in both vectors. */
        register f32 one asm("t7") = 1.0f;
        asm("" : "+r"(one));
        v4si v1 = MakeVec4(zero, zero, k, one);
        v4si v2 = MakeVec4(scale, scale, scale, zero);
        v4si v3 = MakeVec4(zero, zero, one, zero);
        func_00165494(&handle, &n.a, (s128)v1, (s128)v2, (s128)v3);
    }
    func_00165388(&handle.index, 1, zero);
    ((Flags *)func_001652F0(&handle.index))->b1 = 1;
}
