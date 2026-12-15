#include "common.h"

extern const void *D_006ABF90;

struct Handler {
    const void *vt;
    Handler() : vt(&D_006ABF90) {}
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
extern "C" v4sf func_00235940(void *, v4sf);
extern "C" void func_00276600(Body *, v4sf);

extern "C" int func_001A37CC(u8 *p)
{
    static Handler handler;
    *(bool *)(p + 0x44A) = 0;
    *(s32 *)(p + 0x458) = 0;
    func_0018B5E8(p + 0x464, 1);
    State *state = (State *)(p + 0x500);
    state->item = (*(Table **)(p + 0x70))->get(5);
    state->active = 1;
    state->flag = 0;
    state->timer = 0;
    *(Handler **)(p + 0x534) = &handler;
    func_0018B5E8(p + 0x540, 3);
    Body *b = *(Body **)(p + 0x10);
    b->spin = 6.2831855f;
    v4sf t = func_00235940(*(void **)(p + 0x68C), b->pos);
    func_00276600(*(Body **)(p + 0x10), __builtin_mips5900_vsub(15, t, (*(Body **)(p + 0x10))->pos, t));
    *(s32 *)(p + 0x6E4) = 0;
    return 0;
}
