#include "common.h"

extern const void *D_006AAB38;

struct Handler {
    const void *vt;
    Handler() : vt(&D_006AAB38) {}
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

struct Name { u128 first, second; };
extern "C" Name Octaword_fromText(const char *) throw();

struct Body {
    u8 pad[0x40];
    u128 pos;
    u8 pad50[0xC8 - 0x50];
    f32 angle;
};
struct Info {
    u8 pad[0xC];
    const char *name;
};

struct Self {
    u8 pad[0x20];
    Body *body;
    u8 pad24[0x90 - 0x24];
    Table *table;
    u8 pad94[0x5C8 - 0x94];
    State state;
    u8 pad5F4[0x5FC - 0x5F4];
    Handler *handler;
    u8 pad600[8];
    u8 steps[0x780 - 0x608];
    v4sf unk780;
    u8 pad790[0xD98 - 0x790];
    Info *info;
};

extern "C" void func_0018C3B8(const Name &, u128, f32);
extern "C" v4sf func_0018D45C(Self *);
extern "C" void func_00276600(Body *, v4sf);

extern "C" int func_0018E17C(Self *self)
{
    static Handler handler;
    u128 pos = self->body->pos;
    Name name = Octaword_fromText(self->info->name);
    func_0018C3B8(name, pos, 1.0f);
    State *state = &self->state;
    state->item = self->table->get(5);
    state->active = 1;
    state->flag = 0;
    state->timer = 0;
    self->handler = &handler;
    func_0018B5E8(self->steps, 3);
    self->body->angle = 6.2831855f;
    v4sf v = func_0018D45C(self);
    v4sf d;
    func_00276600(self->body, __builtin_mips5900_vsub(15, v, (v4sf)self->body->pos, d));
    self->unk780 = func_0018D45C(self);
    return 0;
}
