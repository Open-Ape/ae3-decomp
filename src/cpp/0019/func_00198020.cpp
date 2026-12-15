#include "common.h"

extern const void *D_006AB510;

struct Handler {
    const void *vt;
    Handler() : vt(&D_006AB510) {}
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

struct Self {
    u8 pad[0x18];
    Table *table;
    u8 pad1C[0x400 - 0x1C];
    State state;
    u8 pad42C[0x434 - 0x42C];
    Handler *handler;
    u8 pad438[8];
    u8 steps[0x7B8 - 0x440];
    u8 sub[1];
};

extern "C" void func_00181BB8(void *);
extern "C" int func_0018B5E8(void *, int);

extern "C" int func_00198020(Self *self)
{
    static Handler handler;
    func_00181BB8(self->sub);
    State *state = &self->state;
    state->item = self->table->get(14);
    state->active = 1;
    state->flag = 0;
    state->timer = 0;
    self->handler = &handler;
    func_0018B5E8(self->steps, 3);
    return 0;
}
