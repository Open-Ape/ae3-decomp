// func_001B05D4: starts the object's motion named D_006D4CD0 at its owner's position, then resets the step state with
// the step table D_00734C40 and the handler object (a function-local static whose constructor only sets its vtable
// D_006AC978, guard D_00735058) and restarts the step counter at +0x5F8.
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

struct Name {
    v4si v[2];
    Name(const Name &o)
    {
        v[0] = o.v[0];
        v[1] = o.v[1];
    }
};

extern const void *D_006AC978;

struct Handler {
    const void *vt;
    Handler() : vt(&D_006AC978) {}
};


struct Owner {
    u8 pad[0x40];
    v4si pos;
};

struct State {
    void *table;
    u8 pad4[4];
    s32 timer;
    bool flag, pad, active;
    u8 pad13[9];
    Handler *handler;
};

struct Self {
    u8 pad[0x24];
    Owner *owner;
    u8 pad28[0x5D4 - 0x28];
    State state;
    u8 pad5F0[8];
    u8 steps[1];
};

extern const Name D_006D4CD0;
extern u8 D_00734C40[];
extern "C" void func_001AE820(Name, v4si, f32);
extern "C" int func_0018B5E8(void *, int);

extern "C" int func_001B05D4(Self *self)
{
    static Handler handler;
    v4si pos = self->owner->pos;
    func_001AE820(D_006D4CD0, pos, 1.0f);
    self->state.timer = 0;
    self->state.flag = 0;
    self->state.table = D_00734C40;
    self->state.active = 0;
    self->state.handler = &handler;
    func_0018B5E8(self->steps, 3);
    return 0;
}
