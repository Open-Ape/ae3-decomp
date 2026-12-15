#include "common.h"

extern const void *D_006A6778;

struct Handler {
    const void *vt;
    Handler() : vt(&D_006A6778) {}
};

struct Table {
    u8 pad[0x38];
    void **entries;
    int count;
    void *get(int i) const { return i < count ? entries[i] : 0; }
};
struct Link {
    u8 pad[0x10];
    void *target;
};
struct Res {
    u8 pad[0x14];
    Link *link;
    Table *table;
};
struct State {
    u8 pad[0x20];
    void *item;
    s32 timer;
    bool flag, pad29, active;
};

struct Self {
    u8 pad[8];
    Res *res;
    u8 padC[0x20 - 0xC];
    State state;
};

extern "C" int func_0018B5E8(void *, int);

extern "C" int func_00176980(Self *self)
{
    static Handler handler;
    u8 *p = (u8 *)self;
    func_0018B5E8(p + 0x4EC, 1);
    Link *link = self->res->link;
    link->target = p + 0x28;
    *(Link **)(p + 0x24) = link;
    State *state = &self->state;
    state->item = self->res->table->get(26);
    state->active = 1;
    state->flag = 0;
    state->timer = 0;
    *(Handler **)(p + 0x42C) = &handler;
    func_0018B5E8(p + 0x4C8, 3);
    return 0;
}
