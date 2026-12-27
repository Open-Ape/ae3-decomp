// enemy_MonkeyUfo_ReturnBulletDescentContinuation_run: starts the motion named D_006D5120 at the owner's position, resets the step state (table D_00734D00,
// handler: a static declared here whose constructor sets its vtable enemy_MonkeyUfo_ReturnBulletAnimContinuation_vtable, guard D_007350B8), restarts the step
// counter at +0x608 and clears +0x6FC.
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

extern const void *enemy_MonkeyUfo_ReturnBulletAnimContinuation_vtable;

struct Handler {
    const void *vt;
    Handler() : vt(&enemy_MonkeyUfo_ReturnBulletAnimContinuation_vtable) {}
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
    u8 pad[0x34];
    Owner *owner;
    u8 pad38[0x5E4 - 0x38];
    State state;
    u8 pad600[8];
    u8 steps[0xF4];
    s32 f6FC;
};

extern const Name D_006D5120;
extern u8 D_00734D00[];
extern "C" void sufo_playSound(Name, v4si, f32);
extern "C" int enemy_ActionMachine_dispatch(void *, int);

extern "C" void enemy_MonkeyUfo_ReturnBulletDescentContinuation_run(void *, void *, Self *self)
{
    static Handler handler;
    v4si pos = self->owner->pos;
    sufo_playSound(D_006D5120, pos, 1.0f);
    self->state.timer = 0;
    self->state.flag = 0;
    self->state.table = D_00734D00;
    self->state.active = 0;
    self->state.handler = &handler;
    enemy_ActionMachine_dispatch(self->steps, 3);
    self->f6FC = 0;
}
