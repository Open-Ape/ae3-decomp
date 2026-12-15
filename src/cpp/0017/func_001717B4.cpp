#include "common.h"

extern const void *D_006A6230;

struct Handler {
    const void *vt;
    Handler() : vt(&D_006A6230) {}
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
extern const void *D_006A6220;

struct Handler2 {
    const void *vt;
    Handler2() : vt(&D_006A6220) {}
};

extern "C" int func_001717B4(u8 *p)
{
    static Handler handler;
    static Handler2 handler2;
    *(Handler **)(p + 0x538) = 0;
    func_0018B5E8(p + 0x544, 1);
    *(Handler **)(p + 0x538) = &handler;
    State *state = (State *)(p + 0x638);
    state->item = (*(Table **)(p + 0x90))->get(7);
    state->active = 1;
    state->flag = 0;
    state->timer = 0;
    *(Handler2 **)(p + 0x66C) = &handler2;
    func_0018B5E8(p + 0x678, 3);
    *(s32 *)(p + 0x820) = 0;
    return 0;
}
