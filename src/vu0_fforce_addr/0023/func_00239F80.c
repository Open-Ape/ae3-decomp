#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

/* The point tests and vector subtraction identify the center and extent. */
typedef struct { v4sf center; s128 extent; } Box;
extern s32 func_00239EA8(const void *, s128);
extern s32 func_003C1E70(const void *, const void *, const void *);

s32 func_00239F80(const Box *box, s128 start, s128 end)
{
    /* matching device: -mvu0-use-vf1-vf31 enables vector subtraction and -fforce-addr keeps the swept test arguments in order. */
    s128 offset;
    s128 delta;
    s128 extent;
    s32 hit = 0;

    if (!func_00239EA8(box, start) && !func_00239EA8(box, end)) {
        v4sf relative = __builtin_mips5900_vsub(15, (v4sf)start, box->center, (v4sf)start);
        delta = (s128)__builtin_mips5900_vsub(15, (v4sf)end, (v4sf)start, (v4sf)end);
        extent = box->extent;
        offset = (s128)relative;
        if (!func_003C1E70(&offset, &delta, &extent))
            goto done;
    }
    hit = 1;
done:
    return hit;
}
