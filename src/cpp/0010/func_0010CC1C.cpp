#include "common.h"

struct Ev_0010CC1C {
    u8 pad0[0x58];
    s32 id;
    u8 pad5C[0x70 - 0x5C];
    f32 hold;
    bool held() const { return 0.0f < hold; }
};

struct Obj_0010CC1C {
    virtual void expire();
    virtual void f1();
    virtual void update(Ev_0010CC1C *e);
    u8 pad4[0x24];
    f32 timer;
    u8 pad2C[8];
    s32 id;
};

extern "C" f32 D_00635488;

extern "C" void func_0010CC1C(Obj_0010CC1C *self, Ev_0010CC1C *e)
{
    if (0.0f < self->timer) {
        if (e) {
            if (self->id == -1) {
                self->id = e->id;
            } else if (self->id != e->id) {
                self->timer = 0.0f;
                return;
            }
            if (e->held()) {
                return;
            }
        }
        self->timer -= D_00635488;
        if (!(self->timer <= 0.0f)) {
            return;
        }
        self->expire();
        self->timer = 0.0f;
    }
    self->update(e);
}
