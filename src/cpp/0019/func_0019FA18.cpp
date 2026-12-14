#include "common.h"

struct Point {
    u128 q;
    Point(const Point &other) : q(other.q) {}
};

struct Frame {
    u8 pad[0x40];
    Point a, b;
};
struct State {
    u8 pad[0x1C];
    bool a, b;
};
struct Actor {
    u8 pad[0x20];
    Frame *frame;
    u8 gap[0x678 - 0x20 - 4];
    State state;
};
extern u8 D_006354E9, D_006354E0;
extern "C" u128 func_0019EDF4(Actor *);
extern "C" void func_00184520(State *, const Point &, const Point &, const u128 *);

extern "C" int func_0019FA18(Actor *self)
{
    State *state = &self->state;
    bool active = false;
    if (D_006354E9)
        active = !D_006354E0;
    self->state.a = active;
    self->state.b = true;
    Point b = self->frame->b;
    Point a = self->frame->a;
    u128 point = func_0019EDF4(self);
    /* matching device: order point arguments in the call delay slot */
    register u128 *ptr asm("a3") = &point;
    asm("" : "+r"(ptr));
    func_00184520(state, a, b, ptr);
    return 0;
}
