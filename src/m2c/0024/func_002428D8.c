#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

/* matching device: extract the W component through the low word. */
static inline f32 GetW(u128 v)
{
    v4si t = (v4si)__builtin_mips5900_pcpyud((v2di)v, (v2di)(__int128_t)0);
    f32 f;
    t = __builtin_mips5900_prot3w(t);
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

typedef struct { u8 pad[0x20]; u128 q20; } S;
float func_003C0A48(v4sf *, v4sf *);

s32 func_002428D8(S *p, u128 *pt) {
    u128 c = p->q20;
    u128 q = *pt;
    f32 r = GetW(p->q20);
    /* matching device: preserve the neighboring load and store order. */
    __asm__("" : "+f"(r) : : "memory");
    r *= r;
    return func_003C0A48((v4sf *)&c, (v4sf *)&q) < r;
}
