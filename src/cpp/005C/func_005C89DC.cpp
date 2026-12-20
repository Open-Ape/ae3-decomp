#include "common.h"

struct Name { s128 a, b; };

/* Field types inferred from the state switch, timer updates and virtual call. */
struct Target {
    u8 pad[0xFC];
    s32 handle;
};

struct Listener {
    void (**vt)(Listener *, s32);
};

struct Self {
    u8 pad[0x120];
    u8 flag120;
    u8 pad121[0x250 - 0x121];
    Listener listener;
    u8 pad254[0x26C - 0x254];
    Target *target;
    u8 pad270[0x2B4 - 0x270];
    f32 time;
    u8 pad2B8;
    u8 flag2B9;
    u8 pad2BA[0x484 - 0x2BA];
    s32 state;
    f32 elapsed;
};

extern "C" {
void func_00168838(f32, f32);
f32 func_0023CAE8(s32, s32);
void func_0028FA34(s32, Name *, f32, f32);
s32 func_0037A6A8(f32, f32, f32);
void func_005C8DA4(Self *);
extern f32 D_00635488;
extern const Name D_00716D30;
}

extern "C" void func_005C89DC(Self *self)
{
    Name key;
    f32 elapsed, frame;
    s32 handle;

    switch (self->state) {
    case 0x64:
        if ((self->flag2B9 != 0) || (self->flag120 != 0)) {
            if (self->flag120 == 0) {
                key = D_00716D30;
                func_0028FA34(0, &key, 1.0f, 0.5f);
                func_00168838(0.7f, 0.6f);
            }
            self->state = 0x65;
            func_005C8DA4(self);
        }
        break;
    case 0x67:
advance:
        frame = D_00635488;
        elapsed = self->elapsed + frame;
        self->elapsed = elapsed;
        if (func_0037A6A8(elapsed, 0.2f, frame) != 0) {
            self->listener.vt[0](&self->listener, 1);
        }
        break;
    case 0x66:
        self->time = func_0023CAE8(self->target->handle, 0);
        self->state = 0x67;
        self->elapsed = 0.0f;
        goto advance;
    case 0x65:
        handle = self->target->handle;
        self->time += D_00635488;
        if (func_0023CAE8(handle, 0) < self->time) {
            self->time = func_0023CAE8(handle, 0);
            self->state = 0x66;
        }
        break;
    }
}
