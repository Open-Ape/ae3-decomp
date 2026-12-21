#include "common.h"

struct Name { s128 a, b; };
struct Model {
    u8 pad[0xFC];
    void *handle;
};

struct Callback {
    void (**vtable)(Callback *, s32);
};

/* Inferred switch state, animation keys and counters. */
struct Switch {
    u8 pad0[0x58];
    Callback callback;
    u8 pad5C[0x70 - 0x5C];
    Model *model;
    u8 pad74[0x80 - 0x74];
    Name on, off;
    u8 padC0[0x104 - 0xC0];
    f32 time;
    u8 active;
    u8 pad109[3];
    s32 state;
    s32 field110;
    u8 automatic;
    u8 pad115[3];
    s32 count;
    u8 pad11C[0x1F0 - 0x11C];
    s32 field1F0;
    u8 control[12];
    f32 elapsed;
};

extern "C" {
extern f32 D_00635488;
extern const Name D_00719750, D_00719770;
extern const char D_00719790[], D_00719798[], D_007197A0[];
void func_0023C3D8(void *, const Name *);
void func_0023C898(void *, f32);
f32 func_0023CAE8(void *, s32);
void func_0037C384(Switch *);
/* The first argument is the storage for the returned name. */
void func_0037BF20(Name *, const char *, const Name &);
void func_0037A7D0(const Name &);
s32 func_0037E060(void *, const char *);
}

static inline void SetSwitch(Switch *self, s32 active)
{
    self->time = 0.0f;
    self->callback.vtable[0](&self->callback, active);
    self->state = active + 1;
    self->elapsed = 0.0f;
}

extern "C" void func_005E950C(Switch *self)
{
    void *handle = self->model->handle;
    self->elapsed += D_00635488;
    if (++self->count <= 10)
        return;

    s32 state = self->state;
    /* matching device: read the state before building the empty key. */
    while (0) {}
    Name key;
    s128 zero = 0;
    /* matching device: materialize the first case value before storing the key. */
    asm("" : "+r"(zero) : "r"(1));
    key.b = zero;
    key.a = zero;
    Name onSound, fallback, offSound, autoSound;
    switch (state) {
    case 1:
        key = self->off;
        if (self->active == 1 && self->elapsed > 0.2f) {
            key = self->on;
            SetSwitch(self, 1);
            if (self->count > 30) {
                func_0037C384(self);
                fallback = D_00719750;
                func_0037BF20(&onSound, D_007197A0, fallback);
                func_0037A7D0(onSound);
            }
        }
        break;
    case 2:
        key = self->on;
        if (self->elapsed > 0.2f) {
            if (!self->automatic) {
                if (!self->active) {
                    SetSwitch(self, 0);
                    if (self->count > 30) {
                        func_0037C384(self);
                        fallback = D_00719770;
                        func_0037BF20(&offSound, D_00719798, fallback);
                        func_0037A7D0(offSound);
                    }
                    key = self->off;
                }
            } else if (func_0037E060(self->control, D_00719790)) {
                SetSwitch(self, 0);
                if (self->count > 30) {
                    func_0037C384(self);
                    fallback = D_00719770;
                    func_0037BF20(&autoSound, D_00719798, fallback);
                    func_0037A7D0(autoSound);
                }
                self->field1F0 = 0;
                key = self->off;
            }
        }
        break;
    }
    func_0023C3D8(handle, &key);
    func_0023C898(handle, self->time);
    f32 time = self->time + D_00635488;
    self->time = time <? func_0023CAE8(handle, 0);
}
