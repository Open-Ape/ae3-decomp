#include "common.h"

extern const void *D_006A61F0;

struct Handler {
    const void *vt;
    Handler() : vt(&D_006A61F0) {}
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
extern "C" void func_001728F8(void *, int);

extern "C" int func_00171A70(u8 *p, void *arg)
{
    static Handler handler;
    if ((*(Table **)(p + 0x90))->get(22) == 0) {
        func_001728F8(arg, 7);
        return 0;
    }
    State *state = (State *)(p + 0x638);
    state->item = (*(Table **)(p + 0x90))->get(22);
    state->timer = 0;
    state->flag = 0;
    state->active = 1;
    *(Handler **)(p + 0x66C) = &handler;
    func_0018B5E8(p + 0x678, 3);
    return 0;
}
