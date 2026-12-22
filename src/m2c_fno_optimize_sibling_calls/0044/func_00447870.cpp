#include "common.h"

/* Inferred from the paired fade parameters, model calls and grid coordinates. */
struct State {
    u8 pad[0x60];
    s32 step;
    u8 gap64[8];
    f32 timer;
    u8 gap70[8];
    u8 disabled;
};

struct Fade { f32 value, duration, target, rate; };
union Cell {
    struct { s32 x, z; } point;
    s64 value;
};
struct Object {
#ifndef VERSION_SCPS_15096
    u8 pad[0x10];
#endif
    State state;
    f32 duration;
    u8 gap90[0x60];
    u8 *model;
    u8 gapF4[0x3C];
    f32 delta;
#ifdef VERSION_SCPS_15096
    u8 gap134[0x58];
    struct { s32 x, z; } current;
    u8 gap184[0x5C];
#else
    u8 gap134[0x84];
    Cell current;
    u8 gap1C0[0x50];
#endif
    u8 *second, *third;
    u8 gap218[0x1740-0x218];
    u8 first[0x80], next[0x1BC4-0x17C0];
    Fade left;
    u8 gap1BD4[4];
    Fade right;
    u8 gap1BE8[0x1CE0-0x1BE8];
    u8 part[0x80];
    f32 speed;
    u8 gap1D64[0x2140-0x1D64];
    f32 remaining, rate, scale;
    u8 active, done;
    Cell target;
};

struct Component {
    s128 *v;
    s32 axis;
    operator f32() const
    {
        s128 shifted;
        /* matching device: preserve the shift latency when selecting a vector lane. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(axis * 4), "r"(*v));
        f32 f;
        /* matching device: move the selected low word into a scalar. */
        asm("sll %0,%1,0" : "=r"(f) : "r"(shifted));
        return f;
    }
};

extern "C" {
extern const char D_006B8530[];
void func_0010CD9C(void *);
void func_0010CD14(void *);
void func_001043E8(State *, s32, u8);
void func_00104434(State *, s32);
void func_00104470(State *, s32);
void func_0010EFE0(u8 *, const char *);
void func_0010A744(void *, s32);
void func_0010A73C(void *, s32);
void func_0044809C(Object *);
s128 func_00108830();
s32 func_001044D0();
/* Both calls use the returned column or row index. */
s32 func_00105C74(s32, s32, f32);
void func_00277118(void *, u32, f32);
/* matching device: preserve the out-of-line calls to abs. */
s32 axisDistance(s32) asm("abs");

/* matching device: -fno-optimize-sibling-calls keeps the final update. */
void func_00447870(Object *p)
{
    s128 pos;
    Component cx, cz;
    p->active = 0;
    p->done = 1;
    s32 step = -1;
    if (!p->state.disabled && !(p->state.timer > 0.0f))
        step = p->state.step;
    switch (step) {
    case -1:
        break;
    case 0: {
        func_0010CD9C(p->first);
        func_0010CD14(p->next);
        p->duration = 2.0f;
        func_0010EFE0(p->model, D_006B8530);
        func_0010EFE0(p->second, D_006B8530);
        func_0010EFE0(p->third, D_006B8530);
        /* matching device: keep the half-second fade in f4 so the division stays explicit. */
        register f32 time asm("$f4") = 0.5f;
        asm("" : "+f"(time));
        /* matching device: read the level into f2 before the target reset. */
        register f32 value asm("$f2") = p->left.value;
        asm("" : "+f"(value));
        *(volatile f32 *)&p->left.target = 0.0f;
        p->left.duration = time;
        p->left.rate = -value / time;
        p->right.target = 1.0f;
        p->right.duration = 1.0f;
        p->right.rate = 1.0f - p->right.value;
        /* matching device: load the speed into f3 after clearing the left target. */
        register f32 speed asm("$f3") = *(volatile f32 *)&p->speed;
        p->rate = speed;
        f32 best;
        /* matching device: copy the initial distance after both fade stores. */
        asm("mov.s %0,%1" : "=f"(best)
            : "f"(*(volatile f32 *)&p->left.target), "m"(p->rate), "m"(p->left.duration));

        pos = func_00108830();
        /* matching device: keep both component references and their axes on the stack. */
        cx.v = &pos;
        cx.axis = 0;
        f32 px = cx;
        s32 col = func_00105C74(func_001044D0(), 0, px);
        cz.v = &pos;
        cz.axis = 2;
        f32 pz = cz;
        s32 row = func_00105C74(func_001044D0(), 1, pz);
        s32 index = 0;
        const s32 xs[] = {2, 0, 2, 2};
        const s32 zs[] = {0, 2, 0, 2};
        for (s32 i = 0; i < 4; ++i) {
            f32 d = axisDistance(col - xs[i]) + axisDistance(row - zs[i]);
            if (d > best) {
                best = d;
                index = i;
            }
        }
        p->target.point.x = xs[index];
        p->target.point.z = zs[index];
        func_00104470(&p->state, 1);
        p->state.timer = 5.0f;
        func_0010A744(p->part, 1);
        func_0010A73C(p->part, 1);
        break;
    }
    case 1:
#ifdef VERSION_SCPS_15096
        if (p->current.x == p->target.point.x && p->current.z == p->target.point.z)
#else
        if (p->current.value == p->target.value)
#endif
            func_00104470(&p->state, 1);
        break;
    case 2: {
#ifdef VERSION_SCPS_15096
        State *state = &p->state;
#else
        /* matching device: retain the state address across the three rate updates. */
        register State *state asm("s0") = &p->state;
        asm("" : "+r"(state));
#endif
        f32 rate = (p->remaining * 0.0062499996f + 0.2f) <? 1.0f;
        func_00277118(p->model, 0, rate);
        func_00277118(p->second, 0, rate);
        func_00277118(p->third, 0, rate);
        p->remaining -= p->delta * 10.0f;
        p->rate = 0.0f;
        if (p->remaining <= 10.0f) {
            func_00277118(p->model, 0, 1.0f);
            func_00277118(p->second, 0, 1.0f);
            func_00277118(p->third, 0, 1.0f);
            func_00104434(state, 3);
        }
        p->scale = 1.0f;
        break;
    }
    case 3:
        p->remaining = 0.0f;
        func_001043E8(&p->state, 2, 1);
        break;
    }
    func_0044809C(p);
}
}
