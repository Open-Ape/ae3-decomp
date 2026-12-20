#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: reduce the four EE equality lanes to one flag. */
static inline s32 zero(s128 a)
{
    s128 packed = m2c_ee_ppach(0, m2c_ee_pceqw(a, 0));
    s32 result;
    __asm__("nor %0,$0,%1\n\tsltiu %0,%0,1" : "=r"(result) : "r"(packed));
    return result;
}

/* Field types inferred from the name test, duration query and timer writes. */
struct Name {
    s128 lo, hi;
    bool empty() const { return zero(lo) && zero(hi); }
};
struct Model { u8 pad[0xFC]; void *data; };
struct Actor {
    u8 pad[0x140];
    Name name;
    u8 pad160[0x4EC];
    Model *model;
};
extern "C" f32 D_00635488;
struct Timer {
    Actor *actor;
    f32 duration, value, step;
    void set(Actor *owner, f32 length, f32 initial) {
        actor = owner;
        duration = length;
        value = initial == 0.0f ? length : initial;
        step = D_00635488;
    }
};
struct Self {
    u8 pad[0x14];
    Actor *actor;
    u8 pad18[0x44];
    u8 event[0x74];
    f32 initial;
    u8 padD4[0x14];
    u8 data[8];
    Timer timer;
};
extern "C" {
f32 func_0023CAE8(void *, s32);
void func_00181A00(void *, s32);
void func_00606638(void *);

void func_006045D8(Self *self)
{
    Actor *actor = self->actor;
    if (!actor->name.empty()) {
        self->timer.set(actor, func_0023CAE8(actor->model->data, 0), self->initial);
        if (self->initial == 0.0f)
            func_00181A00(self->event, 1);
    } else {
        self->timer.set(actor, 0.0f, self->initial);
        if (self->initial == 0.0f) {
            func_00181A00(self->event, 1);
            func_00606638(self->data);
        }
    }
}
}
