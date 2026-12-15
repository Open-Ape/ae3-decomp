#include "common.h"

extern const void *D_006A6250;

struct Handler {
    const void *vt;
    Handler() : vt(&D_006A6250) {}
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
extern "C" u128 func_0017042C(u8 *);
extern "C" void func_00276600(Body *, v4sf);

extern "C" int func_001714C4(u8 *p)
{
    static Handler handler;
    State *state = (State *)(p + 0x638);
    state->item = (*(Table **)(p + 0x90))->get(5);
    state->timer = 0;
    state->flag = 0;
    state->active = 1;
    *(Handler **)(p + 0x66C) = &handler;
    func_0018B5E8(p + 0x678, 3);
    (*(Body **)(p + 0x34))->spin = 6.2831855f;
    v4sf v = (v4sf)func_0017042C(p);
    func_00276600(*(Body **)(p + 0x34), __builtin_mips5900_vsub(15, v, (*(Body **)(p + 0x34))->pos, v));
    return 0;
}
