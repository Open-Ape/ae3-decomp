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
struct Mat {
    u8 pad[0x30];
    Point pos;
};
struct Ctrl;
struct CtrlVt {
    u8 pad[0x40];
    s32 (*update)(Ctrl *, Ctrl **);
};
struct Ctrl {
    CtrlVt *vt;
};
struct Actor {
    u8 pad[0x14];
    Frame *frame;
    u8 gap[0x490 - 0x18];
    Ctrl *ctrl;
    u8 gap494[0x500 - 0x494];
    u8 model[8];
    f32 timer;
    u8 gap50C[0x830 - 0x50C];
    State state;
};
extern "C" f32 D_00635488;
extern "C" Mat *func_0020B468(void *);
extern "C" void func_00184520(State *, const Point &, const Point &, const u128 *);
extern "C" void func_002782E0(Frame *);

extern "C" int func_001957C0(Actor *self)
{
    Point pos = func_0020B468(self->model)->pos;
    Point b = self->frame->b;
    Point a = self->frame->a;
    func_00184520(&self->state, a, b, &pos.q);
    f32 zero = 0.0f;
    if (self->timer != zero)
        self->timer = zero >? self->timer - D_00635488;
    self->ctrl->vt->update(self->ctrl, &self->ctrl);
    func_002782E0(self->frame);
    return 0;
}
