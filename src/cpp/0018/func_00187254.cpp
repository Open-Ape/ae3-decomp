#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

struct State {
    u128 position;
    void *region;
};
extern "C" {
u128 func_0021BF58(void *, u128, u128, f32, void **);
s32 func_0021B788(void *, u128, f32);
u128 func_0021B468(void *);
}

static inline u128 ReplaceY(u128 v, u128 source)
{
    v2di hi = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
    v4si rot = __builtin_mips5900_prot3w((v4si)source);
    /* matching device: extract and interleave one word of the packed point */
    int y;
    __asm__("sll %0,%1,0" : "=r"(y) : "r"(rot));
    v4si low;
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"((v4si)v));
    return (u128)__builtin_mips5900_pcpyld(hi, (v2di)low);
}

static inline u128 ReplaceHitY(u128 v, u128 source)
{
    v4si rot = __builtin_mips5900_prot3w((v4si)source);
    /* matching device: keep the high half intact while interleaving the replacement Y lane */
    register int y asm("t6");
    __asm__("sll %0,%1,0" : "=&r"(y) : "r"(rot));
    register u128 hi asm("t7");
    register u128 low asm("v0");
    __asm__("pcpyud %0,%2,%2\n\tpextlw %1,%3,%2"
            : "=&r"(hi), "=r"(low) : "r"(v), "r"(y));
    return (u128)__builtin_mips5900_pcpyld((v2di)hi, (v2di)low);
}

extern "C" u128 func_00187254(State *self, u128 point)
{
    if (!self->region)
        return point;
    void *hit = 0;
    u128 target = func_0021BF58(self->region, self->position, point, 0.001f, &hit);
    if (!hit)
        return self->position;
    if (!(func_0021B788(hit, target, 0.0f) & 0xFF))
        return ReplaceHitY(func_0021B468(hit), point);
    return ReplaceY(target, point);
}
