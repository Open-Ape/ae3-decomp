#include "common.h"

/* Field roles inferred from the child loop, state check and timeout. */

struct Name { u128 a, b; };
struct State {
    u8 pad[0x260];
    void **begin, **end;
    u8 pad268[0x18];
    void *handle;
    u8 pad284[4];
    bool active;
    u8 pad289[0x10];
    bool done;
    u8 pad29A[0x4A];
    f32 timer;
    u8 pad2E8[0x1C8];
    u8 state[8];
    bool pending;
    u8 pad4B9[11];
    s32 frames;
    u8 pad4C8;
    bool current, previous;
    u8 pad4CB[9];
    f32 time;
};

extern "C" {
extern State *D_006999F0;
extern f32 D_00635488;
extern const char D_0071C2F0[];
void func_003827C4(State *);
void func_0037A738(f32 *, f32);
void func_00378728(void *);
void func_0060D114(void *);
void func_0035AB88(Name *, const char *);
s32 func_0037DFD8(void *, const Name *);
void func_0020AF68(State *);

void func_0060B5B0(State *self)
{
    Name key;
    u32 i = 0;
    ++self->frames;
    func_003827C4(self);
    self->previous = self->current;
    func_0037A738(&self->timer, 1.0f);
    func_00378728(self->handle);
next:
    if (i < (u32)(self->end - self->begin))
        goto update;
    func_0035AB88(&key, D_0071C2F0);
    if (func_0037DFD8(self->state, &key)) {
        self->active = false;
        self->pending = true;
        self->done = true;
        D_006999F0 = D_006999F0 == self ? 0 : D_006999F0;
    }
    if (self->pending) {
        self->time += D_00635488;
        if (self->time > 1.0f)
            func_0020AF68(self);
    }
    return;
update:
    void **item = self->begin + i;
    ++i;
    func_0060D114(*item);
    goto next;
}
}
