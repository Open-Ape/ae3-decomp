/* matching device: -fno-regmove preserves the instruction order. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct Score {
    u8 pad[0xC4];
    s32 value;
    s32 best;
};

/* matching device: pmaxw / pminw and the low word of the result (sll x,x,0) as in src/cpp/0036/func_00363DC8.cpp:
   no C form gives these instructions */
static inline v4si PMaxW(s32 a, s32 b)
{
    v4si r;
    __asm__("pmaxw %0,%1,%2" : "=r"(r) : "r"(a), "0"(b));
    return r;
}

static inline v4si PMinW(s32 a, s32 b)
{
    v4si r;
    __asm__("pminw %0,%1,%2" : "=r"(r) : "r"(a), "0"(b));
    return r;
}

static inline s32 GetXi(v4si v)
{
    s32 i;
    __asm__("sll %0,%1,0" : "=r"(i) : "r"(v));
    return i;
}

extern "C" void func_0026FB24(Score *self, s32 v)
{
    s32 clamped = GetXi(PMaxW(v, 0));
    /* matching device: extract the best score into a separate register. */
    s32 best;
    __asm__("sll %0,%1,0" : "=&r"(best) : "r"(PMaxW(self->best, v)));

    s32 value = GetXi(PMinW(clamped, 9999));
    self->best = best;
    self->value = value;
}
