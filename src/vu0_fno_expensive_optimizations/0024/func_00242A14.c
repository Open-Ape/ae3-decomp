/* matching device: -mvu0-use-vf1-vf31 and -fno-expensive-optimizations retain the scalar broadcast and hit branch. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

/* Inferred from the three words forwarded on a hit and the vector at 0x20. */
typedef struct {
    s32 unknown, first, second, third;
    u8 pad[0x10];
    s128 origin;
} Object;

s32 func_003C26C8(s128 *, s128 *, s128 *, f32 *, f32 *);

void func_00242A14(const Object *obj, const Vec *points, f32 *limit, s128 *point, s128 *relative,
                   s32 *first, s32 *second, s32 *third)
{
    s128 start, delta, origin;
    f32 time0, time1;
    Vec from = points[0];
    start = (s128)from;
    Vec direction = __builtin_mips5900_vsub(15, points[1], from, points[1]);
    origin = obj->origin;
    s128 saved = (s128)direction;
    /* matching device: preserve the direction across the query in a saved register. */
    asm("" : "+r"(saved));
    delta = (s128)direction;
    s32 flags = func_003C26C8(&start, &delta, &origin, &time0, &time1);
    s32 low = flags & 1;
    /* matching device: keep the low bit separate from the hit test. */
    asm("" : "+r"(low), "+r"(flags));
    if (flags & 0x100) {
        f32 t = (low & 0xFF) ? time0 : time1;
        Vec step = __builtin_mips5900_vmulf(15, (Vec)saved, t, (Vec)saved);
        if (t < *limit) {
            /* matching device: load the start point only on a closer hit. */
            asm("");
            Vec hit = __builtin_mips5900_vadd(15, points[0], step, points[0]);
            s32 b = obj->second;
            s32 a = obj->first;
            /* matching device: read both fields before the first output store. */
            asm("");
            *second = b;
            *limit = t;
            s32 c = obj->third;
            /* matching device: read the third field before writing the point. */
            asm("");
            *point = (s128)hit;
            *first = a;
            *third = c;
            *relative = (s128)__builtin_mips5900_vsub(15, hit, (Vec)obj->origin, hit);
        }
    }
}
