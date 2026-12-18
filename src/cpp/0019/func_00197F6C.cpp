#include "common.h"

extern const void *D_006AB520;

struct Handler_00197F6C {
    const void *vt;
};

struct Table_00197F6C {
    u8 pad[0x38];
    void **entries;
    int count;
    void *get(int i) const { return i < count ? entries[i] : 0; }
};

struct State_00197F6C {
    u8 pad[0x20];
    void *item;
    s32 timer;
    u8 flag;
    u8 pad29;
    u8 active;
};

struct Self_00197F6C {
    u8 pad[0x18];
    Table_00197F6C *table;
    u8 pad1C[0x400 - 0x1C];
    State_00197F6C state;
    u8 pad42C[0x434 - 0x42C];
    Handler_00197F6C *handler;
    u8 pad438[8];
    u8 steps[1];
};

extern "C" int func_0018B5E8(void *, int);

extern "C" int func_00197F6C(Self_00197F6C *self)
{
    extern s8 D_00733240;
    extern Handler_00197F6C D_00733248;
    if (!D_00733240) {
        D_00733248.vt = &D_006AB520;
        /* matching device: keep the guard byte store ahead of the table store. */
        *(volatile s8 *)&D_00733240 = 1;
    }
    State_00197F6C *state = &self->state;
    state->item = self->table->get(7);
    state->timer = 0;
    u8 flag = 1;
    state->flag = flag;
    state->active = 1;
    self->handler = &D_00733248;
    func_0018B5E8(self->steps, 3);
    return 0;
}
