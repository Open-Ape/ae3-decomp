#include "common.h"

extern const void *D_006AB9F0;

struct Handler {
    const void *vt;
    Handler() : vt(&D_006AB9F0) {}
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
    u8 pad[0x78];
    Table *table;
    u8 pad7C[0x464 - 0x7C];
    u8 steps2[0x500 - 0x464];
    State state;
    u8 pad52C[0x534 - 0x52C];
    Handler *handler;
    u8 pad538[8];
    u8 steps[1];
};

extern "C" int func_0018B5E8(void *, int);

extern "C" int func_001A0510(Self *self)
{
    static Handler handler;
    State *state = &self->state;
    state->item = self->table->get(16);
    state->timer = 0;
    state->flag = 0;
    state->active = 1;
    self->handler = &handler;
    func_0018B5E8(self->steps, 3);
    func_0018B5E8(self->steps2, 1);
    return 0;
}
