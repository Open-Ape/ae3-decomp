#include "common.h"

struct Vec4;
struct Lane {
    Vec4 *p;
    s32 index;
    Lane(Vec4 *v, s32 i) : p(v), index(i) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;
    Lane operator[](s32 i) { return Lane(this, i); }
};

inline Lane::operator f32() const
{
    u128 lane;
    /* matching device: preserve the idle slots and extract a lane with the EE shift register. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2"
        : "=r"(lane) : "r"(index * 4), "r"(p->q));
    f32 value;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(value) : "r"(lane));
    return value;
}

extern "C" u128 func_0044BD80(u128, s32, f32);

/* matching device: pass the lane by reference to preserve the temporary pair. */
inline void Set(const Lane &ref, f32 v)
{
    ref.p->q = func_0044BD80(ref.p->q, ref.index, v);
}

/* The limit and difference use the x coordinate of the vector at 0xF0. */
struct Object {
    u8 pad[0x4C];
    u32 state;
    u8 gap[0xA0];
    Vec4 pos;
    u8 gap100[0x34];
    bool active;
    u8 gap135[7];
    f32 limit, difference;
    bool enabled() const { return state < 2; }
};

extern "C" {
s128 func_00108830();
s32 func_00221668(void *);

void func_0049646C(Object *p, void *arg)
{
    if (p->enabled() && func_00221668(arg)) {
        const Lane &current = p->pos[0];
        p->active = true;
        /* matching device: narrow the comparison result only at the branch. */
        s32 below = current < p->limit;
        if ((u8)below) {
            Vec4 other;
            other.q = (u128)func_00108830();
            const Lane &target = other[0];
            f32 x = target + 25.0f;
            const Lane &from = p->pos[0];
            p->difference = x - from;
            const Lane &to = p->pos[0];
            Set(to, x);
        }
    }
}
}
