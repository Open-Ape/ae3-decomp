#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
struct X;

struct Point {
    u128 q;
    Point(const Point &other) : q(other.q) {}
    Point(u128 v) : q(v) {}
    Point() {}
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
    u8 pad[0x2C];
    Frame *frame;
    u8 gap30[0x390 - 0x30];
    void **target;
    u8 gap394[0x6BC - 0x394];
    State state;
    u8 gap6DA[0x6F4 - 0x6DA];
    void *track;
};

extern u8 D_006354E9, D_006354E0;
extern "C" u128 func_00235940(void *track, u128 pos);
extern "C" void *func_0018B2C4(void **target, v4si *pos);
extern "C" int func_0018BD84(X *, int);
extern "C" void func_00184520(State *, const Point &, const Point &, const u128 *);

extern "C" int func_00192400(Actor *self, X *task)
{
    State *state = &self->state;
    Point v;

    if (self->target) {
        v.q = func_00235940(self->track, self->frame->a.q);
        if (func_0018B2C4(self->target, (v4si *)&v.q)) {
            func_0018BD84(task, 6);
        }
        return 0;
    }

    bool active = false;
    if (D_006354E9) {
        active = !D_006354E0;
    }

    void *track = self->track;
    self->state.a = active;
    self->state.b = true;

    Point point = func_00235940(track, self->frame->a.q);
    Point b = self->frame->b;
    Point a = self->frame->a;
    func_00184520(state, a, b, &point.q);
    return 0;
}
