#include "common.h"

extern const void *D_006AB338;

struct Handler {
    const void *vt;
    Handler() : vt(&D_006AB338) {}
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
extern "C" void func_0017F138(void *, f32);
extern "C" void func_00181BB8(void *);

extern "C" int func_00195918(u8 *p)
{
    static Handler handler;
    func_0017F138(p + 0x49C, 0.5f);
    func_0018B5E8(p + 0x4C0, 3);
    func_00181BB8(p + 0x860);
    State *state = (State *)(p + 0x450);
    state->item = (*(Table **)(p + 0x60))->get(12);
    state->active = 1;
    state->flag = 0;
    state->timer = 0;
    *(Handler **)(p + 0x484) = &handler;
    func_0018B5E8(p + 0x490, 3);
    return 0;
}
