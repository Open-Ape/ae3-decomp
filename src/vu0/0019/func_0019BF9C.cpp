#include "common.h"

extern const void *D_006AB740;

struct Handler {
    const void *vt;
    Handler() : vt(&D_006AB740) {}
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
typedef float v4sf __attribute__((vector_size(16)));

struct Body {
    u8 pad[0x40];
    v4sf pos;
    u8 pad50[0xC8 - 0x50];
    f32 spin;
};
struct Mat {
    u8 pad[0x30];
    v4sf pos;
};
extern "C" Mat *func_0020B468(void *);
extern "C" void func_00276600(Body *, v4sf);

extern "C" int func_0019BF9C(u8 *p)
{
    static Handler handler;
    State *state = (State *)(p + 0x578);
    state->item = (*(Table **)(p + 0x90))->get(5);
    state->timer = 0;
    state->flag = 0;
    state->active = 1;
    *(Handler **)(p + 0x5AC) = &handler;
    func_0018B5E8(p + 0x5B8, 3);
    (*(Body **)(p + 0x1C))->spin = 6.2831855f;
    Mat *m = func_0020B468(p + 0x760);
    func_00276600(*(Body **)(p + 0x1C), __builtin_mips5900_vsub(15, m->pos, (*(Body **)(p + 0x1C))->pos, m->pos));
    return 0;
}
