#include "common.h"

struct Vec4;

/* A lane of a vector, read when it is converted to a float. */
struct ElemRef {
    Vec4 *const p;
    s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    u128 t;
    /* matching device: preserve the three nops before the EE lane selection. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

/* A panel that slides between two places. */
struct Panel {
    u8 pad00[0x38];
    f32 position[2];
    u8 pad40[0x70];
    Vec4 slide; /* change per frame */
};

/* matching device: abs.s through asm fixes its place before the comparison's constant. */
static inline f32 absolute(f32 v)
{
    f32 r;
    __asm__("abs.s %0,%1" : "=f"(r) : "f"(v));
    return r;
}

/* matching device: the integer sum adds the scaled index first. */
static inline f32 &coordinate(Panel *panel, s32 i)
{
    return *(f32 *)(i * 4 + (u32)panel + 0x38);
}

/* Moves both coordinates one step towards the goal and stops them there; true when both have arrived. */
extern "C" bool func_00258D10(Panel *self, Vec4 goal)
{
    bool arrived = true;
    for (s32 i = 0; i < 2; ++i) {
        f32 &x = coordinate(self, i);
        if (x != goal[i]) {
            if (x > goal[i]) {
                x -= absolute(self->slide[i]);
                if (x <= goal[i])
                    x = goal[i];
                else
                    arrived = false;
            } else {
                x += absolute(self->slide[i]);
                if (x >= goal[i])
                    x = goal[i];
                else
                    arrived = false;
            }
        }
    }
    return arrived;
}
