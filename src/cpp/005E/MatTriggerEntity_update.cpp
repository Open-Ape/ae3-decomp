#include "game/entity/MatTriggerEntity.h"

struct Name { s128 a, b; };
struct Model {
    u8 pad[0xFC];
    void *handle;
};

struct Callback {
    void (**vtable)(Callback *, s32);
};

extern "C" {
extern f32 D_00635488;
extern const Name D_00719750, D_00719770;
extern const char D_00719790[], D_00719798[], D_007197A0[];
void func_0023C3D8(void *, const Name *);
void func_0023C898(void *, f32);
f32 func_0023CAE8(void *, s32);
void func_0037C384(MatTriggerEntity *);
/* The first argument is the storage for the returned name. */
void func_0037BF20(Name *, const char *, const Name &);
void func_0037A7D0(const Name &);
s32 MessagePipe_takeText(void *, const char *);
}

static inline void SetSwitch(MatTriggerEntity *self, s32 active)
{
    self->animationTime = 0.0f;
    ((Callback *)&self->trigger)->vtable[0]((Callback *)&self->trigger, active);
    self->side = active + 1;
    self->time = 0.0f;
}

extern "C" void MatTriggerEntity_update(MatTriggerEntity *self)
{
    void *handle = ((Model *)self->model)->handle;
    self->time += D_00635488;
    if (++self->updates <= 10)
        return;

    s32 state = self->side;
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
        key = (Name &)self->animationOff;
        if (self->touched == 1 && self->time > 0.2f) {
            key = (Name &)self->animationOn;
            SetSwitch(self, 1);
            if (self->updates > 30) {
                func_0037C384(self);
                fallback = D_00719750;
                func_0037BF20(&onSound, D_007197A0, fallback);
                func_0037A7D0(onSound);
            }
        }
        break;
    case 2:
        key = (Name &)self->animationOn;
        if (self->time > 0.2f) {
            if (!self->once) {
                if (!self->touched) {
                    SetSwitch(self, 0);
                    if (self->updates > 30) {
                        func_0037C384(self);
                        fallback = D_00719770;
                        func_0037BF20(&offSound, D_00719798, fallback);
                        func_0037A7D0(offSound);
                    }
                    key = (Name &)self->animationOff;
                }
            } else if (MessagePipe_takeText(self->messages, D_00719790)) {
                SetSwitch(self, 0);
                if (self->updates > 30) {
                    func_0037C384(self);
                    fallback = D_00719770;
                    func_0037BF20(&autoSound, D_00719798, fallback);
                    func_0037A7D0(autoSound);
                }
                self->touches = 0;
                key = (Name &)self->animationOff;
            }
        }
        break;
    }
    func_0023C3D8(handle, &key);
    func_0023C898(handle, self->animationTime);
    f32 time = self->animationTime + D_00635488;
    self->animationTime = time <? func_0023CAE8(handle, 0);
}
