/* matching device: -O2 for instruction scheduling and register allocation. */
/* Segment query: when func_0021B788 finds the start point outside the polygon, returns it and clears *hit;
   otherwise runs func_0021C0E0 over the segment and returns its result point and hit flag. */
#include "common.h"

struct Query {
    u128 from;
    u128 to;
    s32 hit;
    u128 result;
};

extern "C" {
bool func_0021B788(void *, u128, f32);
void func_0021C0E0(void *, Query *, s32, void *, s32);

u128 func_0021BEA8(void *self, u128 from, u128 to, s32 *hit, s32 mask)
{
    u8 skip = !func_0021B788(self, from, 0.0f);
    u128 r;
    if (skip) {
        if (hit)
            *hit = 0;
        r = from;
    } else {
        Query q;
        q.from = from;
        q.to = to;
        q.hit = 0;
        func_0021C0E0(self, &q, -1, self, mask);
        if (hit)
            *hit = q.hit;
        r = q.result;
    }
    return r;
}
}
