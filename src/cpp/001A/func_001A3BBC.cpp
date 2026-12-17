#include "common.h"

extern const void *D_006ABF70;

struct Handler {
    const void *vt;
    Handler() : vt(&D_006ABF70) {}
};

struct Table {
    u8 pad[0x38];
    void **entries;
    int count;
    void *get(int i) const { return i < count ? entries[i] : 0; }
};
struct State {
    u8 pad[0x20];
    void *item;
    s32 timer;
    bool flag, pad29, active;
};

extern "C" int func_0018B5E8(void *, int);
extern const void *D_006ABF60;

struct Handler2 {
    const void *vt;
    Handler2() : vt(&D_006ABF60) {}
};

struct Name {
    u128 low, high;
} __attribute__((aligned(16)));
struct Point {
    u128 q;
    Point(const Point &o) : q(o.q) {}
};
struct Body {
    u8 pad[0x40];
    Point pos;
};
extern "C" s32 func_0018C12C(void *, const Name &, const Point &, f32);

extern "C" int func_001A3BBC(u8 *p)
{
    static Handler handler;
    static Handler2 handler2;
    extern const Name D_006D3470;
    Name n;
    Point pt = (*(Body **)(p + 0x10))->pos;
    n = D_006D3470;

    func_0018C12C(p + 0xCD4, n, pt, 1.0f);
    State *state = (State *)(p + 0x500);
    state->item = (*(Table **)(p + 0x70))->get(7);
    state->active = 1;
    state->flag = 0;
    state->timer = 0;
    *(Handler2 **)(p + 0x534) = &handler2;
    func_0018B5E8(p + 0x540, 3);
    return 0;
}
