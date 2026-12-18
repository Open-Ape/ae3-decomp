#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

typedef struct { v4sf center; s128 extent; } Box;
extern s32 func_00239EA8(const void *, s128);

static inline s128 with_radius(v4sf v, f32 radius)
{
    v4si tmp;
    /* matching device: pack the radius into the fourth lane. */
    __asm__("ppacw %0,%1,%2" : "=r"(tmp) : "r"(radius), "r"(v));
    tmp = __builtin_mips5900_prot3w(tmp);
    return (s128)__builtin_mips5900_pcpyld((v2di)tmp, (v2di)v);
}

extern s32 func_003C2008(const void *, const void *, const void *);

s32 func_0023A024(const Box *box, s128 start, s128 end, f32 radius)
{
    /* matching device: -fforce-addr keeps the swept test arguments in order. */
    s128 offset;
    s128 delta;
    s128 extent;
    s32 hit = 0;

    if (!func_00239EA8(box, start) && !func_00239EA8(box, end)) {
        v4sf relative = __builtin_mips5900_vsub(15, (v4sf)start, box->center, (v4sf)start);
        delta = (s128)__builtin_mips5900_vsub(15, (v4sf)end, (v4sf)start, (v4sf)end);
        extent = box->extent;
        offset = with_radius(relative, radius);
        if (!func_003C2008(&offset, &delta, &extent))
            goto done;
    }
    hit = 1;
done:
    return hit;
}
