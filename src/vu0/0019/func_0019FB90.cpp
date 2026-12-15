#include "common.h"

extern const void *D_006ABA80;

struct Handler {
    const void *vt;
    Handler() : vt(&D_006ABA80) {}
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

struct Name {
    char s[32];
} __attribute__((aligned(16)));

struct Body {
    u8 pad[0x40];
    v4sf pos;
    u8 pad50[0xC8 - 0x50];
    f32 angle;
};

struct Self {
    u8 pad[0x20];
    Body *body;
    u8 pad24[0x78 - 0x24];
    Table *table;
    u8 pad7C[0x500 - 0x7C];
    State state;
    u8 pad52C[0x534 - 0x52C];
    Handler *handler;
    u8 pad538[8];
    u8 steps[0x6ED - 0x540];
    bool b6ED;
};

extern "C" void func_0019DC14(const Name &, v4sf, f32);
extern "C" v4sf func_0019EDF4(Self *);
extern "C" void func_00276600(Body *, v4sf);

extern "C" int func_0019FB90(Self *self)
{
    static Handler handler;
    self->b6ED = 1;
    State *state = &self->state;
    state->item = self->table->get(5);
    state->timer = 0;
    state->flag = 0;
    state->active = 1;
    self->handler = &handler;
    func_0018B5E8(self->steps, 3);
    v4sf pos = self->body->pos;
    Name name = { "COM3_Hakkenn" };
    func_0019DC14(name, pos, 1.0f);
    self->body->angle = 6.2831855f;
    v4sf v = func_0019EDF4(self);
    v4sf d;
    func_00276600(self->body, __builtin_mips5900_vsub(15, v, self->body->pos, d));
    return 0;
}
