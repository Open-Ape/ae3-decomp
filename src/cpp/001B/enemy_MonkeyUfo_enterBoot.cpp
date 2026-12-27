// enemy_MonkeyUfo_enterBoot: starts the object's motion named D_006D4CD0 at its owner's position, then resets the step state with
// the step table D_00734C40 and the handler object (a function-local static whose constructor only sets its vtable
// enemy_MonkeyUfo_BootAnimContinuation_vtable, guard D_00735058) and restarts the step counter at +0x5F8.
#include "common.h"
#include "game/enemies/enemy_MonkeyUfo.h"

typedef int v4si __attribute__((vector_size(16)));

struct Name {
    v4si v[2];
    Name(const Name &o)
    {
        v[0] = o.v[0];
        v[1] = o.v[1];
    }
};

extern const void *enemy_MonkeyUfo_BootAnimContinuation_vtable;

struct Handler {
    const void *vt;
    Handler() : vt(&enemy_MonkeyUfo_BootAnimContinuation_vtable) {}
};


struct Owner {
    u8 pad[0x40];
    v4si pos;
};

extern const Name D_006D4CD0;
extern u8 D_00734C40[];
extern "C" void sufo_playSound(Name, v4si, f32);
extern "C" int enemy_ActionMachine_dispatch(void *, int);

extern "C" int enemy_MonkeyUfo_enterBoot(enemy_MonkeyUfo *self)
{
    static Handler handler;
    v4si pos = ((Owner *)self->model)->pos;
    sufo_playSound(D_006D4CD0, pos, 1.0f);
    self->state_timer = 0;
    self->state_flag = 0;
    self->state = D_00734C40;
    self->state_active = 0;
    self->handler5EC = &handler;
    enemy_ActionMachine_dispatch((u8 *)&self->steps, 3);
    return 0;
}
