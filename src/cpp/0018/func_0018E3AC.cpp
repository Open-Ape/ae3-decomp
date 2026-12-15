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
    u8 gap[0x73C - 0x20 - 4];
    State state;
    u8 gap2[0x780 - 0x73C - sizeof(State)];
    u128 q780;
    u8 gap3[0x7A8 - 0x790];
    s32 mode;
};
extern u8 D_006354E9, D_006354E0;
extern "C" u128 func_0018D45C(Actor *);
extern "C" void func_00184520(State *, const Point &, const Point &, const u128 *);

extern "C" int func_0018E3AC(Actor *self)
{
    State *state = &self->state;
    bool active = false;
    if (D_006354E9)
        active = !D_006354E0;
    self->state.a = active;
    self->state.b = true;
    Point b = self->frame->b;
    Point a = self->frame->a;
    u128 point = func_0018D45C(self);
    /* matching device: register pin orders the point argument before the call */
    register u128 *ptr asm("a3") = &point;
    func_00184520(state, a, b, ptr);
    if (self->mode != 2)
        self->q780 = func_0018D45C(self);
    return 0;
}
