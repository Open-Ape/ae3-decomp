#include "common.h"

struct Obj_00104018 {
    u8 pad0[0x64];
    f32 total;
    f32 idle;
    f32 wait;
    f32 timer;
    s32 pending;
    bool busy;
    u8 pad79[3];
    f32 cool;
    u8 pad80[0x98 - 0x80];
    u8 anim[0xE0 - 0x98];
    void *voice;
    u8 padE4[0x120 - 0xE4];
    f32 dt;
};

extern "C" {
void func_0010E974(void *v) throw();
s32 func_0010E7F0(void *v, s32 id) throw();
void func_00442060(void *a) throw();
}

extern "C" void func_00104018(Obj_00104018 *self)
{
    if (0.0f < self->timer) {
        f32 dt = self->dt;
        self->timer -= dt;
        if (0.0f < self->cool) {
            self->cool -= dt;
        }
    } else {
        f32 dt = self->dt;
        self->total += dt;
        if (0.0f <= self->wait) {
            self->wait -= dt;
        } else {
            self->idle += dt;
        }
        if (0.0f < self->cool) {
            self->cool -= dt;
        }
    }
    if (self->voice && self->timer <= 0.0f) {
        func_0010E974(self->voice);
    }
    if (self->busy && func_0010E7F0(self->voice, self->pending)) {
        self->busy = false;
        self->pending = 0;
    }
    func_00442060(self->anim);
}
